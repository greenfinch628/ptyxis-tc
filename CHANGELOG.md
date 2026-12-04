# ptyxis-tc - 50.2-12

- 2026-12-04T01:44:12Z — Changed: Prepare release 50.2-12 with matching application and RPM/DEB version metadata.

- 2026-12-04T01:40:22Z — Added: README instructions and examples for custom tab titles, process-title switches and title reset.

- 2026-12-04T01:28:17Z — Added: Per-tab command-line title assignment, process-title toggles and reset without creating tabs or changing focus; custom titles default to hiding the process title.

# ptyxis-tc - 50.2-11

- 2026-11-06T14:59:09Z — Changed: Finalize the manually approved tab-color implementation as version 50.2-11 for compatibility with the local packaging script.

- 2026-11-06T14:55:15Z — Changed: Rename the tab-color save button and matching instructions to “Save as Default”.

- 2026-11-06T14:53:24Z — Changed: Clarify the tab-color instructions, justify the paragraph, and add character-sized spacing beside and above the buttons.

- 2026-11-06T14:27:48Z — Changed: Center the tab-color buttons beside the descriptive text and separate them by half a button height.

- 2026-11-06T14:15:25Z — Changed: Stage global tab color defaults until explicitly saved; add factory restoration and independent undo with RGB labels, and persist separate default color copies for each tab.

# ptyxis-tc - 50.2-10

- 2026-10-31T22:52:40Z — Fixed: Show the full Ptyxis-TC version 50.2-10 in About and diagnostic information.

- 2026-10-31T21:39:12Z — Changed: Built and installed the Ptyxis-tc About identity and Upstream heading update locally in /opt/ptyxis-tab-colors-50.1 and updated the local source checkout.
- 2026-10-31T21:34:35Z — Changed: Identify About as Ptyxis-tc with its application version, remove the developer subtitle, and label the upstream links, credits, and legal section.
- 2026-10-30T00:51:33Z — Changed: Designate GitHub main as authoritative and Gitea as its backup mirror; clarify installation source and merged-branch cleanup.

- 2026-10-29T14:06:19Z — Fixed: Open dragged tabs in a new window when another app rejects them on Wayland; the indistinguishable compositor cancellation also detaches, while explicit user cancellation still restores the tab.

# ptyxis-tc - 50.2-9

- 2026-10-29T00:25:10Z — Fixed: Allow native dragging of a detached window’s only tab using an app-private libadwaita 1.9.4 patch; defer empty-window destruction until transfer notification completes.

# ptyxis-tc - 50.2-8

- 2026-10-29T00:06:44Z — Fixed: Keep normal single-tab window tab bars available for native cross-window dragging and close empty windows when a drag finishes; preserve sessions, profiles and colors.

# ptyxis-tc - 50.2-7

- 2026-10-16T21:02:13Z — Changed: Package the tested tab-color and master-reset updates for Fedora 44 deployment to Scopuli, Rocinante, Karakum, and Narlikar, preserving existing per-user settings.

# ptyxis-tc - 50.2

- 2026-10-16T19:01:28Z — Added: Confirmed Reset All Settings action in Appearance, with a backup of preferences/profiles/shortcuts and saved tab-color/session files; restore initial defaults without closing running terminals.
- 2026-10-16T18:54:52Z — Added: Default button for active #e8e8e8 and inactive #c0bfbc backgrounds; use the same pair for first startup and new tabs without manual or hostname overrides, with matching Preferences reset swatches.
- 2026-10-16T18:05:16Z — Changed: Default active and inactive tab text to black regardless of background; show the black default in Preferences and update text swatches on reset while retaining saved custom colors.
- 2026-10-16T18:01:50Z — Changed: Reversed automatic tab text colors for visual evaluation: white on light backgrounds and dark text on dark backgrounds; explicit text overrides and the white active underline remain unchanged.
- 2026-10-16T17:57:24Z — Fixed: Preserve the white active-tab underline independently of automatic or configured text colors, including orange tabs.
- 2026-10-16T17:51:32Z — Fixed: Keep Preferences tab color chooser dialogs alive for their buttons, preventing crashes when opening a chooser around a reset.
- 2026-10-16T16:01:16Z — Added: Independent active/inactive tab background and text defaults in Preferences, separate manual and hostname inactive backgrounds, and persistence for manual color pairs; retained automatic SSH colors and immediate selection styling.
- 2026-10-15T22:26:23Z — Changed: Clarified as-is availability, absence of technical support, and discretionary consideration of bug reports and enhancements without implementation commitments.
