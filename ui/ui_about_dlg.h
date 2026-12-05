#ifndef BATTSCOPE_UI_ABOUT_DLG_H
#define BATTSCOPE_UI_ABOUT_DLG_H

#include "ui_internal.h"

namespace battscope_ui {

struct UpdateInfo;

/* Show Apple-style "关于 BattScope" modal sheet with version, author, and in-app SHA256 auto-updater.
 * If prefetched_update has an available newer version, opens directly on the update-ready view.
 * Returns true if the silent installer was launched and BattScope should quit immediately to upgrade. */
bool ShowAboutDialog(HWND owner, bool is_dark, const UpdateInfo *prefetched_update = nullptr);

} /* namespace battscope_ui */

#endif /* BATTSCOPE_UI_ABOUT_DLG_H */
