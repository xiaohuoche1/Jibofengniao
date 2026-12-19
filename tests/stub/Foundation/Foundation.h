// tests/stub/Foundation/Foundation.h — 语法检查桩
// 目的：在没有 iOS SDK 的环境里让 clang 能对源码做完整语法/类型检查。
// 不参与实际构建。
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <sys/types.h>

typedef signed char BOOL;
#define YES ((BOOL)1)
#define NO  ((BOOL)0)
#define nil ((void *)0)

typedef struct objc_object *id;
typedef struct objc_selector *SEL;
typedef struct objc_class *Class;
typedef struct objc_method *Method;
typedef void (*IMP)(void);
typedef double NSTimeInterval;
typedef struct { unsigned long location, length; } NSRange;
#define NSNotFound ((unsigned long)-1)
typedef enum { NSCaseInsensitiveSearch = 1 } NSStringCompareOptions;
typedef long NSInteger;
typedef long NSComparisonResult;
typedef unsigned long NSUInteger;
typedef double CGFloat;

@class NSString;
@class NSSet;

@protocol NSFastEnumeration
- (NSUInteger)countByEnumeratingWithState:(void *)state objects:(id *)buf count:(NSUInteger)len;
@end

@interface NSObject
+ (instancetype)alloc;
+ (Class)class;
+ (BOOL)respondsToSelector:(SEL)s;
- (instancetype)init;
- (BOOL)isKindOfClass:(Class)c;
- (BOOL)isEqual:(id)o;
- (id)copy;
- (id)mutableCopy;
- (void)performSelector:(SEL)s withObject:(id)o;
- (void)performSelector:(SEL)s;
@end

@interface NSString : NSObject
+ (instancetype)stringWithUTF8String:(const char *)s;
+ (instancetype)stringWithFormat:(NSString *)fmt, ...;
- (const char *)UTF8String;
- (NSUInteger)length;
- (BOOL)respondsToSelector:(SEL)s;
- (BOOL)localizedCaseInsensitiveContainsString:(NSString *)s;
- (NSInteger)localizedCaseInsensitiveCompare:(NSString *)s;
- (NSRange)rangeOfString:(NSString *)s options:(NSStringCompareOptions)o;
- (BOOL)isEqualToString:(NSString *)s;
- (NSString *)stringByDeletingLastPathComponent;
@end

@interface NSNumber : NSObject
+ (NSNumber *)numberWithBool:(BOOL)b;
+ (NSNumber *)numberWithUnsignedInt:(unsigned int)v;
+ (NSNumber *)numberWithInt:(int)v;
+ (NSNumber *)numberWithLongLong:(long long)v;
+ (NSNumber *)numberWithUnsignedLong:(unsigned long)v;
+ (NSNumber *)numberWithDouble:(double)v;
- (BOOL)boolValue;
- (int)intValue;
- (unsigned int)unsignedIntValue;
- (long long)longLongValue;
- (double)doubleValue;
@end

@interface NSArray : NSObject <NSFastEnumeration>
+ (instancetype)array;
+ (instancetype)arrayWithObjects:(const id [])o count:(NSUInteger)c;
- (NSUInteger)count;
- (BOOL)containsObject:(id)o;
- (id)objectAtIndexedSubscript:(NSUInteger)i;
- (NSString *)componentsJoinedByString:(NSString *)sep;
- (NSArray *)sortedArrayUsingComparator:(NSComparisonResult (^)(id, id))b;
@end

@interface NSMutableArray : NSArray
+ (instancetype)array;
+ (instancetype)arrayWithCapacity:(NSUInteger)n;
- (void)addObject:(id)o;
- (void)replaceObjectAtIndex:(NSUInteger)i withObject:(id)o;
@end

@interface NSSet : NSObject
- (NSArray *)allObjects;
- (NSUInteger)count;
- (BOOL)containsObject:(id)o;
- (BOOL)isEqualToSet:(NSSet *)o;
@end

@interface NSMutableSet : NSSet
+ (instancetype)set;
+ (instancetype)setWithArray:(NSArray *)a;
+ (instancetype)setWithSet:(NSSet *)s;
- (void)addObject:(id)o;
- (void)removeObject:(id)o;
- (BOOL)containsObject:(id)o;
@end

@interface NSDictionary : NSObject
+ (instancetype)dictionaryWithObjects:(const id [])o forKeys:(const id [])k count:(NSUInteger)c;
- (id)objectForKeyedSubscript:(id)k;
@end

@interface NSMutableDictionary : NSDictionary
@end

@interface NSDate : NSObject
- (NSTimeInterval)timeIntervalSince1970;
@end

@interface NSError : NSObject
@end

@interface NSBundle : NSObject
+ (instancetype)bundleWithPath:(NSString *)p;
- (NSString *)bundlePath;
+ (NSBundle *)mainBundle;
- (NSString *)bundleIdentifier;
@end

@interface NSProcessInfo : NSObject
+ (NSProcessInfo *)processInfo;
- (NSString *)processName;
@end

@interface NSTimer : NSObject
@end

id CFBridgingRelease(const void *cf);
const void *CFBridgingRetain(id obj);

#define CFSTR(s) ((CFStringRef)__builtin___CFStringMakeConstantString("" s ""))

// --- dispatch（真实 iOS 上是独立头文件；这里集中放，便于语法检查）---
typedef void *dispatch_object_t;
typedef struct dispatch_queue_s      *dispatch_queue_t;
typedef struct dispatch_source_s     *dispatch_source_t;
typedef struct dispatch_source_type_s *dispatch_source_type_t;
typedef uint64_t dispatch_time_t;

#define DISPATCH_TIME_NOW 0ull
#define NSEC_PER_SEC 1000000000ull

extern struct dispatch_source_type_s _dispatch_source_type_timer_stub;
#define DISPATCH_SOURCE_TYPE_TIMER (&_dispatch_source_type_timer_stub)

typedef unsigned long dispatch_once_t;
void dispatch_once(dispatch_once_t *predicate, void (^block)(void));
dispatch_queue_t dispatch_queue_create(const char *label, dispatch_object_t attr);
dispatch_source_t dispatch_source_create(dispatch_source_type_t type, uintptr_t handle,
                                         unsigned long mask, dispatch_queue_t queue);
void dispatch_source_set_timer(dispatch_source_t s, dispatch_time_t start,
                               uint64_t interval, uint64_t leeway);
void dispatch_source_set_event_handler(dispatch_source_t s, void (^handler)(void));
void dispatch_resume(dispatch_object_t object);
dispatch_time_t dispatch_time(dispatch_time_t when, int64_t delta);