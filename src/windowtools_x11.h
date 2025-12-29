#ifndef WINDOWTOOLS_X11_H
#define WINDOWTOOLS_X11_H

#include "windowtools.h"

#include <QString>

class WindowTools_X11 : public WindowTools {
  Q_OBJECT

public:
  WindowTools_X11();
  ~WindowTools_X11() override;

  // Looks up and remembers Thunderbird window handle. Returns true if found,
  // false if not found.
  bool lookup() override;

  // Shows/activates the window
  bool show() override;

  // Hides/closes the window (without closing the process)
  bool hide() override;

  // Whether window is hidden or not
  bool isHidden() override;

  // Closes the application via WM_CLOSE or similar
  bool closeWindow() override;

  // Return true if Thunderbird window is valid (hidden or shown)
  bool isValid() override;

private:
  // Run one of the helper scripts synchronously.
  // Returns true if the script exited normally with exit code 0.
  bool runScript(const QString &scriptName) const;

  // Resolve the full path to a script. By default uses the application
  // directory; can be overridden with $BIRDTRAY_SCRIPT_DIR.
  QString scriptPath(const QString &name) const;
};

#endif // WINDOWTOOLS_X11_H
