//
//  GravityDockSDK.h
//  GravityDockSDK
//
//  iOS 版 GravityDockSDK 唯一 public umbrella header。
//  对外 API 与类名尽量与 Android GravityDockSDK 保持一致；工程组织与模块通讯方式参考 GravityPostback-iOS。
//

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>

#pragma mark - 模块类型（对应 Android GDModuleType）

typedef NS_ENUM(NSInteger, GDModuleType) {
    GDModuleType_ALL = 0,                 // 所有模块
    GDModuleType_USER,                    // 宿主 App
    GDModuleType_GravityDock,             // GravityDock 核心适配器
    GDModuleType_CHANNEL,                 // GravityDock 对接的渠道
    GDModuleType_SDK,                     // GravityDock 对接的三方 SDK
    GDModuleType_ALL_NO_USER,             // GravityDock + CHANNEL + SDK
    GDModuleType_ALL_GravityDock_SDK,     // CHANNEL + SDK
};

#pragma mark - 调用事件类型（对应 Android GDModuleFunctionType）

typedef NS_ENUM(NSInteger, GDModuleFunctionType) {
    GDModuleFunctionType_SHOW_USER_AGREE = 0,
    GDModuleFunctionType_GET_CHANNEL,

    GDModuleFunctionType_ACCOUNT_LOGIN,
    GDModuleFunctionType_ACCOUNT_LOGOUT,
    GDModuleFunctionType_ACCOUNT_USER_CENTER,
    GDModuleFunctionType_ACCOUNT_HAS_REAL_NAME,
    GDModuleFunctionType_ACCOUNT_REAL_NAME,

    GDModuleFunctionType_PAY_START_PAY,

    GDModuleFunctionType_STAT_FLUSH,
    GDModuleFunctionType_STAT_USER_SET,
    GDModuleFunctionType_STAT_USER_SETONCE,
    GDModuleFunctionType_STAT_USER_INCREMENT,
    GDModuleFunctionType_STAT_USER_MAX,
    GDModuleFunctionType_STAT_USER_MIN,
    GDModuleFunctionType_STAT_USER_APPEND,
    GDModuleFunctionType_STAT_USER_UNIQAPPEND,
    GDModuleFunctionType_STAT_USER_DELETE,
    GDModuleFunctionType_STAT_USER_UNSET,
    GDModuleFunctionType_STAT_SUPER_PROPERTIES,
    GDModuleFunctionType_UNSET_SUPER_PROPERTIES,
    GDModuleFunctionType_CLEAR_SUPER_PROPERTIES,

    GDModuleFunctionType_TRACK,
    GDModuleFunctionType_TRACK_REGISTER,
    GDModuleFunctionType_TRACK_LOGIN,
    GDModuleFunctionType_TRACK_LOGOUT,
    GDModuleFunctionType_TRACK_SHARE,
    GDModuleFunctionType_TRACK_PAY,
    GDModuleFunctionType_TRACK_WITHDRAW,
    GDModuleFunctionType_TRACK_AD_LOAD,
    GDModuleFunctionType_TRACK_AD_SHOW,
    GDModuleFunctionType_TRACK_AD_SKIP,
    GDModuleFunctionType_TRACK_AD_CLICK,
    GDModuleFunctionType_TRACK_AD_PLAY_START,
    GDModuleFunctionType_TRACK_AD_PLAY_END,

    GDModuleFunctionType_TRACK_VIEW_CONTENT,
    GDModuleFunctionType_TRACK_ADD_TO_CART,
    GDModuleFunctionType_TRACK_CHECKOUT,
    GDModuleFunctionType_TRACK_BIND_ACCOUNT,
    GDModuleFunctionType_TRACK_CREATE_ROLE,
    GDModuleFunctionType_TRACK_UPDATE_LEVEL,
    GDModuleFunctionType_TRACK_RATE_APP,
    GDModuleFunctionType_TRACK_QUEST_FINISH,
    GDModuleFunctionType_TRACK_ADD_PAYMENT_CHANNEL,

    GDModuleFunctionType_APP_START,
    GDModuleFunctionType_APP_EXIT,
    GDModuleFunctionType_ENABLE_LOG,

    GDModuleFunctionType_GAME_BEGIN,
    GDModuleFunctionType_GAME_END,
    GDModuleFunctionType_FLOAT_WINDOW_SHOW,
    GDModuleFunctionType_FLOAT_WINDOW_HIDE,
    GDModuleFunctionType_SUPPORT_NO_LOGIN_PAY,

    GDModuleFunctionType_LOAD_AD,
    GDModuleFunctionType_SHOW_AD,
    GDModuleFunctionType_IS_READY_AD,
};

