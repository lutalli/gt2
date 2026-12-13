# gt2

This is a personal fork of [GoatTracker 2](https://sourceforge.net/projects/goattracker2/).

Current version: `v2.77-L0`

**WARNING:** I just started making this. A lot of UI stuff is still broken!

## UI Design

The main point of this fork is to provide an alternative UI design. The program now uses **Commodore 64 font**, and UI components are arranged in a different way.

Most importantly, it aims to support **flexible window size**. In the original GoatTracker, positions and sizes of UI components are hardcoded. This fork allows UI components to be resized properly according to given width and height of the emulated console. Here, *width* is the total number of columns displayed, and *height* is the total number of rows displayed.

When the width is small, a **compact layout** will be used where the four tables will get folded into a 2x2 grid and the labels for the instrument parameters will get shortened. Otherwise things won't fit. When the width is large enough so things do fit, a regular layout is used. However, you can choose to always use compact layout regardless.

The relevant command line options are the following:

- `-axx`: Set console width. Needs to be at least `70`. Default value: `70`.
- `-bxx`: Set console height. Needs to be at least `24`. Default value: `50`.
- `-kxx`: Whether to force compact layout. `0` means no, `1` means yes. Default value: `0`.

These options can also be set at the bottom of the configuration file.

## New Keybinds

- <kbd>Ctrl</kbd> is no longer equivalent to <kbd>Shift</kbd>.
- Hold <kbd>Alt</kbd> to toggle menu options at top (`PLAY`, `SAVE`, `LOAD`, etc.), instead of holding right mouse button.
- At top right, left click to switch to the next multiplier option and right click to switch to the previous one, instead of clicking at the left / right part of its label.

## Other Changes

- "Non-following playback" is no longer a concept. The pattern editor always automatically scrolls during a playback (no matter of what type).
- Default to nearest-neighbor scaling (i.e. setting `SDL12COMPAT_SCALE_METHOD=nearest` internally).
