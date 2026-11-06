/* Shared tab appearance defaults. SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once

#include <gtk/gtk.h>

#define PTYXIS_TAB_ACTIVE_DEFAULT "rgb(246, 245, 244)"
#define PTYXIS_TAB_INACTIVE_DEFAULT "rgb(154, 153, 150)"
#define PTYXIS_TAB_TEXT_DEFAULT "rgb(0, 0, 0)"

static const char * const ptyxis_tab_appearance_keys[] = {
  "active-background", "inactive-background", "active-foreground", "inactive-foreground"
};

/* These copies belong to the tab, independently of later preference writes.
 * Legacy sessions retain the old fallback pair when no preference was saved. */
static inline void
ptyxis_tab_snapshot_colors (GObject *tab, gboolean legacy)
{
  const char *defaults[] = { legacy ? "#e8e8e8" : PTYXIS_TAB_ACTIVE_DEFAULT,
                            legacy ? "#c0bfbc" : PTYXIS_TAB_INACTIVE_DEFAULT,
                            PTYXIS_TAB_TEXT_DEFAULT, PTYXIS_TAB_TEXT_DEFAULT };
  g_autoptr(GKeyFile) config = g_key_file_new ();
  g_autofree char *path = g_build_filename (g_get_user_config_dir (), APP_ID, "tab-colors.ini", NULL);

  g_key_file_load_from_file (config, path, G_KEY_FILE_NONE, NULL);
  for (guint i = 0; i < G_N_ELEMENTS (ptyxis_tab_appearance_keys); i++)
    {
      g_autofree char *value = g_key_file_get_string (config, "Appearance", ptyxis_tab_appearance_keys[i], NULL);
      GdkRGBA rgba;
      if (!value || !gdk_rgba_parse (&rgba, value))
        gdk_rgba_parse (&rgba, defaults[i]);
      g_object_set_data_full (tab, ptyxis_tab_appearance_keys[i], gdk_rgba_to_string (&rgba), g_free);
    }
}