#pragma mark - 回调事件类型（对应 Android GDModuleCallbackType）

typedef NS_ENUM(NSInteger, GDModuleCallbackType) {
    GDModuleCallbackType_SDK_INIT_SUCCESS = 0,
    GDModuleCallbackType_SDK_INIT_FAIL,
    GDModuleCallbackType_APP_ON_EXIT,

    GDModuleCallbackType_ACCOUNT_LOGIN_SUCCESS,
    GDModuleCallbackType_ACCOUNT_LOGIN_FAIL,
    GDModuleCallbackType_ACCOUNT_LOGIN_CANCEL,
    GDModuleCallbackType_ACCOUNT_ON_LOGOUT,
    GDModuleCallbackType_ACCOUNT_ON_REAL_NAME,
    GDModuleCallbackType_ACCOUNT_ON_ANTI_ADDICTION,

    GDModuleCallbackType_PAY_PAY_SUCCESS,
    GDModuleCallbackType_PAY_PAY_FAIL,
    GDModuleCallbackType_PAY_PAY_CANCEL,

    GDModuleCallbackType_AD_ON_LOADED,
    GDModuleCallbackType_AD_ON_FAILED,
    GDModuleCallbackType_AD_ON_PLAY_START,
    GDModuleCallbackType_AD_ON_PLAY_END,
    GDModuleCallbackType_AD_ON_PLAY_FAILED,
    GDModuleCallbackType_AD_ON_CLOSED,
    GDModuleCallbackType_AD_ON_CLICKED,
    GDModuleCallbackType_AD_ON_SKIP,
    GDModuleCallbackType_AD_ON_REWARD,
};

#pragma mark - 广告类型（对应 Android GravityDockSDKAd.GDAdSdkType / GDAdType）

typedef NS_ENUM(NSInteger, GDAdSdkType) {
    GDAdSdkType_ALL = 0,
    GDAdSdkType_TAKU,
    GDAdSdkType_TOPON,
    GDAdSdkType_TOBID,
    GDAdSdkType_PANGLE,
    GDAdSdkType_SIGMOB,
    GDAdSdkType_APPLOVIN,
};

typedef NS_ENUM(NSInteger, GDAdType) {
    GDAdType_BANNER = 0,
    GDAdType_REWARD,
    GDAdType_INTERSTITIAL,
    GDAdType_SPLASH,
    GDAdType_NATIVE,
};

#pragma mark - 模块协议（对应 Android GravityDockSDKModuleBase）

/**
 * 所有渠道 / 统计 / 广告模块必须遵守该协议，并保证可由无参 init 创建。
 * 模块类名写在 GravityDock.config 的 sdks[].className 中，由 NSClassFromString 反射加载。
 */
@protocol GravityDockSDKModuleBase <NSObject>

- (NSString *)sdkId;
- (NSString *)sdkVersion;
- (NSString *)adapterVersion;

// properties 为打包时注入的配置（对应 Android preInitSDK 的 config 参数）
- (void)preInitSDK:(NSDictionary *)properties;

// userProperties 为宿主传入参数，runtimeProperties 为服务端下发并按 sdkId 分发的动态参数
- (void)initSDK:(NSDictionary *)userProperties runtimeProperties:(NSDictionary *)runtimeProperties;

- (void)onUserAgree;

