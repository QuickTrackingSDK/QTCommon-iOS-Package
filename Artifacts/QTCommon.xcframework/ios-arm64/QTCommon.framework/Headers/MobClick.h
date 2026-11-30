//
//  MobClick.h
//  Analytics
//
//  Copyright (C) 2010-2017 Umeng.com . All rights reserved.

#import <UIKit/UIKit.h>
#import <Foundation/Foundation.h>
@class QTExposureData;

typedef void (^QTShareResultHandler)(id __nullable result, NSError *__nullable error);

typedef NS_ENUM(NSInteger, DurationBGFGMode) {
    DurationBGFGModeDisabled = 0,   // 关闭 (不采集后台时长)
    DurationBGFGModeAutomatic = 1,  // 自动管理（由系统通知自动处理）
    DurationBGFGModeManual = 2,     // 手动管理（需开发者显式调用 API 触发）
};

@interface QTMobClick : NSObject

#pragma mark basics

///---------------------------------------------------------------------------------------
/// @name  设置
///---------------------------------------------------------------------------------------



#pragma mark event logs
///---------------------------------------------------------------------------------------
/// @name  页面计时
///---------------------------------------------------------------------------------------

/** 手动页面时长统计, 记录某个页面展示的时长.
 @param pageName 统计的页面名称.
 @param seconds 单位为秒，int型.
 */
+ (void)logPageView:(NSString *_Nonnull)pageName seconds:(int)seconds;

/** 自动页面时长统计, 开始记录某个页面展示时长.
 使用方法：必须配对调用beginLogPageView:和endLogPageView:两个函数来完成自动统计，若只调用某一个函数不会生成有效数据。
 在该页面展示时调用beginLogPageView:，当退出该页面时调用endLogPageView:
 @param pageName 统计的页面名称.
 */
+ (void)beginLogPageView:(NSString *_Nonnull)pageName;

/** 自动页面时长统计, 结束记录某个页面展示时长.
 使用方法：必须配对调用beginLogPageView:和endLogPageView:两个函数来完成自动统计，若只调用某一个函数不会生成有效数据。
 在该页面展示时调用beginLogPageView:，当退出该页面时调用endLogPageView:
 @param pageName 统计的页面名称.
 */
+ (void)endLogPageView:(NSString *_Nonnull)pageName;


///---------------------------------------------------------------------------------------
/// @name  事件统计
///---------------------------------------------------------------------------------------

/** 自定义事件,数量统计.
 @param  eventId 网站上注册的事件Id.
 */
+ (void)event:( NSString *_Nonnull) eventId;

/** 自定义事件,数量统计.
 使用前，请先到友盟App管理后台的设置->编辑自定义事件 中添加相应的事件ID，然后在工程中传入相应的事件ID
 */
+ (void)event:(NSString *_Nonnull)eventId attributes:(NSDictionary *_Nullable)attributes;

/**
    flutter 全埋点点击事件协议透传原生iOS通道
 */
+ (void)event:(NSString* _Nonnull)eventId autoTrackProperties:(NSDictionary * _Nullable)mAutoTrackProperties customProperties:(NSDictionary* _Nullable)mCustomProperties;

+ (void)event:(NSString *_Nonnull)eventId attributes:(NSDictionary *_Nullable)attributes counter:(int)number;

/** 自定义事件,时长统计.*/
+ (void)event:(NSString *_Nonnull)eventId durations:(int)millisecond;

/** 自定义事件,时长统计.
 使用前，请先到友盟App管理后台的设置->编辑自定义事件 中添加相应的事件ID，然后在工程中传入相应的事件ID.
 */
+ (void)event:(NSString *_Nonnull)eventId attributes:(NSDictionary *_Nullable)attributes durations:(int)millisecond;

/** 自定义事件,自定义事件页面信息 */
+ (void)event:(NSString *_Nonnull)eventId pageName:(NSString *_Nonnull)pageName;

/** 自定义事件,自定义事件页面信息*/
+ (void)event:(NSString *_Nonnull)eventId pageName:(NSString *_Nonnull)pageName attributes:(NSDictionary *_Nullable)attributes;

/** 自定义事件,自定义事件页面信息 */
+ (void)event:(NSString *_Nonnull)eventId attributes:(NSDictionary *_Nullable)attributes counter:(int)number pageName:(NSString *_Nonnull)pageName;

/**
 开始事件计时
 @discussion
 若需要统计某个事件的持续时间，先在事件开始时调用 eventTimerStart:"Event" 记录事件开始时间，该方法并不会真正发送事件；
 随后在事件结束时，调用 eventTimerEnd: 进行上报数据。
 时间单位为毫秒。
 @param eventName 事件名称，不能为空或nil
 @return 返回eventId，用于后续暂停、恢复或结束计时操作
 */
