//
//  QTExposureListener.h
//  UMMobClick
//
//  Created by 付明玉 on 2025/3/31.
//  Copyright © 2025 UMeng. All rights reserved.
//

#import <UIKit/UIKit.h>

@class QTExposureData;

NS_ASSUME_NONNULL_BEGIN

@protocol QTExposureListener <NSObject>

@optional

- (BOOL)shouldExpose:(UIView *)view withData:(QTExposureData *)data;

- (void)didExpose:(UIView *)view withData:(QTExposureData *)data;

@end

NS_ASSUME_NONNULL_END