// 返回非 nil 表示该模块消费了本次调用；总线遇到第一个非 nil 结果即停止
- (NSObject *)onCallFunctionFrom:(GDModuleType)fromModuleType
                              to:(GDModuleType)toModuleType
                    functionType:(GDModuleFunctionType)functionType
                      properties:(NSArray *)properties;
- (NSObject *)onCallBackFrom:(GDModuleType)fromModuleType
                          to:(GDModuleType)toModuleType
                 callBackType:(GDModuleCallbackType)callBackType
                   properties:(NSArray *)properties;

// 定向调用：例如广告调度、引力引擎演练（dryRunEvent）
- (NSObject *)onCallFunctionFromSdkId:(NSString *)fromSdkId
                               toSdkId:(NSString *)toSdkId
                          functionName:(NSString *)functionName
                          functionType:(GDModuleFunctionType)functionType
                            properties:(NSArray *)properties;
- (NSObject *)onCallBackFromSdkId:(NSString *)fromSdkId
                          toSdkId:(NSString *)toSdkId
                      callBackName:(NSString *)callBackName
                      callBackType:(GDModuleCallbackType)callBackType
                        properties:(NSArray *)properties;

@optional
- (void)application:(UIApplication *)application didFinishLaunchingWithOptions:(NSDictionary *)launchOptions;
- (void)scene:(UIScene *)scene willConnectToSession:(UISceneSession *)session options:(UISceneConnectionOptions *)connectionOptions API_AVAILABLE(ios(13.0));
- (void)application:(UIApplication *)application openURL:(NSURL *)url options:(NSDictionary<UIApplicationOpenURLOptionsKey, id> *)options;
- (void)scene:(UIScene *)scene openURLContexts:(NSSet<UIOpenURLContext *> *)URLContexts API_AVAILABLE(ios(13.0));
- (void)applicationDidBecomeActive:(UIApplication *)application;
- (void)application:(UIApplication *)application continueUserActivity:(NSUserActivity *)userActivity restorationHandler:(void (^)(NSArray<id<UIUserActivityRestoring>> *))restorationHandler;

@end

#pragma mark - 宿主回调协议

@protocol GravityDockSDKListener <NSObject>
- (void)onAppExit;
- (void)onInitSuccess;
- (void)onInitFail:(NSString *)error;
@end

@protocol GravityDockSDKAccountListener <NSObject>
- (void)onLoginSuccess:(NSDictionary *)properties;
- (void)onLoginFail:(NSString *)msg;
- (void)onLoginCancel;
- (void)onLogout;
- (void)onRealName;
- (void)onAntiAddiction;
@end

@protocol GravityDockSDKPayListener <NSObject>
- (void)onPaySuccess:(NSDictionary *)properties;
- (void)onPayFail:(NSString *)msg;
- (void)onPayCancel;
@end

@protocol GravityDockSDKAdListener <NSObject>
- (void)onAdLoaded:(GDAdType)adType adId:(NSString *)adId sdkType:(GDAdSdkType)sdkType;
- (void)onAdFailed:(GDAdType)adType adId:(NSString *)adId sdkType:(GDAdSdkType)sdkType error:(NSString *)error;
- (void)onAdPlayStart:(GDAdType)adType adId:(NSString *)adId sdkType:(GDAdSdkType)sdkType adInfo:(NSDictionary *)adInfo;
- (void)onAdPlayEnd:(GDAdType)adType adId:(NSString *)adId sdkType:(GDAdSdkType)sdkType adInfo:(NSDictionary *)adInfo;
- (void)onAdPlayFailed:(GDAdType)adType adId:(NSString *)adId sdkType:(GDAdSdkType)sdkType adInfo:(NSDictionary *)adInfo error:(NSString *)error;
- (void)onAdClosed:(GDAdType)adType adId:(NSString *)adId sdkType:(GDAdSdkType)sdkType adInfo:(NSDictionary *)adInfo;
- (void)onReward:(GDAdType)adType adId:(NSString *)adId sdkType:(GDAdSdkType)sdkType adInfo:(NSDictionary *)adInfo;
- (void)onAdSkip:(GDAdType)adType adId:(NSString *)adId sdkType:(GDAdSdkType)sdkType adInfo:(NSDictionary *)adInfo;
- (void)onAdPlayClicked:(GDAdType)adType adId:(NSString *)adId sdkType:(GDAdSdkType)sdkType adInfo:(NSDictionary *)adInfo;
@end

