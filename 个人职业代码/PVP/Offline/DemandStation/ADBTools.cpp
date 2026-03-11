#include "ADBTools.h"
#include <QCoreApplication>
#include <QDir>
#include <QThread>
#include <QRegularExpression>
#include "SignalSend.h"


ADBTools::ADBTools(QObject* parent)
{
	m_adbPath = QDir(QCoreApplication::applicationDirPath()).filePath("Tools/adb.exe");
}

ADBTools::~ADBTools()
{

}

QString ADBTools::GetDeviceID()
{
    QStringList devices = ListDevices();
    if (!devices.isEmpty())
    {
        return devices.first();
    }
    return QString();
}

QStringList ADBTools::ListDevices(int timeoutMs)
{
    QString out;
    int code = 0;
    if (!RunBlocking({ "devices" }, out, timeoutMs, &code)) 
    {
        // 失败就返回空列表
        return {};
    }

    // 解析
    QStringList serials;
    const auto lines = out.split('\n', Qt::SkipEmptyParts);
    for (const QString& raw : lines) {
        const QString line = raw.trimmed();
        if (line.startsWith("List of devices")) continue;
        const QStringList parts = line.split(QRegExp("\\s+"), Qt::SkipEmptyParts);
        if (parts.size() >= 2 && parts[1] == "device")
            serials << parts[0];
    }
    return serials;
}

bool ADBTools::CheckInstallEnvironment()
{
    QStringList devices = ListDevices();
    if (devices.isEmpty())
    {
        qWarning() << "No device found";
        return false;
    }
    return true;
}

void ADBTools::InstallApks(QMap<QString, QString> Apks, int timeoutMs)
{
    QMap<QString, QStringList> args;
    QString serial = GetDeviceID();
    for (auto it = Apks.begin(); it != Apks.end(); ++it)
    {
        QString apkPath = it.value();
        if (!QFileInfo::exists(apkPath))
        {
            qDebug() << "APK not found: " << apkPath;
        }
        else
        {
            QStringList arg;
            if (!serial.isEmpty())
                arg << "-s" << serial;
            arg << "install" << "-r" << "-g" << apkPath;
            args.insert(it.key(), arg);
        }
    }

    RunAsyncInstallAPKS(args, timeoutMs);
}

bool ADBTools::InstallApk(const QString& apkPath, const QString& serial, QString* errorMsg, int timeoutMs)
{
    if (!QFileInfo::exists(apkPath)) 
    {
        if (errorMsg) 
            *errorMsg = QStringLiteral("APK not found: %1").arg(apkPath);
        return false;
    }

    // adb [-s serial] install -r -g <apk>
    QStringList args;
    if (!serial.isEmpty()) args << "-s" << serial;
    args << "install" << "-r" << "-g" << apkPath;                                                                                  // 覆盖安装，最常用

    QString out;
    int code = 0;

    RunAsync(args, timeoutMs);

    return true;
}

bool ADBTools::InstallApk(const QString& apkPath)
{
    QStringList devices = ListDevices();

    QString err;

    bool ok = InstallApk(apkPath,
        devices.isEmpty() ? QString() : devices.first(),
        &err);

    return ok;
}

// 创建目录
bool ADBTools::EnsureRemoteDir(const QString& remoteDir, const QString& serial, QString* errorMsg, int timeoutMs)
{
    if (remoteDir.trimmed().isEmpty()) 
    {
        if (errorMsg) 
            *errorMsg = "remoteDir is empty";
        return false;
    }
    
    QStringList args;
    if (!serial.isEmpty()) args << "-s" << serial;
    args << "shell" << "mkdir" << "-p" << remoteDir;

    QString out; int code = 0;
    const bool ok = RunBlocking(args, out, timeoutMs, &code);
    if (!ok) 
    { 
        if (errorMsg) 
            *errorMsg = out.trimmed(); 
    }
    return ok;
}

// 在某个目录下创建文件
bool ADBTools::CreateRemoteFileInDir(const QString& remoteDir, const QString& fileName, const QString& serial, QString* errorMsg, int timeoutMs)
{
    if (fileName.trimmed().isEmpty()) 
    {
        if (errorMsg) 
            *errorMsg = "fileName is empty";
        return false;
    }

    const QString path = QDir(remoteDir).filePath(fileName);
    return CreateRemoteFile(path, serial, errorMsg, timeoutMs);
}

// 按照完整路径创建文件，自动创建父目录
bool ADBTools::CreateRemoteFile(const QString& remoteFilePath, const QString& serial, QString* errorMsg, int timeoutMs)
{
    if (remoteFilePath.trimmed().isEmpty()) 
    {
        if (errorMsg) 
            *errorMsg = "remoteFilePath is empty";
        return false;
    }

    // 先确保父目录存在
    const QString parent = QFileInfo(remoteFilePath).dir().absolutePath();
    if (!EnsureRemoteDir(parent, serial, errorMsg, timeoutMs))
        return false;

    // 大多数 Android 带 toybox 的 touch；如需更保险可改成 sh -c ': > file'
    QStringList args;
    if (!serial.isEmpty()) args << "-s" << serial;
    args << "shell" << "touch" << remoteFilePath;

    QString out; int code = 0;
    const bool ok = RunBlocking(args, out, timeoutMs, &code);
    if (!ok && errorMsg) 
        *errorMsg = out.trimmed();
    return ok;
}

