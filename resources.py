#!/usr/bin/env python3
"""resources.py — 生成并校验设置页图标（纯 zlib 写 PNG，无 Pillow 依赖）

图标：橙色圆角底 + 白色闪电 + 右下角限速斜杠圈
必须在 make 之前生成：FINALPACKAGE 在打包阶段已封印 bundle，
之后再往 bundle 里塞文件会让签名失效。
"""
import os
import struct
import sys
import zlib

S = 4


def canvas(n):
    return [[(0.0, 0.0, 0.0, 0.0) for _ in range(n)] for _ in range(n)]


def blend(px, x, y, r, g, b, a):
    n = len(px)
    if x < 0 or y < 0 or x >= n or y >= n:
        return
    dr, dg, db, da = px[y][x]
    na = a + da * (1 - a)
    if na <= 0:
        px[y][x] = (0.0, 0.0, 0.0, 0.0)
        return
    px[y][x] = ((r * a + dr * da * (1 - a)) / na,
                (g * a + dg * da * (1 - a)) / na,
                (b * a + db * da * (1 - a)) / na, na)


def rounded_rect(px, x0, y0, x1, y1, radius, color):
    r, g, b, a = color
    for y in range(int(y0), int(y1)):
        for x in range(int(x0), int(x1)):
            cx = min(max(x + 0.5, x0 + radius), x1 - radius)
            cy = min(max(y + 0.5, y0 + radius), y1 - radius)
            dx, dy = x + 0.5 - cx, y + 0.5 - cy
            if dx * dx + dy * dy <= radius * radius:
                blend(px, x, y, r, g, b, a)


def polygon(px, pts, color):
    """扫描线填充多边形（奇偶规则）"""
    r, g, b, a = color
    n = len(px)
    ys = [p[1] for p in pts]
    for y in range(max(0, int(min(ys))), min(n, int(max(ys)) + 2)):
        yc = y + 0.5
        xs = []
        for i in range(len(pts)):
            x1, y1 = pts[i]
            x2, y2 = pts[(i + 1) % len(pts)]
            if (y1 <= yc < y2) or (y2 <= yc < y1):
                t = (yc - y1) / (y2 - y1)
                xs.append(x1 + (x2 - x1) * t)
        xs.sort()
        for i in range(0, len(xs) - 1, 2):
            for x in range(max(0, int(xs[i])), min(n, int(xs[i + 1]) + 1)):
                xc = x + 0.5
                if xs[i] <= xc <= xs[i + 1]:
                    blend(px, x, y, r, g, b, a)


def ring(px, cx, cy, radius, thickness, color):
    r, g, b, a = color
    n = len(px)
    for y in range(n):
        for x in range(n):
            dx, dy = x + 0.5 - cx, y + 0.5 - cy
            d = (dx * dx + dy * dy) ** 0.5
            if abs(d - radius) <= thickness / 2:
                blend(px, x, y, r, g, b, a)


def thick_line(px, x0, y0, x1, y1, w, color):
    import math
    r, g, b, a = color
    n = len(px)
    dxn, dyn = x1 - x0, y1 - y0
    L = math.hypot(dxn, dyn)
    if L == 0:
        return
    ux, uy = dxn / L, dyn / L
    nx, ny = -uy, ux
    steps = int(L * 2) + 1
    for i in range(steps + 1):
        t = i / steps
        cx, cy = x0 + dxn * t, y0 + dyn * t
        for o in range(-int(w) - 1, int(w) + 2):
            xx, yy = int(cx + nx * o), int(cy + ny * o)
            if 0 <= xx < n and 0 <= yy < n:
                d = abs(o)
                if d <= w:
                    alpha = a * (1.0 if d <= w - 1 else max(0.0, w - d))
                    if alpha > 0:
                        blend(px, xx, yy, r, g, b, alpha)


def draw(size):
    n = size * S
    px = canvas(n)
    rounded_rect(px, 0, 0, n, n, n * 0.235, (0.98, 0.55, 0.11, 1.0))
    white = (1.0, 1.0, 1.0, 1.0)

    cx, cy = n * 0.46, n * 0.50
    sc = n * 0.034
    pts = [
        (cx + 0.35 * sc, cy - 3.4 * sc),
        (cx - 1.55 * sc, cy + 0.35 * sc),
        (cx - 0.15 * sc, cy + 0.35 * sc),
        (cx - 0.55 * sc, cy + 3.4 * sc),
        (cx + 1.45 * sc, cy - 0.45 * sc),
        (cx + 0.05 * sc, cy - 0.45 * sc),
    ]
    polygon(px, pts, white)

    rcx, rcy = n * 0.755, n * 0.755
    rr = n * 0.215
    ring(px, rcx, rcy, rr, n * 0.048, white)
    d = rr * 0.62
    thick_line(px, rcx - d, rcy - d, rcx + d, rcy + d, n * 0.028, white)

    out = canvas(size)
    for y in range(size):
        for x in range(size):
            rr_ = gg = bb = aa = 0.0
            for dy in range(S):
                for dx in range(S):
                    pr, pg, pb, pa = px[y * S + dy][x * S + dx]
                    rr_ += pr * pa
                    gg += pg * pa
                    bb += pb * pa
                    aa += pa
            cnt = S * S
            out[y][x] = ((rr_ / aa, gg / aa, bb / aa, aa / cnt) if aa > 0
                         else (0.0, 0.0, 0.0, 0.0))
    return out


def write_png(path, px):
    n = len(px)
    raw = bytearray()
    for y in range(n):
        raw.append(0)
        for x in range(n):
            r, g, b, a = px[y][x]
            raw += bytes((int(r * 255 + 0.5), int(g * 255 + 0.5),
                          int(b * 255 + 0.5), int(a * 255 + 0.5)))

    def chunk(tag, data):
        return struct.pack('>I', len(data)) + tag + data + \
               struct.pack('>I', zlib.crc32(tag + data) & 0xffffffff)

    ihdr = struct.pack('>IIBBBBB', n, n, 8, 6, 0, 0, 0)
    png = (b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', ihdr) +
           chunk(b'IDAT', zlib.compress(bytes(raw), 9)) + chunk(b'IEND', b''))
    with open(path, 'wb') as f:
        f.write(png)


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    bundle = os.path.join(here, 'prefs', 'Resources')
    loader = os.path.join(here, 'layout', 'Library', 'PreferenceLoader', 'Preferences')
    os.makedirs(bundle, exist_ok=True)
    os.makedirs(loader, exist_ok=True)

    for d in (bundle, loader):
        write_png(os.path.join(d, 'FengNiaoIcon.png'), draw(29))
        write_png(os.path.join(d, 'FengNiaoIcon@2x.png'), draw(58))
        write_png(os.path.join(d, 'FengNiaoIcon@3x.png'), draw(87))

    ok = 0
    for d in (bundle, loader):
        for name, want in (('FengNiaoIcon.png', 29), ('FengNiaoIcon@2x.png', 58),
                           ('FengNiaoIcon@3x.png', 87)):
            p = os.path.join(d, name)
            with open(p, 'rb') as f:
                data = f.read()
            assert data[:8] == b'\x89PNG\r\n\x1a\n', p
            w, h = struct.unpack('>II', data[16:24])
            assert (w, h) == (want, want), (p, w, h)
            ok += 1
    print('icons written and verified: %d' % ok)
    return 0


if __name__ == '__main__':
    sys.exit(main())