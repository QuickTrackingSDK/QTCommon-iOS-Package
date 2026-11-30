//
//  QTExposureData.h
//  QTCommon
//
//  Created by 付明玉 on 2025/3/28.
//  Copyright © 2025 UMeng. All rights reserved.
//

#import <QTCommon/QTExposureConfig.h>
#import <QTCommon/QTExposureListener.h>

NS_ASSUME_NONNULL_BEGIN

/// 封装曝光事件的数据，包括事件名称、自定义属性、曝光标识符和曝光配置
@interface QTExposureData : NSObject

// 曝光配置
@property (nonatomic, copy) QTExposureConfig *exposureConfig;

// 自定义事件属性
@property (nonatomic, strong) NSDictionary<NSString *, id> *properties;

// 事件名称
@property (nonatomic, copy) NSString *event;

// view 的唯一标志
@property (nonatomic, copy, readonly) NSString *exposureIdentifier;

@property (nonatomic, weak) id<QTExposureListener> exposureListener;

// 初始化方法
- (instancetype)initWithEvent:(nonnull NSString *)event;

- (instancetype)initWithEvent:(nonnull NSString *)event properties:(nullable NSDictionary<NSString *, id> *)properties;

- (instancetype)initWithEvent:(nonnull NSString *)event properties:(nullable NSDictionary<NSString *, id> *)properties exposureConfig:(nullable QTExposureConfig *)exposureConfig;

- (instancetype)initWithEvent:(nonnull NSString *)event properties:(nullable NSDictionary<NSString *, id> *)properties exposureIdentifier:(nullable NSString *)exposureIdentifier;

- (instancetype)initWithEvent:(nonnull NSString *)event exposureConfig:(nullable QTExposureConfig *)exposureConfig exposureIdentifier:(nullable NSString *)exposureIdentifier;

- (instancetype)initWithEvent:(nonnull NSString *)event properties:(nullable NSDictionary<NSString *, id> *)properties exposureConfig:(nullable QTExposureConfig *)exposureConfig exposureIdentifier:(nullable NSString *)exposureIdentifier;

@end

NS_ASSUME_NONNULL_END
