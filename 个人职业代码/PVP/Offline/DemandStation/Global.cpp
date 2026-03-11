#include "Global.h"
#include <QDir>
#include <QCoreApplication>
#include "Macro.h"
#include <QDebug>
#include <QProcess>


// 初始化声明的全局变量
function<void(QWidget*)> repolish = [](QWidget* Widget)
{
	Widget->style()->unpolish(Widget);
	Widget->style()->polish(Widget);
};

/* 密码加密 */
function<QString(QString)> xorString = [](QString input)
	{
		QString result = input;
		int length = input.length();
		length %= 255;
		for (int i = 0; i < length; ++i)
		{
			result[i] = QChar(static_cast<ushort>(input[i].unicode() ^ static_cast<ushort>(length)));
		}
		return result;
	};

// 配置文件路径
QString ConfigPath = QDir::currentPath() + "/Config/Config.ini";

// 管理配置文件对象
QSettings* ConfigSettings = new QSettings(ConfigPath, QSettings::IniFormat);

// 迷你世界游戏APK路径
QString MiNiWorldApkPath = QDir(QCoreApplication::applicationDirPath()).filePath("ClientInstall/APKS/MiNiWorld.apk");

// PVP游戏APK路径
QString PvPApkPath = QDir(QCoreApplication::applicationDirPath()).filePath("ClientInstall/APKS/PvP_VR.apk");

// 客户端APK路径
QString ClientApkPath = QDir(QCoreApplication::applicationDirPath()).filePath("ClientInstall/APKS/DemandClinet.apk");

// 客户端配置文件路径
QString ClientConfigPath = QDir(QCoreApplication::applicationDirPath()).filePath("ClientInstall/Configs/config.json");

// 登录配置文件路径
QString LoginConfigPath = QDir(QCoreApplication::applicationDirPath()).filePath("ClientInstall/Configs/login.json");

// 客户端设备路径
QString DevicesConfigPath = QDir(QCoreApplication::applicationDirPath()).filePath("ClientInstall/Configs/devices.json");

// 迷你世界配置文件路径
QString MiNiWorldConfigPath = QDir(QCoreApplication::applicationDirPath()).filePath("Pack/MiNiWorld/Windows/MiNiWorld/Configs/config.json");

// 迷你世界Bat脚本路径
QString MiNiWorldBatPath = QDir::currentPath() + "/Pack/MiNiWorld/Windows/Start.bat";

// pvp配置文件路径
QString PvPConfigPath = QDir(QCoreApplication::applicationDirPath()).filePath("Pack/PvP/Windows/PvP_VR/Configs/config.json");

// pvpBat脚本路径
QString PvPBatPath = QDir::currentPath() + "/Pack/PvP/Windows/Start.bat";

// 安卓配置文件路径
QString AndroidConfigPath = "/sdcard/Documents/config/";

const int tipOffset = 5;