+ (NSString *_Nonnull)eventTimerStart:(NSString *_Nonnull)eventName;

/**
 设置计时事件的自定义属性
 @discussion
 为指定的计时事件设置自定义属性，在事件结束上报时会携带这些属性信息。
 必须在调用 eventTimerStart: 之后调用才有效。
 @param eventId 事件的eventId，必须与eventTimerStart:中的返回的eventId一致
 @param propertyDict 自定义属性字典，可以为nil
 */
+ (void)setTimer:(NSString *_Nonnull)eventId withProperties:(nullable NSDictionary *)propertyDict;

/**
 暂停事件计时
 @discussion
 暂停指定事件的计时，可以多次暂停和恢复计时，时间会累加计算。
 多次调用 eventTimerPause: 时，只有首次有效，后续调用会被忽略。
 @param eventId 事件的 eventId，必须与eventTimerStart:中的返回的eventId一致
 */
+ (void)eventTimerPause:(NSString *_Nonnull)eventId;

/**
 恢复事件计时
 @discussion
 恢复已暂停事件的计时，继续累计事件持续时间。
 多次调用 eventTimerResume: 时，只有首次有效，后续调用会被忽略。
 @param eventId 事件的 eventId，必须与eventTimerStart:中的返回的eventId一致
 */
+ (void)eventTimerResume:(NSString *_Nonnull)eventId;

/**
 结束事件计时
 @discussion
 结束指定事件的计时并上报数据，上报的数据包含事件名称和累计的持续时间。
 多次调用 eventTimerEnd: 时，以首次调用为准，后续调用会被忽略。
 @param eventId 事件的 eventId，必须与eventTimerStart:中的返回的eventId一致
 */
+ (void)eventTimerEnd:(NSString *_Nonnull)eventId;

#pragma mark - 后台时长相关 API

/**
 设置后台时长采集模式
 @discussion
 开启后台计时的开关，默认关闭 DurationBGFGModeDisabled。
 @param mode 后台时长采集模式
    - DurationBGFGModeDisabled: 关闭 (不采集后台时长)
    - DurationBGFGModeAutomatic: 自动管理（由系统通知自动处理）
    - DurationBGFGModeManual: 手动管理（需开发者显式调用 API 触发）
 */
+ (void)setBackgroundForegroundMode:(NSInteger)mode;

/**
 设置后台事件时间状态
 @discussion
 仅在手动管理模式下生效。
 @param isBackground 是否处于后台状态
    - 进入前台，设置 0（isBackground = 0），暂停所有的后台计时器
    - 进入后台，设置 1（isBackground = 1），开启/恢复所有的后台计时器
 */
+ (void)setBackgroundEventTimeState:(BOOL)isBackground;

+ (void)reportUserEmail:(NSString*_Nonnull)userEmail andUserMobile:(NSString*_Nonnull)userMobile;

#pragma mark - user methods

+ (void)profileSignInWithPUID:(NSString *_Nonnull)puid;
/** active user sign-in.
 使用sign-In函数后，如果结束该PUID的统计，需要调用sign-Off函数
 @param puid : user's ID
 @param provider : 不能以下划线"_"开头，使用大写字母和数字标识; 如果是上市公司，建议使用股票代码。
 */
+ (void)profileSignInWithPUID:(NSString *_Nonnull)puid provider:(NSString *_Nonnull)provider;

/** active user sign-off.
 停止sign-in PUID的统计
 */
+ (void)profileSignOff;

///---------------------------------------------------------------------------------------
/// @name 地理位置设置
/// 需要链接 CoreLocation.framework 并且 #import <CoreLocation/CoreLocation.h>
///---------------------------------------------------------------------------------------

/** 设置经纬度信息
 @param latitude 纬度.
 @param longitude 经度.
 */
+ (void)setLatitude:(double)latitude longitude:(double)longitude;

///---------------------------------------------------------------------------------------
/// @name Utility函数
///---------------------------------------------------------------------------------------

/** 判断设备是否越狱，依据是否存在apt和Cydia.app
 */
+ (BOOL)isJailbroken;

/** 判断App是否被破解
 */
+ (BOOL)isPirated;

/** 设置 app secret
 @param secret string
 */
+ (void)setSecret:(NSString *_Nonnull)secret;
/**
 * 设置关注事件是否首次触发,只关注eventList前五个合法eventID.只要已经保存五个,此接口无效
 */
+(void)setFirstLaunchEvent:(NSArray *_Nonnull)eventList;

/** 设置是否自动采集页面, 默认NO(不自动采集).
 @param value 设置为YES, umeng SDK 会将自动采集页面信息
 */
+ (void)setAutoPageEnabled:(BOOL)value;

