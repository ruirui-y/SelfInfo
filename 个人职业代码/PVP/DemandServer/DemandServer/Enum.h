#ifndef ENUM_H
#define ENUM_H

enum ReqID_TCP
{
	ID_GET_VARIFY_CODE                      = 1001,			    // 获取验证码
	ID_REG_USER		                        = 1002,			    // 注册用户
    ID_RESET_PWD                            = 1003,             // 重置密码
    ID_LOGIN_USER                           = 1004,             // 登录用户
    ID_LOGIN_REQUEST                        = 1005,             // 登录请求
    ID_LOGIN_RESPONSE                       = 1006,             // 登录响应
    ID_NOTIFY_OFF_LINE_REQUEST              = 1007,				// 通知用户下线请求
    ID_NOTIFY_OFF_LINE_RESPONSE             = 1008,				// 通知用户下线响应
    ID_ADD_USER_VR_DEVICE_REQUEST           = 1009,				// 添加用户VR设备请求
    ID_ADD_USER_VR_DEVICE_RESPONSE          = 1010,				// 添加用户VR设备响应
    ID_DEL_USER_VR_DEVICE_REQUEST           = 1011,				// 删除用户VR设备请求
    ID_DEL_USER_VR_DEVICE_RESPONSE          = 1012,				// 删除用户VR设备响应
    ID_CHECK_VR_DEVICE_REQUEST              = 1013,				// 检查VR设备请求
    ID_CHECK_VR_DEVICE_RESPONSE             = 1014,				// 检查VR设备响应
    ID_UPDATE_DEVICE_NICK_REQUEST           = 1015,				// 更新VR设备昵称请求
    ID_UPDATE_DEVICE_NICK_RESPONSE          = 1016,				// 更新VR设备昵称响应
    ID_USER_OFF_LINE_REQUEST                = 1017,				// 用户下线请求
    ID_USER_OFF_LINE_RESPONSE               = 1018,				// 用户下线响应
    ID_USER_HEART_BEAT_REQUEST              = 1019,				// 用户心跳请求
    ID_USER_HEART_BEAT_RESPONSE             = 1020,				// 用户心跳响应
};

enum Modules
{
	REGISTERMOD		                        = 0,				// 注册模块
	LOGINMOD		                        = 1,				// 登录模块
};

enum ErrorCodes
{
    SUCCESS                                 = 0,
    LOGIN_USER_EXIT_ERR                     = 1,                // 登录失败
    LOGIN_PWD_ERR                           = 2,                // 密码错误
    LOGIN_USER_NOT_EXIST_ERR                = 3,                // 用户不存在
    JSON_ERR                                = 4,                // JSON解析失败
    DEL_DEVICE_ERR                          = 5,                // 删除设备失败
    ADD_DEVICE_ERR                          = 6,                // 添加设备失败
    UPDATE_DEVICE_NICK_ERR                  = 7,                // 更新设备昵称失败
};

/* 标签错误类型 */
enum TipErr {
    TIP_SUCCESS                             = 0,
    TIP_EMAIL_ERR                           = 1,
    TIP_PWD_ERR                             = 2,
    TIP_CONFIRM_ERR                         = 3,
    TIP_PWD_CONFIRM                         = 4,
    TIP_VERIFY_ERR                          = 5,
    TIP_USER_ERR                            = 6
};

enum ClickLabelState
{
    Normal = 0,                                                 // 普通状态
    Selected = 1,                                               // 选中状态
};

/* 数据库 查询类型 */
enum SqlQueryType
{
    SQT_USER,                                                   // 查询User表
    SQT_DEVICE,                                                 // 查询Device表
    SQT_USER_INFO,                                              // 获取用户信息
};

/* 数据库 插入或者删除等事务类型 */
enum SqlUpdateType
{
    SUT_USER_UPDATE_CDC,                                        // 更新User表的当前设备数量字段
};
#endif // ENUM_H