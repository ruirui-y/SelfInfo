#ifndef ADBTOOLS_H
#define ADBTOOLS_H

#include <QObject>
#include <QProcess>
#include <QString>
#include <QStringList>
#include <QFile>
#include <QDebug>
#include <QTimer>
#include <QDateTime>
#include "singletion.h"
#include "Macro.h"

class ADBTools : public QObject, public Singleton<ADBTools>
{
    Q_OBJECT
    friend class Singleton<ADBTools>;

public:
    explicit ADBTools(QObject* parent = nullptr);
    ~ADBTools();

    QString GetDeviceID();                                                                                      // 获取设备ID
    QStringList ListDevices(int timeoutMs = ADB_BLOCK_TIME_QUERY);                                              // 枚举设备列表
    bool CheckInstallEnvironment();                                                                             // 检查安装环境
    void InstallApks(QMap<QString, QString> Apks, int timeoutMs = ADB_BLOCK_TIME_INSTALL_APK);                  // 安装多个应用程序
    bool InstallApk(const QString& apkPath);                                                                    // 安装应用程序
    bool InstallApk(const QString& apkPath, const QString& serial,
        QString* errorMsg = nullptr, int timeoutMs = ADB_BLOCK_TIME_INSTALL_APK);

    bool EnsureRemoteDir(const QString& remoteDir, const QString& serial = QString(),
        QString* errorMsg = nullptr, int timeoutMs = ADB_BLOCK_TIME_QUERY);                                     // 创建目录
    bool CreateRemoteFileInDir(const QString& remoteDir, const QString& fileName,
        const QString& serial = QString(), QString* errorMsg = nullptr, int timeoutMs = ADB_BLOCK_TIME_QUERY);  // 在某个目录下创建文件
    bool CreateRemoteFile(const QString& remoteFilePath, const QString& serial = QString(),
        QString* errorMsg = nullptr, int timeoutMs = ADB_BLOCK_TIME_QUERY);                                     // 按照完整路径创建文件，自动创建父目录
    bool PushFileTo(const QString& localFile, const QString& remoteDirOrFile,
        const QString& serial = QString(), QString* errorMsg = nullptr, int timeoutMs = 120000);                // 把本地文件推送到设备目录

    bool PushConfig(QString ConfigPath, QString remoteDir);                                                     // 推送配置文件到指定的目录

private:
    bool RunBlocking(const QStringList& args, QString& outAll, int timeoutMs, int* exitCode = nullptr) const;
    void RunAsync(const QStringList& args, int timeoutMs);
    void RunAsyncInstallAPKS(const QMap<QString, QStringList> apks, int timeoutMs);

signals:
    void StartInstall(QString APKName);                                                                         // 开始安装
    void InstallFinished(bool ok, QString APKName);                                                             // 一个apk安装完成
    void InstallFinishedForAll();                                                                               // 所有apk安装完成

private:
    QString m_adbPath;
};

#endif // ADBTOOLS_H