#pragma mark - 日志

@interface GDLog : NSObject
+ (BOOL)isDebug;
+ (void)setDebug:(BOOL)debug;
+ (void)v:(NSString *)msg;
+ (void)d:(NSString *)msg;
+ (void)i:(NSString *)msg;
+ (void)w:(NSString *)msg;
+ (void)e:(NSString *)msg;
+ (void)e:(NSString *)msg error:(NSError *)error;
@end

#pragma mark - 统一支付参数（对应 Android GravityDockPayParams）

@interface GravityDockPayParams : NSObject
@property (nonatomic, readonly) double amount;
@property (nonatomic, readonly) NSString *paypointCode;
@property (nonatomic, readonly) NSString *productName;
@property (nonatomic, readonly) NSString *productDesc;
@property (nonatomic, readonly) NSString *productId;
@property (nonatomic, readonly) int productCount;
@property (nonatomic, readonly) NSString *merchantOrderNo;
@property (nonatomic, readonly) NSDictionary *ext;

- (instancetype)initWithAmount:(double)amount
                  paypointCode:(NSString *)paypointCode
                   productName:(NSString *)productName
                   productDesc:(NSString *)productDesc
                     productId:(NSString *)productId
                  productCount:(int)productCount
               merchantOrderNo:(NSString *)merchantOrderNo
                           ext:(NSDictionary *)ext;
- (NSDictionary *)toJson;
@end

/**
 * 链式写法（对应 Android GravityDockPayParams.Builder），build 会在金额/数量非法时抛 NSInvalidArgumentException。
 */
@interface GravityDockPayParamsBuilder : NSObject
- (instancetype)initWithAmount:(double)amount;
- (GravityDockPayParamsBuilder *)paypointCode:(NSString *)paypointCode;
- (GravityDockPayParamsBuilder *)productName:(NSString *)productName;
- (GravityDockPayParamsBuilder *)productDesc:(NSString *)productDesc;
- (GravityDockPayParamsBuilder *)productId:(NSString *)productId;
- (GravityDockPayParamsBuilder *)productCount:(int)productCount;
- (GravityDockPayParamsBuilder *)merchantOrderNo:(NSString *)merchantOrderNo;
- (GravityDockPayParamsBuilder *)ext:(NSDictionary *)ext;
- (GravityDockPayParams *)build;
@end

#pragma mark - 门面：GravityDockSDK

@interface GravityDockSDK : NSObject

+ (id<GravityDockSDKListener>)gravityDockSDKListener;
+ (void)setGravityDockSDKListener:(id<GravityDockSDKListener>)listener;

// userProperties 可传 nil；配置从 main bundle 的 GravityDock.config 读取
+ (void)initSDKWithListener:(id<GravityDockSDKListener>)listener userProperties:(NSDictionary *)userProperties;
+ (void)initSDKWithListener:(id<GravityDockSDKListener>)listener;
+ (void)setLogEnabled:(BOOL)enabled;

+ (void)appStart;
+ (void)appStart:(UIViewController *)viewController;
+ (void)exitApp;
+ (void)exitApp:(UIViewController *)viewController;
+ (void)gameBegin;
+ (void)gameBegin:(UIViewController *)viewController;
+ (void)gameEnd;
+ (void)gameEnd:(UIViewController *)viewController;
+ (void)showFloatWindow;
+ (void)showFloatWindow:(UIViewController *)viewController;
+ (void)hideFloatWindow;
+ (void)hideFloatWindow:(UIViewController *)viewController;
+ (void)showUserAgree;
+ (void)showUserAgree:(UIViewController *)viewController;
+ (void)onUserAgree;
+ (void)onUserAgree:(UIViewController *)viewController;

