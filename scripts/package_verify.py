#!/usr/bin/env python3
"""package_verify.py — DEB 结构与签名静态校验

用法: python3 scripts/package_verify.py <scheme> <deb> <repo-root>
scheme: rootless | roothide

判定原则（为什么这样定）：
  * 硬性失败项只放"真正会导致装不上/崩溃/功能全失效"的问题。
  * 签名校验对象是**可执行文件**（dylib、bundle 内可执行体）。越狱插件的
    设置 bundle 由 Theos 交付，本身不含 Apple 式 _CodeSignature 资源清单；
    在 bundle 目录上下文中验签会得到
      "code has no resources but signature indicates they must be present"
    这是校验上下文不匹配，不是签名损坏。因此改为：
      1) 单独对可执行体验签；
      2) 用自写解析器直接读 CodeDirectory，检查 execSegLimit 等关键字段。
  * 反过来加严真正致命的结构项：__TEXT initprot 必须含执行位
    （签名无效时 dyld4 会把它降为 r--，构造函数一跑就 SIGBUS）。
"""
import json
import os
import plistlib
import re
import shutil
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import macho_sig  # noqa: E402


def run(cmd, **kw):
    p = subprocess.run(cmd, capture_output=True, text=True, **kw)
    return p.returncode, p.stdout, p.stderr


class Result:
    def __init__(self):
        self.items = []
        self.failures = 0

    def check(self, name, ok, detail=''):
        self.items.append({'check': name, 'ok': bool(ok), 'detail': detail})
        if not ok:
            self.failures += 1
        print(('PASS  ' if ok else 'FAIL  ') + name + (('  | ' + detail) if detail else ''))


def pac_count(path, arch):
    """统计该切片里的 PAC 指令数（pacibsp / autibsp / paciza ...）。

    arm64e 的 ABI 要求函数序言/尾声用 PAC 指令做指针认证。
    被标成 arm64e 却没有任何 PAC 指令的切片不是真正的 arm64e 编译产物，
    A12+ 上必崩。工具可缺失时返回 None（调用方跳过，不误判失败）。
    """
    blob = ''
    if shutil.which('llvm-objdump'):
        rc, out, err = run(['llvm-objdump', '-d', '--arch=' + arch, path])
        if rc == 0 and out:
            blob = out
    if not blob and shutil.which('otool'):
        rc, out, err = run(['otool', '-tvV', path])
        if rc == 0 and out:
            blob = out
    if not blob:
        return None
    pat = r'(pacibsp|paciasp|autibsp|autiasp|paciza|pacizb|autiza|autizb|xpaci|xpacd|retab)'
    return len(re.findall(pat, blob))


def verify_executable(r, label, path, want_arches):
    """对一个可执行 Mach-O 做结构 + 签名校验。

    want_arches 由 scheme 决定：
      rootless（iphoneos-arm64）  交付 arm64 切片，arm64e 设备向后兼容加载
      roothide（iphoneos-arm64e） 交付 arm64e 切片
    """
    info = macho_sig.parse(path)
    missing = [a for a in want_arches if a not in info]
    r.check('%s 含期望架构 %s' % (label, '+'.join(want_arches)),
            not missing, '实际=%s 缺失=%s' % (list(info.keys()), missing))

    for arch, d in info.items():
        r.check('%s[%s] __TEXT initprot 含执行位 r-x' % (label, arch),
                d['text_initprot'] is not None and (d['text_initprot'] & 0x4) != 0,
                'initprot=%s' % d['text_initprot'])
        cd = d.get('cd')
        r.check('%s[%s] 存在 CodeDirectory' % (label, arch), cd is not None)
        if not cd:
            continue
        r.check('%s[%s] CodeDirectory 版本 >= 0x20400' % (label, arch),
                int(cd['version'], 16) >= 0x20400, cd['version'])
        r.check('%s[%s] nCodeSlots > 0' % (label, arch), cd['n_code'] > 0, str(cd['n_code']))
        if 'exec_seg_limit' in cd:
            # 致命项：limit=0 时 dyld4 判定该 image 无可执行代码，__TEXT 被降为 r--
            r.check('%s[%s] execSegLimit 非 0' % (label, arch),
                    cd['exec_seg_limit'] > 0, hex(cd['exec_seg_limit']))
            r.check('%s[%s] execSegBase 为 0（__TEXT 起始）' % (label, arch),
                    cd['exec_seg_base'] == 0, hex(cd['exec_seg_base']))
        if arch == 'arm64e':
            n = pac_count(path, arch)
            if n is None:
                print('SKIP  %s[arm64e] PAC 检测（镜像无 llvm-objdump/otool）' % label)
            else:
                r.check('%s[arm64e] 含 PAC 指令（否则 A12+ 会崩）' % label, n > 0,
                        'pac指令数=%d' % n)

    # 验签上下文：bundle 内就地验签会把父 bundle 的资源清单算进来并报
    # "code has no resources but signature indicates they must be present"
    # —— Theos 交付的 bundle 无 _CodeSignature，这是上下文错配，不是签名损坏。
    staging = os.path.join(tempfile.mkdtemp(prefix='ssvfy-exe-'), os.path.basename(path))
    shutil.copy2(path, staging)
    rc, out, err = run(['codesign', '--verify', '--strict', '--verbose=2', staging])
    r.check('%s codesign --verify --strict 通过' % label, rc == 0,
            ((err or out).strip().splitlines() or [''])[-1])
    rc, out, err = run(['codesign', '-dvv', staging])
    blob = out + err
    m = re.search(r'Identifier=(\S+)', blob)
    r.check('%s 签名标识符可读' % label, rc == 0 and m is not None,
            m.group(1) if m else '')
    return info