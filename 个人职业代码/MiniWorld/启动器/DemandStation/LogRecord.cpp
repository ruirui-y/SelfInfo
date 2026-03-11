#include "LogRecord.h"
#include <QTime>
#include <QFileInfo>
#include <QMutex>
#include <QDir>


// 头文件或顶层
static QFile* s_file = nullptr;
static QMutex   s_mutex;
static thread_local bool s_reentry = false;

LogRecord::LogRecord(QObject *parent)
	: QObject(parent)
{

}

LogRecord::~LogRecord()
{}

void LogRecord::InitLog(const QString& path)
{
    if (!s_file) {
        s_file = new QFile(path);
        // 确保目录存在
        QDir().mkpath(QFileInfo(*s_file).absolutePath());
        s_file->open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text);
    }
    qInstallMessageHandler(&LogRecord::customMessageHandler);
}

void LogRecord::ShutdownLog()
{
    qInstallMessageHandler(nullptr);                                            // 先卸载 handler，避免析构期间再写
    if (s_file) { s_file->flush(); s_file->close(); /*delete s_file;*/ }
}

void LogRecord::customMessageHandler(QtMsgType type,
    const QMessageLogContext& ctxt,
    const QString& msg)
{
    // 防递归
    if (s_reentry) return;
    s_reentry = true;

    // s_file 可能尚未初始化或已关闭
    if (!s_file) { s_reentry = false; return; }
    if (!s_file->isOpen()) {
        s_reentry = false; return;
    }

    // 过滤空白
    QString t = msg; t.remove('"'); t = t.trimmed();
    if (t.isEmpty()) { s_reentry = false; return; }

    // 并发互斥
    QMutexLocker locker(&s_mutex);

    // Silence qWarning spam due to bug in QTextBrowser (trying to open a file for base64 images)
    if (QString::fromUtf8(ctxt.function) == QString("virtual bool QFSFileEngine::open(QIODevice::OpenMode)")
        && msg == QString("QFSFileEngine::open: No file name specified")) {
        return;
    }
    if (msg.startsWith("Unable to find any suggestion for")) {
        // Prevent sonnet's complaints from leaking user chat messages to logs
        return;
    }

    if (msg == QString("attempted to send message with network family 10 (probably IPv6) on IPv4 socket")) {
        // non-stop c-toxcore spam for IPv4 users: https://github.com/TokTok/c-toxcore/issues/1432
        return;
    }

    QRegExp snoreFilter{ QStringLiteral("Snore::Notification.*was already closed") };
    if (type == QtWarningMsg
        && msg.contains(snoreFilter))
    {
        // snorenotify logs this when we call requestCloseNotification correctly. The behaviour still works, so we'll
        // just mask the warning for now. The issue has been reported upstream:
        // https://github.com/qTox/qTox/pull/6073#pullrequestreview-420748519
        return;
    }

    // 获取文件名
    QString fullPath = QString::fromUtf8(ctxt.file);
    QFileInfo fileInfo(fullPath);
    QString fileName = fileInfo.fileName();

    // Time should be in UTC to save user privacy on log sharing
    QTime time = QDateTime::currentDateTime().toUTC().time();
    QString LogMsg =
        QString("[%1 UTC] %2:%3 : ").arg(time.toString("HH:mm:ss.zzz")).arg(fileName).arg(ctxt.line);
    switch (type) {
    case QtDebugMsg:
        LogMsg += "Debug";
        break;
    case QtInfoMsg:
        LogMsg += "Info";
        break;
    case QtWarningMsg:
        LogMsg += "Warning";
        break;
    case QtCriticalMsg:
        LogMsg += "Critical";
        break;
    case QtFatalMsg:
        LogMsg += "Fatal";
        break;
    default:
        break;
    }

    LogMsg += ": " + msg + "\n";
    QByteArray LogMsgBytes = LogMsg.toUtf8();

    if (s_file->isOpen())
    {
        QTextStream stream(s_file);
        stream << LogMsg;
        s_file->flush();
    }

    s_reentry = false;

    if (type == QtFatalMsg) {
        // Fatal 后按 Qt 约定中止
        abort();
    }
}

void LogRecord::startRecord(QString fileName)
{
    InitLog(fileName);
}