#pragma once
#import <Foundation/Foundation.h>

typedef double CLLocationDegrees;
typedef double CLLocationDistance;
typedef double CLLocationAccuracy;
typedef struct { CLLocationDegrees latitude, longitude; } CLLocationCoordinate2D;

@interface CLLocation : NSObject
- (instancetype)initWithCoordinate:(CLLocationCoordinate2D)c
                          altitude:(double)a
                horizontalAccuracy:(double)h
                  verticalAccuracy:(double)v
                            course:(double)co
                             speed:(double)s
                         timestamp:(NSDate *)t;
- (CLLocationCoordinate2D)coordinate;
- (double)altitude;
- (double)horizontalAccuracy;
- (double)verticalAccuracy;
- (double)course;
- (double)speed;
- (double)speedAccuracy;
- (NSDate *)timestamp;
@end

@interface CLLocationManager : NSObject
@property (nonatomic, assign) id delegate;
- (void)startUpdatingLocation;
- (void)stopUpdatingLocation;
@end