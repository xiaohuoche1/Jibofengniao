#pragma once
#include <stdint.h>
#include <stddef.h>

typedef signed char BOOL;

typedef struct objc_class *Class;
typedef struct objc_object *id;
typedef struct objc_selector *SEL;
typedef struct objc_method *Method;
typedef struct objc_ivar *Ivar;
typedef void (*IMP)(void);

Class objc_getClass(const char *name);
Class objc_allocateClassPair(Class super, const char *name, size_t extra);
void objc_registerClassPair(Class cls);
void objc_disposeClassPair(Class cls);
SEL sel_registerName(const char *name);
Method class_getClassMethod(Class c, SEL s);
Method class_getInstanceMethod(Class c, SEL s);
IMP method_getImplementation(Method m);
IMP method_setImplementation(Method m, IMP imp);
const char *method_getTypeEncoding(Method m);
unsigned int method_getNumberOfArguments(Method m);
void method_getReturnType(Method m, char *dst, size_t dst_len);
void method_getArgumentType(Method m, unsigned int idx, char *dst, size_t dst_len);
BOOL class_addMethod(Class c, SEL s, IMP imp, const char *types);
Ivar class_getInstanceVariable(Class c, const char *name);
id object_getIvar(id obj, Ivar ivar);
void object_setIvarWithStrongDefault(id obj, Ivar ivar, id value);
Class object_getClass(id obj);
typedef enum { OBJC_ASSOCIATION_RETAIN_NONATOMIC = 1 } objc_AssociationPolicy;
void objc_setAssociatedObject(id obj, const void *key, id value, objc_AssociationPolicy p);
id objc_getAssociatedObject(id obj, const void *key);