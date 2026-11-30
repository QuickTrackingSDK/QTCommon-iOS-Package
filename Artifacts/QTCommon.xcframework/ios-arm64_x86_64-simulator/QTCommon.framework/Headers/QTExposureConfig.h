//
//  QTExposureConfig.h
//  QTCommon
//
//  Created by 付明玉 on 2025/3/28.
//  Copyright © 2025 UMeng. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

/// 自定义曝光配置类，处理曝光条件
@interface QTExposureConfig : NSObject

//可见面积比例阈值（0 到 1）
@property (nonatomic, assign) CGFloat visibleRadio;

//曝光时长阈值（单位：秒）
@property (nonatomic, assign) NSTimeInterval exposureMinDuration;

//是否允许重复曝光（默认为NO）
@property (nonatomic, assign) BOOL allowRepeatExposure;

- (instancetype)initWithVisibleRadio:(CGFloat)visibleRadio exposureMinDuration:(NSTimeInterval)exposureMinDuration allowRepeatExposure:(BOOL)allowRepeatExposure;

@end

NS_ASSUME_NONNULL_END