// 生命周期转发（参考 GravityPostback-iOS，由 Manager 广播给所有模块）
+ (void)application:(UIApplication *)application didFinishLaunchingWithOptions:(NSDictionary *)launchOptions;
+ (void)scene:(UIScene *)scene willConnectToSession:(UISceneSession *)session options:(UISceneConnectionOptions *)connectionOptions API_AVAILABLE(ios(13.0));
+ (void)application:(UIApplication *)application openURL:(NSURL *)url options:(NSDictionary<UIApplicationOpenURLOptionsKey, id> *)options;
+ (void)scene:(UIScene *)scene openURLContexts:(NSSet<UIOpenURLContext *> *)URLContexts API_AVAILABLE(ios(13.0));
+ (void)applicationDidBecomeActive:(UIApplication *)application;
+ (void)application:(UIApplication *)application continueUserActivity:(NSUserActivity *)userActivity restorationHandler:(void (^)(NSArray<id<UIUserActivityRestoring>> *))restorationHandler;

@end

#pragma mark - 门面：GravityDockSDKAccount

@interface GravityDockSDKAccount : NSObject
+ (id<GravityDockSDKAccountListener>)gravityDockLoginListener;
+ (void)setGravityDockLoginListener:(id<GravityDockSDKAccountListener>)listener;
+ (void)loginWithListener:(id<GravityDockSDKAccountListener>)loginListener viewController:(UIViewController *)viewController;
+ (void)loginWithListener:(id<GravityDockSDKAccountListener>)loginListener;
+ (void)logout;
+ (void)userCenter;
+ (BOOL)hasRealName;
+ (void)realName;
@end

#pragma mark - 门面：GravityDockSDKPay

@interface GravityDockSDKPay : NSObject
+ (id<GravityDockSDKPayListener>)gravityDockPayListener;
+ (void)setGravityDockPayListener:(id<GravityDockSDKPayListener>)listener;
+ (void)payWithParams:(GravityDockPayParams *)payParams listener:(id<GravityDockSDKPayListener>)payListener viewController:(UIViewController *)viewController;
+ (void)payWithParams:(GravityDockPayParams *)payParams listener:(id<GravityDockSDKPayListener>)payListener;
@end

#pragma mark - 门面：GravityDockSDKAd

@interface GravityDockSDKAd : NSObject
+ (id<GravityDockSDKAdListener>)gravityDockAdListener;
+ (void)setAdListener:(id<GravityDockSDKAdListener>)listener;
+ (void)loadAd:(GDAdType)adType adId:(NSString *)adId sdkType:(GDAdSdkType)sdkType;
+ (void)loadAd:(GDAdType)adType adId:(NSString *)adId;
+ (BOOL)isReadyAd:(GDAdType)adType adId:(NSString *)adId sdkType:(GDAdSdkType)sdkType;
+ (BOOL)isReadyAd:(GDAdType)adType adId:(NSString *)adId;
+ (NSObject *)showAd:(GDAdType)adType adId:(NSString *)adId sdkType:(GDAdSdkType)sdkType;
+ (NSObject *)showAd:(GDAdType)adType adId:(NSString *)adId;
@end

#pragma mark - 门面：GravityDockSDKTrack

@interface GravityDockSDKTrack : NSObject

+ (void)flush;
+ (void)userSet:(NSDictionary *)properties;
+ (void)userSetOnce:(NSDictionary *)properties;
+ (void)userIncrement:(NSString *)key value:(NSNumber *)value;
+ (void)userIncrement:(NSDictionary *)properties;
+ (void)userMax:(NSString *)key value:(NSNumber *)value;
+ (void)userMin:(NSString *)key value:(NSNumber *)value;
+ (void)userAppend:(NSDictionary *)properties;
+ (void)userUniqAppend:(NSDictionary *)properties;
+ (void)userDelete;
+ (void)userUnset:(NSString *)key;
+ (void)userUnsetProperties:(NSDictionary *)properties;
+ (void)setSuperProperties:(NSDictionary *)properties;
+ (void)unsetSuperProperties:(NSString *)propertie;
+ (void)clearSuperProperties;

