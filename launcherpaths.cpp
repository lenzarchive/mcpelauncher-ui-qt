#include "launcherpaths.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSettings>
#include <QStandardPaths>
#ifdef _WIN32
#include <windows.h>
#endif

QString LauncherPaths::appDir() {
#ifdef _WIN32
    wchar_t buffer[MAX_PATH];
    DWORD length = GetModuleFileNameW(nullptr, buffer, MAX_PATH);
    if (length > 0 && length < MAX_PATH)
        return QFileInfo(QString::fromWCharArray(buffer, static_cast<int>(length))).absolutePath();
#endif
    return QDir::currentPath();
}

static QString defaultDataRoot() {
    return QDir(QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation)).filePath("mcpelauncher");
}

QString LauncherPaths::home() {
    static const QString value = []() -> QString {
        auto path = qEnvironmentVariable("MCPELAUNCHER_HOME").trimmed();
        if (path.isEmpty()) {
            QFile file(QDir(appDir()).filePath("home.txt"));
            if (file.open(QIODevice::ReadOnly | QIODevice::Text))
                path = QString::fromUtf8(file.readLine()).remove(QChar(0xFEFF)).trimmed();
        }
        if (path.isEmpty()) {
            auto portable = QDir(appDir()).filePath("data");
            if (QFileInfo(portable).isDir())
                path = portable;
        }
        if (path.isEmpty())
            return QString();
        if (QDir::isRelativePath(path))
            path = QDir(appDir()).filePath(path);
        return QDir::cleanPath(path);
    }();
    return value;
}

QString LauncherPaths::dataRoot() {
    auto custom = home();
    return custom.isEmpty() ? defaultDataRoot() : custom;
}

static void migrateData(const QString& target) {
    auto legacy = QDir::cleanPath(defaultDataRoot());
    if (legacy == target || !QFileInfo(legacy).isDir() || !QDir(target).isEmpty(QDir::AllEntries | QDir::NoDotAndDotDot))
        return;
    if (QDir().rmdir(target) && QDir().rename(legacy, target))
        return;
    QDir().mkpath(target);
    for (const auto& info : QDir(legacy).entryInfoList(QDir::Files))
        QFile::copy(info.absoluteFilePath(), QDir(target).filePath(info.fileName()));
}

static void migrateSettings() {
    QSettings target;
    if (!target.allKeys().isEmpty())
        return;
    QSettings legacy(QSettings::NativeFormat, QSettings::UserScope, QCoreApplication::organizationName(), QCoreApplication::applicationName());
    for (const auto& key : legacy.allKeys())
        target.setValue(key, legacy.value(key));
    target.sync();
}

void LauncherPaths::setupConfig() {
    auto custom = home();
    if (custom.isEmpty())
        return;
    QDir().mkpath(custom);
    migrateData(custom);
    auto config = QDir(custom).filePath("config");
    QDir().mkpath(config);
    QSettings::setDefaultFormat(QSettings::IniFormat);
    QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, config);
    migrateSettings();
}

QString LauncherPaths::gameLauncher(const QString& name) {
#ifdef _WIN32
    const QString file = name + ".exe";
#else
    const QString file = name;
#endif
    auto custom = qEnvironmentVariable("MCPELAUNCHER_CLIENT_PATH").trimmed();
    if (custom.isEmpty())
        custom = QSettings().value("gameLauncherPath").toString().trimmed();
    if (!custom.isEmpty()) {
        QFileInfo info(custom);
        if (info.isFile() && info.completeBaseName() == name)
            return info.absoluteFilePath();
        auto directory = info.isFile() ? info.absolutePath() : custom;
        if (QFileInfo(QDir(directory).filePath(file)).isFile())
            return QDir(directory).filePath(file);
    }
    auto base = appDir();
    for (const auto& candidate : {QDir(base).filePath(file), QDir(base).filePath("client/" + file)}) {
        if (QFileInfo(candidate).isFile())
            return candidate;
    }
    return QString();
}