// 把本地文件推送到设备目录
bool ADBTools::PushFileTo(const QString& localFile, const QString& remoteDirOrFile, const QString& serial, QString* errorMsg, int timeoutMs)
{
    if (!QFileInfo::exists(localFile)) 
    {
        if (errorMsg) 
            *errorMsg = QStringLiteral("Local file not found: %1").arg(localFile);
        return false;
    }

    if (remoteDirOrFile.trimmed().isEmpty()) 
    {
        if (errorMsg) 
            *errorMsg = "remoteDirOrFile is empty";
        return false;
    }

    // 若目标是目录，拼上文件名（以 '/' 结尾或看起来像目录）
    QString remoteDest = remoteDirOrFile;
    const bool treatAsDir = remoteDirOrFile.endsWith("/") || remoteDirOrFile.endsWith("\\");
    if (treatAsDir) 
    {
        remoteDest = QDir(remoteDirOrFile).filePath(QFileInfo(localFile).fileName());
    }
    else 
    {
        // 也可确保父目录存在
        EnsureRemoteDir(QFileInfo(remoteDirOrFile).dir().absolutePath(), serial, nullptr, 8000);
    }

    QStringList args;
    if (!serial.isEmpty()) args << "-s" << serial;
    args << "push" << localFile << remoteDest;

    QString out; int code = 0;
    const bool ok = RunBlocking(args, out, timeoutMs, &code);
    if (!ok && errorMsg) *errorMsg = out.trimmed();
    return ok;
}

bool ADBTools::PushConfig(QString ConfigPath, QString remoteDir)
{
    // 创建设备目录
    QString err;
    if (!EnsureRemoteDir(remoteDir, QString(), &err))
    {
        qWarning() << "mkdir failed:" << err;
        return false;
    }
        
    // 把本地文件推到该目录
    bool PushResult = ADBTools::Instance()->PushFileTo(ConfigPath, remoteDir);
    return PushResult;
}

bool ADBTools::RunBlocking(const QStringList& args, QString& outAll, int timeoutMs, int* exitCode) const
{
    QProcess p;
    p.setProgram(m_adbPath);                                                        // adb路径
    p.setArguments(args);                                                           // 设置名两行
    // 合并 stdout/stderr，阅读更简单
    p.setProcessChannelMode(QProcess::MergedChannels);                              // 把错误合并到标准输出中

    p.start();                                                                      // 启动进程
    if (!p.waitForStarted(qMax(3000, timeoutMs / 10)))                              // 等待进程启动
    {
        outAll = QStringLiteral("Failed to start: %1").arg(p.errorString());
        if (exitCode) *exitCode = -1;
        return false;
    }

    if (!p.waitForFinished(timeoutMs))                                              // 阻塞等待进程结束,但只会阻塞12s
    {
        p.kill();
        p.waitForFinished(2000);
        outAll = QStringLiteral("Timed out (%1 ms)").arg(timeoutMs);
        if (exitCode) *exitCode = -1;
        return false;
    }

    if (exitCode) *exitCode = p.exitCode();
    outAll = QString::fromLocal8Bit(p.readAll());
    return (p.exitStatus() == QProcess::NormalExit && p.exitCode() == 0);
}

void ADBTools::RunAsync(const QStringList& args, int timeoutMs)
{
    QThread* thread = QThread::create([=]()
        {
            QProcess p;
            p.setProgram(m_adbPath);                                                        // adb路径
            p.setArguments(args);                                                           // 设置名两行
            // 合并 stdout/stderr，阅读更简单
            p.setProcessChannelMode(QProcess::MergedChannels);                              // 把错误合并到标准输出中

            p.start();                                                                      // 启动进程
            if (!p.waitForStarted(qMax(3000, timeoutMs / 10)))                              // 等待进程启动
            {
                qDebug() << "Failed to start: " << p.errorString();
            }

            if (!p.waitForFinished(timeoutMs))                                              // 阻塞等待进程结束,但只会阻塞12s
            {
                p.kill();
                p.waitForFinished(2000);
                emit InstallFinished(false, QString());
                qDebug() << QString::fromLocal8Bit("进程执行任务超时");
            }

            emit InstallFinished(true, QString());
        });
    connect(thread, &QThread::finished, thread, &QObject::deleteLater);
    thread->start();
}

void ADBTools::RunAsyncInstallAPKS(const QMap<QString, QStringList> apks, int timeoutMs)
{
    QThread* thread = QThread::create([=]()
        {
            QString apkName;
            for (auto it = apks.begin(); it != apks.end(); ++it)
            {
                
                apkName = it.key();
                QStringList apkArg = it.value();

                qDebug() << u8"开始安装" << apkName;

                emit StartInstall(apkName);                                                     // 通知安装开始

                QProcess p;
                p.setProgram(m_adbPath);                                                        // adb路径
                p.setArguments(apkArg);                                                         // 设置命令行
                // 合并 stdout/stderr，阅读更简单
                p.setProcessChannelMode(QProcess::MergedChannels);                              // 把错误合并到标准输出中

                p.start();                                                                      // 启动进程
                if (!p.waitForStarted(qMax(3000, timeoutMs / 10)))                              // 等待进程启动
                {
                    qDebug() << "Failed to start: " << p.errorString();
                }

                if (!p.waitForFinished(timeoutMs))                                              // 阻塞等待进程结束,但只会阻塞12s
                {
                    p.kill();
                    p.waitForFinished(2000);
                    emit InstallFinished(false, apkName);
                    qDebug() << QString::fromLocal8Bit("进程执行任务超时");
                }
                emit InstallFinished(true, apkName);                                            // 通知安装完成
            }

            emit InstallFinishedForAll();                                                       // 通知所有安装完成
        });

    
    connect(thread, &QThread::finished, thread, &QObject::deleteLater);
    thread->start();
}