+ (void)track:(NSString *)eventName properties:(NSDictionary *)properties otherParams:(NSDictionary *)otherParams;
+ (void)track:(NSString *)eventName properties:(NSDictionary *)properties;
+ (void)track:(NSString *)eventName otherParams:(NSDictionary *)otherParams;
+ (void)track:(NSString *)eventName;

+ (void)trackRegisterEvent:(NSDictionary *)otherParams;
+ (void)trackRegisterEvent;
+ (void)trackLoginEvent:(NSDictionary *)otherParams;
+ (void)trackLoginEvent;
+ (void)trackLogoutEvent:(NSDictionary *)otherParams;
+ (void)trackLogoutEvent;
+ (void)trackShareEvent:(NSDictionary *)otherParams;
+ (void)trackShareEvent;

// payAmount 单位：分
+ (void)trackPayEvent:(int)payAmount payType:(NSString *)payType orderId:(NSString *)orderId payReason:(NSString *)payReason payMethod:(NSString *)payMethod otherParams:(NSDictionary *)otherParams;
+ (void)trackPayEvent:(int)payAmount payType:(NSString *)payType orderId:(NSString *)orderId payReason:(NSString *)payReason payMethod:(NSString *)payMethod;
+ (void)trackWithdrawEvent:(int)payAmount payType:(NSString *)payType orderId:(NSString *)orderId payReason:(NSString *)payReason payMethod:(NSString *)payMethod otherParams:(NSDictionary *)otherParams;
+ (void)trackWithdrawEvent:(int)payAmount payType:(NSString *)payType orderId:(NSString *)orderId payReason:(NSString *)payReason payMethod:(NSString *)payMethod;

// ecpm 单位：元
+ (void)trackAdLoadEvent:(NSString *)adUnionType adPlacementId:(NSString *)adPlacementId adSourceId:(NSString *)adSourceId adType:(NSString *)adType adnType:(NSString *)adnType otherParams:(NSDictionary *)otherParams;
+ (void)trackAdLoadEvent:(NSString *)adUnionType adPlacementId:(NSString *)adPlacementId adSourceId:(NSString *)adSourceId adType:(NSString *)adType adnType:(NSString *)adnType;
+ (void)trackAdShowEvent:(NSString *)adUnionType adPlacementId:(NSString *)adPlacementId adSourceId:(NSString *)adSourceId adType:(NSString *)adType adnType:(NSString *)adnType ecpm:(float)ecpm otherParams:(NSDictionary *)otherParams;
+ (void)trackAdShowEvent:(NSString *)adUnionType adPlacementId:(NSString *)adPlacementId adSourceId:(NSString *)adSourceId adType:(NSString *)adType adnType:(NSString *)adnType ecpm:(float)ecpm;
+ (void)trackAdSkipEvent:(NSString *)adUnionType adPlacementId:(NSString *)adPlacementId adSourceId:(NSString *)adSourceId adType:(NSString *)adType adnType:(NSString *)adnType ecpm:(float)ecpm otherParams:(NSDictionary *)otherParams;
+ (void)trackAdSkipEvent:(NSString *)adUnionType adPlacementId:(NSString *)adPlacementId adSourceId:(NSString *)adSourceId adType:(NSString *)adType adnType:(NSString *)adnType ecpm:(float)ecpm;
+ (void)trackAdClickEvent:(NSString *)adUnionType adPlacementId:(NSString *)adPlacementId adSourceId:(NSString *)adSourceId adType:(NSString *)adType adnType:(NSString *)adnType ecpm:(float)ecpm otherParams:(NSDictionary *)otherParams;
+ (void)trackAdClickEvent:(NSString *)adUnionType adPlacementId:(NSString *)adPlacementId adSourceId:(NSString *)adSourceId adType:(NSString *)adType adnType:(NSString *)adnType ecpm:(float)ecpm;
+ (void)trackAdPlayStartEvent:(NSString *)adUnionType adPlacementId:(NSString *)adPlacementId adSourceId:(NSString *)adSourceId adType:(NSString *)adType adnType:(NSString *)adnType ecpm:(float)ecpm otherParams:(NSDictionary *)otherParams;
+ (void)trackAdPlayStartEvent:(NSString *)adUnionType adPlacementId:(NSString *)adPlacementId adSourceId:(NSString *)adSourceId adType:(NSString *)adType adnType:(NSString *)adnType ecpm:(float)ecpm;
+ (void)trackAdPlayEndEvent:(NSString *)adUnionType adPlacementId:(NSString *)adPlacementId adSourceId:(NSString *)adSourceId adType:(NSString *)adType adnType:(NSString *)adnType ecpm:(float)ecpm duration:(int)duration isPlayOver:(BOOL)isPlayOver otherParams:(NSDictionary *)otherParams;
+ (void)trackAdPlayEndEvent:(NSString *)adUnionType adPlacementId:(NSString *)adPlacementId adSourceId:(NSString *)adSourceId adType:(NSString *)adType adnType:(NSString *)adnType ecpm:(float)ecpm duration:(int)duration isPlayOver:(BOOL)isPlayOver;

