#ifndef LAUNCHERPATHS_H
#define LAUNCHERPATHS_H

#include <QString>

namespace LauncherPaths {
QString appDir();
QString home();
QString dataRoot();
void setupConfig();
QString gameLauncher(const QString& name);
}

#endif
