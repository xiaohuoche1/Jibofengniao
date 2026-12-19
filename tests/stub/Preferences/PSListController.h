#pragma once
#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
@interface PSListController : UIViewController
- (NSArray *)specifiers;
- (NSArray *)loadSpecifiersFromPlistName:(NSString *)n target:(id)t;
- (void)reloadSpecifiers;
- (void)viewWillAppear:(BOOL)animated;
@end