// GDT 标准行为事件
+ (void)trackViewContentEvent:(NSString *)type name:(NSString *)name idstr:(NSString *)idstr otherParams:(NSDictionary *)otherParams;
+ (void)trackViewContentEvent:(NSString *)type name:(NSString *)name idstr:(NSString *)idstr;
+ (void)trackAddToCartEvent:(NSString *)type name:(NSString *)name idstr:(NSString *)idstr number:(int)number success:(BOOL)success otherParams:(NSDictionary *)otherParams;
+ (void)trackAddToCartEvent:(NSString *)type name:(NSString *)name idstr:(NSString *)idstr number:(int)number success:(BOOL)success;
+ (void)trackAddToCartEvent:(NSString *)type name:(NSString *)name idstr:(NSString *)idstr number:(int)number success:(BOOL)success money:(double)money otherParams:(NSDictionary *)otherParams;
+ (void)trackAddToCartEvent:(NSString *)type name:(NSString *)name idstr:(NSString *)idstr number:(int)number success:(BOOL)success money:(double)money;
+ (void)trackCheckoutEvent:(NSString *)type name:(NSString *)name idstr:(NSString *)idstr number:(int)number isVirtualCurrency:(BOOL)isVirtualCurrency virtualCurrencyType:(NSString *)virtualCurrencyType currency:(NSString *)currency success:(BOOL)success otherParams:(NSDictionary *)otherParams;
+ (void)trackCheckoutEvent:(NSString *)type name:(NSString *)name idstr:(NSString *)idstr number:(int)number isVirtualCurrency:(BOOL)isVirtualCurrency virtualCurrencyType:(NSString *)virtualCurrencyType currency:(NSString *)currency success:(BOOL)success;
+ (void)trackCheckoutEvent:(NSString *)type name:(NSString *)name idstr:(NSString *)idstr number:(int)number isVirtualCurrency:(BOOL)isVirtualCurrency virtualCurrencyType:(NSString *)virtualCurrencyType currency:(NSString *)currency success:(BOOL)success money:(double)money otherParams:(NSDictionary *)otherParams;
+ (void)trackCheckoutEvent:(NSString *)type name:(NSString *)name idstr:(NSString *)idstr number:(int)number isVirtualCurrency:(BOOL)isVirtualCurrency virtualCurrencyType:(NSString *)virtualCurrencyType currency:(NSString *)currency success:(BOOL)success money:(double)money;
+ (void)trackBindAccountEvent:(NSString *)method success:(BOOL)success otherParams:(NSDictionary *)otherParams;
+ (void)trackBindAccountEvent:(NSString *)method success:(BOOL)success;
+ (void)trackCreateRoleEvent:(NSString *)role otherParams:(NSDictionary *)otherParams;
+ (void)trackCreateRoleEvent:(NSString *)role;
+ (void)trackUpdateLevelEvent:(int)level otherParams:(NSDictionary *)otherParams;
+ (void)trackUpdateLevelEvent:(int)level;
+ (void)trackRateAppEvent:(float)value otherParams:(NSDictionary *)otherParams;
+ (void)trackRateAppEvent:(float)value;
+ (void)trackQuestFinishEvent:(NSString *)idstr type:(NSString *)type name:(NSString *)name number:(int)number desc:(NSString *)desc success:(BOOL)success otherParams:(NSDictionary *)otherParams;
+ (void)trackQuestFinishEvent:(NSString *)idstr type:(NSString *)type name:(NSString *)name number:(int)number desc:(NSString *)desc success:(BOOL)success;
+ (void)trackAddPaymentChannelEvent:(NSString *)channel success:(BOOL)success otherParams:(NSDictionary *)otherParams;
+ (void)trackAddPaymentChannelEvent:(NSString *)channel success:(BOOL)success;

