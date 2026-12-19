// tests/stub/CoreFoundation/CoreFoundation.h — 语法检查桩
// 目的：在没有 iOS SDK 的环境里让 clang 能对源码做完整语法/类型检查。
// 不参与实际构建。
#pragma once
#include <stdint.h>
#include <stdbool.h>

typedef const void *CFTypeRef;
typedef const void *CFStringRef;
typedef const void *CFPropertyListRef;
typedef const void *CFAllocatorRef;
typedef const void *CFBooleanRef;
typedef const void *CFNumberRef;
typedef const void *CFArrayRef;
typedef const void *CFMutableArrayRef;
typedef const void *CFNotificationCenterRef;
typedef long CFTypeID;
typedef long CFIndex;
typedef unsigned long CFHashCode;
typedef void (*CFNotificationCallback)(CFNotificationCenterRef, void *, CFStringRef,
                                       const void *, void *);

extern const CFAllocatorRef kCFAllocatorDefault;
extern const CFStringRef kCFPreferencesCurrentUser;
extern const CFStringRef kCFPreferencesAnyUser;
extern const CFStringRef kCFPreferencesAnyHost;
extern const CFStringRef kCFPreferencesCurrentHost;

typedef enum { kCFStringEncodingUTF8 = 0x08000100 } CFStringEncoding;
typedef enum { kCFNumberSInt64Type = 4, kCFNumberIntType = 9,
               kCFNumberDoubleType = 13 } CFNumberType;
typedef enum {
    CFNotificationSuspensionBehaviorDrop = 1,
    CFNotificationSuspensionBehaviorDeliverImmediately = 4
} CFNotificationSuspensionBehavior;

CFStringRef CFStringCreateWithCString(CFAllocatorRef a, const char *s, CFStringEncoding e);
CFTypeID CFGetTypeID(CFTypeRef o);
CFTypeID CFBooleanGetTypeID(void);
CFTypeID CFNumberGetTypeID(void);
CFTypeID CFArrayGetTypeID(void);
CFArrayRef CFArrayCreate(CFAllocatorRef a, const void **values, long num, const void *callbacks);
int CFBooleanGetValue(CFBooleanRef b);
bool CFNumberGetValue(CFNumberRef n, CFNumberType t, void *v);
CFNumberRef CFNumberCreate(CFAllocatorRef a, CFNumberType t, const void *v);
void CFRelease(CFTypeRef o);
CFPropertyListRef CFPreferencesCopyAppValue(CFStringRef k, CFStringRef app);
CFPropertyListRef CFPreferencesCopyValue(CFStringRef k, CFStringRef app,
                                         CFStringRef user, CFStringRef host);
void CFPreferencesSetAppValue(CFStringRef k, CFPropertyListRef v, CFStringRef app);
bool CFPreferencesAppSynchronize(CFStringRef app);
CFNotificationCenterRef CFNotificationCenterGetDarwinNotifyCenter(void);
void CFNotificationCenterAddObserver(CFNotificationCenterRef c, const void *o,
                                     CFNotificationCallback cb,
                                     CFStringRef name, const void *obj,
                                     CFNotificationSuspensionBehavior b);
void CFNotificationCenterPostNotification(CFNotificationCenterRef c, CFStringRef name,
                                          const void *obj, const void *info, bool deliver);