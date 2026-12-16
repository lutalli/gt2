# gt2

This is a personal fork of [GoatTracker 2](https://sourceforge.net/projects/goattracker2/).

Current version: `v2.77-L0.3`

**WARNING:** I just started making this. A lot of UI stuff is still broken!

## UI Design

Providing an alternative UI design is the main point of this fork. UI components are arranged in a new layout. Most importantly, it aims to support **flexible window size**. This fork allows the user to change the width and height of the emulated console, while making sure all UI components are positioned and resized properly. Here, *width* refers to the number of columns displayed, and *height* the number of rows displayed. (In the original GoatTracker, positions and sizes of UI components are mostly hard-coded.)

When the given width is small, a **compact layout** will be applied. Otherwise things wouldn't fit. When the width is large enough for things to fit, a regular layout is used. However, you can choose to always use compact layout if you want.

The relevant command line options are the following:

- `-axx`: Set console width. Needs to be at least `70`. Default value: `80`.
- `-bxx`: Set console height. Needs to be at least `35`. Default value: `50`.
- `-kxx`: Whether to force compact layout. `0` means no, `1` means yes. Default value: `0`.

These options can also be set at the bottom of the configuration file.

## Font

The original font is replaced with the **Commodore 64 font**.

## New Keybinds

- <kbd>Ctrl</kbd> is no longer equivalent to <kbd>Shift</kbd>.
- Hold <kbd>Alt</kbd> to toggle menu options at top (`PLAY`, `SAVE`, `LOAD`, etc.), instead of holding right mouse button.
- At top right, left click to switch to the next multiplier option and right click to switch to the previous one, instead of clicking at the left / right part of its label.

## Other Changes

- "Non-following playback" is no longer a concept. The pattern editor always automatically scrolls during a playback.
- Default to nearest-neighbor scaling (i.e. setting `SDL12COMPAT_SCALE_METHOD=nearest` internally).
- In the three input fields of the file selector, entry will scroll accordingly if its length exceeds the pop-up's width.