/**
 * 设置超级事件属性 键值对 会覆盖同名的key
 */
+(void) registerSuperProperty:(NSDictionary *_Nonnull)property;

/**
 *
 * 删除指定超级事件属性
 @param propertyName string
 */
+(void) unregisterSuperProperty:(NSString *_Nonnull)propertyName;

/**
 *
 * 获取指定超级事件属性
 * @param propertyName string
 * @return string
 */
+(NSString *_Nullable)getSuperProperty:(NSString *_Nonnull)propertyName;

/**
 * 获取超级事件所有属性；如果不存在，则返回空。
 */
+(NSDictionary *_Nonnull)getSuperProperties;

/**
 *清空所有超级事件属性。
 */
+(void)clearSuperProperties;


/**
 * 设置超级事件属性 键值对 会覆盖同名的key
 */
+(void)registerGlobalProperty:(NSDictionary * _Nonnull)property;

/**
 *
 * 获取指定全局属性值
 @param propertyName string
 * @discussion 动态全局属性优先：若动态属性中存在同名 key 则返回动态属性的值，
 * 不存在则返回静态全局属性值
 */
+(NSString *_Nullable) getGlobalProperty:(NSString *_Nonnull)propertyName;

/**
 *
 * 删除指定超级事件属性
 @param propertyName string
 */
+(void) unregisterGlobalProperty:(NSString *_Nonnull)propertyName;

/**
 * 获取所有全局属性值；如果不存在，则返回空。
 * @discussion 返回合并动态全局属性后的值，如果动态属性同名 key 会覆盖静态全局属性值
 */
+(NSDictionary *_Nullable)getGlobalProperties;

/**
 *清空所有超级事件属性。
 */
+(void)clearGlobalProperties;

/**
 *设置埋点动态通用属性
 *@param dynamicGlobalPropertyBlock 动态全局属性，其优先级大于全局属性。
 *       传入 dynamicGlobalPropertyBlock动态全局属性会替换之前注册的，传入 nil 可清除已注册的动态全局属性。
 *@discussion 重要提示：
 * 1. 该 block 会在事件上报的串行队列中同步执行
 * 2. 请确保 block 执行快速（<10ms），避免执行耗时操作（如网络请求、文件IO）
 * 3. 禁止在 block 内部调用任何 MobClick 相关的方法，否则可能导致死锁
 * 4. block 应该是线程安全的，可能会在不同线程中被调用
 */
+(void)registerDynamicGlobalProperty:(NSDictionary<NSString *, id> *_Nonnull(^_Nullable)(void)) dynamicGlobalPropertyBlock;

/**
 *获取当前动态通用属性
 *@return 动态全局属性字典，若未注册或返回无效则返回 nil
 */
+(nullable NSDictionary<NSString *, id> *)getDynamicGlobalProperty;

/**
 *集成测试。
 */
+ (BOOL)handleUrl:(NSURL *_Nonnull)url;


/** 设置是否自动采集点击事件, 默认NO(不自动采集).
 @param value 设置为YES, umeng SDK 会将自动采集点击事件
 */
+ (void)setAutoEventEnabled:(BOOL)value;

/*
 * 分享参数化 获取API
 * @param url, 分享页面的url，必须传入
 * @param params 可能的分享参数，可以为null
 * {
 *   @"title": 分享标题, //可为null,最大长度 4*1024
 *   @"shareId": 来源分享Id, //可为 null
 *   @"campaign": 分享活动, //可为 null,最大长度 4*1024
 *   ... 待扩展
 * }
 * @param timeout 请求超时时间，单位秒，有效值范围：0~10（包含0和10），如果传入0，则使用sdk内部默认值3秒
 * @param shareResultHandler 结果回调对象，必须传入，不能为null
 */

+(void)requestShareParams:(nonnull NSString *)url
                   params:(nonnull NSDictionary *)params
                  timeout:(int)timeout
       shareResultHandler:(nonnull QTShareResultHandler)shareResultHandler;

/*
 * 来源分享参数获取 API
 * return @{ @"$$_ref_share_id": @"xxxxx", @"$$_ref_share_url": @"xxxxx"}
 **/

+(nonnull NSDictionary *)getRefShareParams;

//添加曝光视图
+ (void)addViewForExposure:(UIView *_Nullable)view withData:(QTExposureData *_Nullable)data;

//移除曝光视图
+ (void)removeViewForExposure:(UIView *_Nullable)view withExposureIdentifier:(nullable NSString *)identifier;

+(NSString *_Nullable)getPUID;

/**
 * 设置AB属性 键值对 先清空原有的AB属性，再把本次的设置进去
 */
+(void)resetABTestProperty:(NSArray *_Nonnull)abProperty;


@end