@end

#pragma mark - 总线（供模块内部使用，与 Android GravityDockSDKManager 对应）

@interface GravityDockSDKManager : NSObject
+ (void)initSDKModules;
+ (void)initSDKModulesWithBundle:(NSBundle *)bundle;
+ (BOOL)hasSDK:(NSString *)sdkId;
+ (void)registerModule:(id<GravityDockSDKModuleBase>)module;
+ (void)mergeProperties:(NSMutableDictionary *)target source:(NSDictionary *)source;
+ (NSDictionary *)merge:(NSDictionary *)first, ... NS_REQUIRES_NIL_TERMINATION;
+ (void)initSDK:(NSDictionary *)userProperties;
+ (void)onUserAgree:(UIViewController *)viewController;

+ (NSObject *)callModuleFrom:(GDModuleType)fromModuleType to:(GDModuleType)toModuleType functionType:(GDModuleFunctionType)functionType properties:(NSArray *)properties;
+ (NSObject *)callModuleFrom:(GDModuleType)fromModuleType to:(GDModuleType)toModuleType functionType:(GDModuleFunctionType)functionType;
+ (NSObject *)callBackFrom:(GDModuleType)fromModuleType to:(GDModuleType)toModuleType callBackType:(GDModuleCallbackType)callBackType properties:(NSArray *)properties;
+ (NSObject *)callBackFrom:(GDModuleType)fromModuleType to:(GDModuleType)toModuleType callBackType:(GDModuleCallbackType)callBackType;
+ (NSObject *)callModuleFromSdkId:(NSString *)fromSdkId toSdkId:(NSString *)toSdkId functionName:(NSString *)functionName functionType:(GDModuleFunctionType)functionType properties:(NSArray *)properties;
+ (NSObject *)callBackFromSdkId:(NSString *)fromSdkId toSdkId:(NSString *)toSdkId callBackName:(NSString *)callBackName callBackType:(GDModuleCallbackType)callBackType properties:(NSArray *)properties;

+ (void)application:(UIApplication *)application didFinishLaunchingWithOptions:(NSDictionary *)launchOptions;
+ (void)scene:(UIScene *)scene willConnectToSession:(UISceneSession *)session options:(UISceneConnectionOptions *)connectionOptions API_AVAILABLE(ios(13.0));
+ (void)application:(UIApplication *)application openURL:(NSURL *)url options:(NSDictionary<UIApplicationOpenURLOptionsKey, id> *)options;
+ (void)scene:(UIScene *)scene openURLContexts:(NSSet<UIOpenURLContext *> *)URLContexts API_AVAILABLE(ios(13.0));
+ (void)applicationDidBecomeActive:(UIApplication *)application;
+ (void)application:(UIApplication *)application continueUserActivity:(NSUserActivity *)userActivity restorationHandler:(void (^)(NSArray<id<UIUserActivityRestoring>> *))restorationHandler;
@end
