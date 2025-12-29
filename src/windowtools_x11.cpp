#include "windowtools_x11.h"

#include <QCoreApplication>
#include <QDir>
#include <QProcess>

#include "log.h"

WindowTools_X11::WindowTools_X11() : WindowTools() {}

WindowTools_X11::~WindowTools_X11() {}

QString WindowTools_X11::scriptPath(const QString &name) const {
  QString baseDir;

  const QByteArray envDir = qgetenv("BIRDTRAY_SCRIPT_DIR");
  if (!envDir.isEmpty()) {
    baseDir = QString::fromLocal8Bit(envDir);
  } else {
    baseDir = QCoreApplication::applicationDirPath();
  }

  return QDir(baseDir).filePath(name);
}

bool WindowTools_X11::runScript(const QString &scriptName) const {
  const QString program = scriptPath(scriptName);

  Log::debug("Running script: %s", qPrintable(program));

  QProcess process;
  process.start(program);

  if (!process.waitForFinished(5000)) {
    Log::debug("Script '%s' timed out", qPrintable(program));
    process.kill();
    process.waitForFinished();
    return false;
  }

  const QByteArray stderrData = process.readAllStandardError();
  if (!stderrData.isEmpty()) {
    Log::debug("Script '%s' stderr: %s", qPrintable(program),
               stderrData.constData());
  }

  Log::debug("Script '%s' finished with code %d", qPrintable(program),
             process.exitCode());

  if (process.exitStatus() != QProcess::NormalExit)
    return false;

  return process.exitCode() == 0;
}

bool WindowTools_X11::lookup() {
  return runScript(QStringLiteral("lookup.sh"));
}

bool WindowTools_X11::show() {
  if (!runScript(QStringLiteral("show.sh")))
    return false;

  emit onWindowShown();
  return true;
}

bool WindowTools_X11::hide() {
  if (!runScript(QStringLiteral("hide.sh")))
    return false;

  emit onWindowHidden();
  return true;
}

bool WindowTools_X11::isHidden() {
  return runScript(QStringLiteral("is_hidden.sh"));
}

bool WindowTools_X11::closeWindow() {
  return runScript(QStringLiteral("close_window.sh"));
}

bool WindowTools_X11::isValid() {
  return runScript(QStringLiteral("is_valid.sh"));
}
