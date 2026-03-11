#ifndef MACRO_H
#define MACRO_H

#define MSG_TYPE_TEXT									"text"
#define MSG_TYPE_IMAGE									"image"
#define MSG_TYPE_FILE									"file"

#define CHAT_COUNT_PER_PAGE								13
#define CONTACT_COUNT_PER_PAGE							13

#define MAX_TEXT_LEN									1024

// 线程数量
#define MAX_THREAD_COUNT								5

// 心跳间隔
#define HEART_BEAT_INTERVAL								5000

// 检查用户在线超时时间
#define CHECK_USER_TIMEOUT								10000

// 数据库连接数量
#define DB_CONN_COUNT									5

// 数据库Host
#define DB_HOST											"tcp://localhost:3306"

// 数据库名称,账户名,密码
#define DB_NAME											"demandstation"
#define DB_USER											"root"
#define DB_PASS											"123456"

#endif // MACRO_H