#define main ptyxis_original_main
#include "main.c"
#undef main
#include "ptyxis-window.h"

static int invoke (PtyxisApplication *app, PtyxisTab *tab, const char *option,
                   const char *title, gboolean include)
{
  GVariantBuilder opts, platform;
  g_autofree char *env = g_strdup_printf ("PTYXIS_TAB_UUID=%s", tab ? ptyxis_tab_get_uuid (tab) : "missing");
  const char *environ[] = { env, NULL };
  const char *args[] = { "ptyxis-tc", NULL };
  g_variant_builder_init (&opts, G_VARIANT_TYPE_VARDICT);
  if (title != NULL)
    g_variant_builder_add (&opts, "{sv}", "title", g_variant_new_string (title));
  if (option != NULL)
    g_variant_builder_add (&opts, "{sv}", option, g_variant_new_boolean (TRUE));
  if (include)
    g_variant_builder_add (&opts, "{sv}", "include-process-title", g_variant_new_boolean (TRUE));
  g_variant_builder_init (&platform, G_VARIANT_TYPE_VARDICT);
  g_variant_builder_add (&platform, "{sv}", "environ", g_variant_new_bytestring_array (environ, -1));
  g_autoptr(GApplicationCommandLine) cmd = g_object_new (G_TYPE_APPLICATION_COMMAND_LINE,
      "arguments", g_variant_new_bytestring_array (args, -1),
      "options", g_variant_builder_end (&opts),
      "platform-data", g_variant_builder_end (&platform), NULL);
  return G_APPLICATION_GET_CLASS (app)->command_line (G_APPLICATION (app), cmd);
}

static void child_finished (GObject *object, GAsyncResult *result, gpointer data)
{
  g_assert_true (g_subprocess_wait_check_finish (G_SUBPROCESS (object), result, NULL));
  g_main_loop_quit (data);
}

static void command (PtyxisTab *tab, const char *option, const char *value)
{
  g_autoptr(GSubprocessLauncher) launcher = g_subprocess_launcher_new (G_SUBPROCESS_FLAGS_NONE);
  g_autoptr(GMainLoop) loop = g_main_loop_new (NULL, FALSE);
  g_subprocess_launcher_setenv (launcher, "PTYXIS_TAB_UUID", ptyxis_tab_get_uuid (tab), TRUE);
  g_autoptr(GSubprocess) child = g_subprocess_launcher_spawn (launcher, NULL,
      g_getenv ("TEST_BINARY"), option, value, NULL);
  g_assert_nonnull (child);
  g_subprocess_wait_check_async (child, NULL, child_finished, loop);
  g_main_loop_run (loop);
}

int main (int argc, char **argv)
{
  gtk_init ();
  g_autoptr(PtyxisApplication) app = ptyxis_application_new (APP_ID, G_APPLICATION_HANDLES_COMMAND_LINE | G_APPLICATION_SEND_ENVIRONMENT);
  g_assert_true (g_application_register (G_APPLICATION (app), NULL, NULL));
  g_autoptr(PtyxisProfile) profile = ptyxis_application_dup_default_profile (app);
  PtyxisWindow *window = ptyxis_window_new_empty ();
  PtyxisTab *target = ptyxis_tab_new (profile);
  PtyxisTab *other = ptyxis_tab_new (profile);
  ptyxis_window_append_tab (window, target);
  ptyxis_window_append_tab (window, other);
  ptyxis_window_set_active_tab (window, other);
  g_assert_false (ptyxis_tab_get_ignore_osc_title (target));
  command (target, "-T", "Short form with spaces");
  g_assert_cmpstr (ptyxis_tab_get_title_prefix (target), ==, "Short form with spaces");
  command (target, "--title=Long form with spaces", NULL);
  g_assert_cmpstr (ptyxis_tab_get_title_prefix (target), ==, "Long form with spaces");
  command (target, "--reset-title", NULL);
  g_assert_cmpint (invoke (app, target, NULL, "Power Monitor", FALSE), ==, 0);
  g_assert_cmpstr (ptyxis_tab_get_title_prefix (target), ==, "Power Monitor");
  g_assert_true (ptyxis_tab_get_ignore_osc_title (target));
  g_assert_cmpint (invoke (app, target, "include-process-title", NULL, FALSE), ==, 0);
  g_assert_false (ptyxis_tab_get_ignore_osc_title (target));
  g_assert_cmpstr (ptyxis_tab_get_title_prefix (target), ==, "Power Monitor");
  g_assert_cmpint (invoke (app, target, "no-process-title", NULL, FALSE), ==, 0);
  g_assert_true (ptyxis_tab_get_ignore_osc_title (target));
  g_assert_cmpstr (ptyxis_tab_get_title_prefix (target), ==, "Power Monitor");
  g_assert_cmpint (invoke (app, target, NULL, "Explicit inclusion", TRUE), ==, 0);
  g_assert_false (ptyxis_tab_get_ignore_osc_title (target));
  g_assert_cmpint (invoke (app, target, "reset-title", NULL, FALSE), ==, 0);
  g_assert_cmpstr (ptyxis_tab_get_title_prefix (target), ==, "");
  g_assert_false (ptyxis_tab_get_ignore_osc_title (target));
  ptyxis_tab_set_title_prefix (target, "Dialog title");
  g_assert_true (ptyxis_tab_get_ignore_osc_title (target));
  ptyxis_tab_set_ignore_osc_title (target, FALSE);
  ptyxis_tab_set_title_prefix (target, "Edited dialog title");
  g_assert_false (ptyxis_tab_get_ignore_osc_title (target));
  g_assert_cmpint (invoke (app, NULL, "reset-title", NULL, FALSE), ==, 1);
  g_assert_cmpint (invoke (app, target, "no-process-title", NULL, TRUE), ==, 1);
  g_assert_cmpstr (ptyxis_tab_get_title_prefix (other), ==, "");
  g_assert_false (ptyxis_tab_get_ignore_osc_title (other));
  g_assert_true (ptyxis_window_get_active_tab (window) == other);
  g_autoptr(GListModel) pages = ptyxis_window_list_pages (window);
  g_assert_cmpuint (g_list_model_get_n_items (pages), ==, 2);
  g_assert_cmpuint (g_list_length (gtk_application_get_windows (GTK_APPLICATION (app))), ==, 1);
  g_print ("PASS: tab title commands, reset, defaults, overrides, failure handling and tab isolation\n");
  return 0;
}
