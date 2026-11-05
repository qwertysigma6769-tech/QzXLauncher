#include "EnsureAuthlibInjector.h"

#include <QDir>
#include <QFileInfo>
#include <QUrl>

#include "Application.h"
#include "FileSystem.h"
#include "net/Download.h"

namespace {
constexpr const char* AUTHLIB_INJECTOR_URL =
    "https://github.com/yushijinhun/authlib-injector/releases/download/v1.2.5/authlib-injector-1.2.5.jar";
constexpr qint64 MIN_VALID_SIZE = 10 * 1024;
}  // namespace

EnsureAuthlibInjector::EnsureAuthlibInjector(LaunchTask* parent) : LaunchStep(parent) {}

QString EnsureAuthlibInjector::jarPath()
{
    return FS::PathCombine(APPLICATION->dataRoot(), "authlib-injector.jar");
}

void EnsureAuthlibInjector::executeTask()
{
    const QString path = jarPath();
    if (QFileInfo(path).size() >= MIN_VALID_SIZE) {
        emitSucceeded();
        return;
    }

    emit logLine(tr("Downloading authlib-injector (required for Ely.by accounts)..."), MessageLevel::Launcher);
    QDir().mkpath(QFileInfo(path).absolutePath());

    m_task.reset(new NetJob("authlib-injector", APPLICATION->network()));
    m_task->setAskRetry(false);
    m_task->addNetAction(Net::Download::makeFile(QUrl(AUTHLIB_INJECTOR_URL), path));

    connect(m_task.get(), &Task::succeeded, this, [this] { emitSucceeded(); });
    connect(m_task.get(), &Task::failed, this, [this](QString reason) {
        emit logLine(tr("Could not download authlib-injector: %1\n"
                        "Download authlib-injector.jar manually and put it into: %2")
                         .arg(reason, jarPath()),
                     MessageLevel::Fatal);
        emitFailed(reason);
    });
    m_task->start();
}

bool EnsureAuthlibInjector::abort()
{
    if (m_task) {
        m_task->abort();
    }
    emitAborted();
    return true;
}
