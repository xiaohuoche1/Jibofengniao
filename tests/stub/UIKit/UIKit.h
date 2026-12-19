// tests/stub/UIKit/UIKit.h — 语法检查桩（只为设置页的语法/类型检查服务）
#pragma once
#import <Foundation/Foundation.h>

@class UINavigationItem;
@class UIBarButtonItem;
@class UIViewController;

@protocol NSObject2
@end

typedef struct { CGFloat x, y; } CGPoint;
typedef struct { CGFloat width, height; } CGSize;
typedef struct { CGPoint origin; CGSize size; } CGRect;
static const CGRect CGRectZero = {0};
static inline CGRect CGRectMake(CGFloat x, CGFloat y, CGFloat w, CGFloat h) {
    CGRect r; r.origin.x = x; r.origin.y = y; r.size.width = w; r.size.height = h; return r;
}

typedef enum { UIAlertControllerStyleActionSheet = 0, UIAlertControllerStyleAlert = 1 } UIAlertControllerStyle;
typedef enum { UIAlertActionStyleDefault = 0, UIAlertActionStyleCancel = 1, UIAlertActionStyleDestructive = 2 } UIAlertActionStyle;
typedef enum { UITableViewStylePlain = 0, UITableViewStyleInsetGrouped = 2 } UITableViewStyle;
typedef enum { UITableViewCellAccessoryNone = 0, UITableViewCellAccessoryCheckmark = 3 } UITableViewCellAccessoryType;
typedef enum { UITableViewCellStyleDefault = 0, UITableViewCellStyleSubtitle = 3 } UITableViewCellStyle;
typedef enum { UITableViewRowAnimationNone = 0 } UITableViewRowAnimation;
typedef enum { UIScrollViewKeyboardDismissModeNone = 0, UIScrollViewKeyboardDismissModeOnDrag = 1 } UIScrollViewKeyboardDismissMode;
typedef enum { UISearchBarStyleDefault = 0, UISearchBarStyleMinimal = 2 } UISearchBarStyle;
typedef enum { NSTextAlignmentCenter = 1 } NSTextAlignment;
typedef enum { UIViewAutoresizingNone = 0, UIViewAutoresizingFlexibleWidth = 2, UIViewAutoresizingFlexibleHeight = 16 } UIViewAutoresizing;
typedef enum { UIBarButtonSystemItemDone = 0, UIBarButtonSystemItemSave = 3, UIBarButtonSystemItemCancel = 1 } UIBarButtonSystemItem;
typedef enum { UIModalPresentationPopover = 7 } UIModalPresentationStyle;

@interface UIColor : NSObject
+ (UIColor *)systemGroupedBackgroundColor;
+ (UIColor *)secondaryLabelColor;
+ (UIColor *)labelColor;
+ (UIColor *)systemIndigoColor;
+ (UIColor *)clearColor;
@end

@interface UIFont : NSObject
+ (UIFont *)systemFontOfSize:(CGFloat)s;
+ (UIFont *)boldSystemFontOfSize:(CGFloat)s;
@end

@interface UIView : NSObject
- (instancetype)initWithFrame:(CGRect)f;
@property (nonatomic) CGRect frame;
@property (nonatomic, readonly) CGRect bounds;
@property (nonatomic) UIViewAutoresizing autoresizingMask;
@property (nonatomic) CGFloat alpha;
@property (nonatomic, retain) UIColor *backgroundColor;
- (void)addSubview:(UIView *)v;
- (void)setNeedsLayout;
@end

@interface UILabel : UIView
@property (nonatomic, copy) NSString *text;
@property (nonatomic) NSInteger numberOfLines;
@property (nonatomic) NSTextAlignment textAlignment;
@property (nonatomic, retain) UIColor *textColor;
@property (nonatomic, retain) UIFont *font;
@end

@interface UINavigationController : UIViewController
- (instancetype)initWithRootViewController:(UIViewController *)vc;
@end

@interface UIViewController : NSObject
@property (nonatomic, copy) NSString *title;
@property (nonatomic, readonly) UIView *view;
@property (nonatomic, readonly) UINavigationItem *navigationItem;
@property (nonatomic) UIModalPresentationStyle modalPresentationStyle;
- (void)viewDidLoad;
- (void)viewWillAppear:(BOOL)animated;
- (void)presentViewController:(id)vc animated:(BOOL)a completion:(void (^)(void))c;
- (void)dismissViewControllerAnimated:(BOOL)a completion:(void (^)(void))c;
- (void)reloadSpecifiers;
@end

@interface UINavigationItem : NSObject
@property (nonatomic, retain) UIBarButtonItem *leftBarButtonItem;
@property (nonatomic, retain) UIBarButtonItem *rightBarButtonItem;
@end

@interface UIBarButtonItem : NSObject
- (instancetype)initWithBarButtonSystemItem:(UIBarButtonSystemItem)item
                                     target:(id)t
                                     action:(SEL)a;
@property (nonatomic, copy) NSString *accessibilityLabel;
@end

@interface UIAlertAction : NSObject
+ (instancetype)actionWithTitle:(NSString *)t style:(UIAlertActionStyle)s
                        handler:(void (^)(UIAlertAction *))h;
@end

@interface UIAlertController : UIViewController
+ (instancetype)alertControllerWithTitle:(NSString *)t message:(NSString *)m
                          preferredStyle:(UIAlertControllerStyle)s;
- (void)addAction:(UIAlertAction *)a;
@end

@interface UIScrollView : UIView
@property (nonatomic) UIScrollViewKeyboardDismissMode keyboardDismissMode;
@end

@interface UITableViewCell : UIView
- (instancetype)initWithStyle:(UITableViewCellStyle)s reuseIdentifier:(NSString *)r;
@property (nonatomic, readonly) UILabel *textLabel;
@property (nonatomic, readonly) UILabel *detailTextLabel;
@property (nonatomic) UITableViewCellAccessoryType accessoryType;
@end

@interface NSIndexPath : NSObject
@property (nonatomic, readonly) NSInteger row;
@end

@interface UITableView : UIScrollView
- (instancetype)initWithFrame:(CGRect)f style:(UITableViewStyle)s;
@property (nonatomic, assign) id dataSource;
@property (nonatomic, assign) id delegate;
- (id)dequeueReusableCellWithIdentifier:(NSString *)i;
- (void)reloadData;
- (void)reloadRowsAtIndexPaths:(NSArray *)p withRowAnimation:(UITableViewRowAnimation)a;
- (void)deselectRowAtIndexPath:(NSIndexPath *)p animated:(BOOL)a;
@end

@protocol UITableViewDataSource
- (NSInteger)tableView:(UITableView *)t numberOfRowsInSection:(NSInteger)s;
- (UITableViewCell *)tableView:(UITableView *)t cellForRowAtIndexPath:(NSIndexPath *)i;
@end

@protocol UITableViewDelegate
- (void)tableView:(UITableView *)t didSelectRowAtIndexPath:(NSIndexPath *)i;
@end

@interface UISearchBar : UIView
@property (nonatomic, copy) NSString *placeholder;
@property (nonatomic, assign) id delegate;
@property (nonatomic) UISearchBarStyle searchBarStyle;
- (void)resignFirstResponder;
@end

@protocol UISearchBarDelegate
- (void)searchBar:(UISearchBar *)b textDidChange:(NSString *)t;
- (void)searchBarSearchButtonClicked:(UISearchBar *)b;
@end