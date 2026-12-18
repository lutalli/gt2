# gt2

<p align="center"><img width="1280" height="900" alt="gt2" src="https://github.com/user-attachments/assets/5497db1c-c90e-49d8-95dd-6cb0ade6a670" /></p>

This is a personal fork of [GoatTracker 2](https://sourceforge.net/projects/goattracker2/).

Current version: `v2.77-L1.1`

## UI Design

Providing an alternative UI design is the main point of this fork. A new font is used (see below for details), and UI components are arranged in a new layout. Most importantly, it aims to support **flexible window size**. This fork allows the user to change the width and height of the emulated console, while making sure all UI components are positioned and resized properly. Here, *width* refers to the number of columns displayed, and *height* the number of rows displayed. (In the original GoatTracker, positions and sizes of UI components are mostly hard-coded.)

When the given width is small, a **compact layout** will be applied. Otherwise things wouldn't fit. When the width is large enough for things to fit, a regular layout is used. However, you can choose to always use compact layout if you want.

The relevant command line options are the following:

- `-axx`: Set console width. Needs to be at least `70`. Default value: `80`.
- `-bxx`: Set console height. Needs to be at least `35`. Default value: `50`.
- `-kxx`: Whether to force compact layout. `0` means no, `1` means yes. Default value: `0`.

These options can also be set at the bottom of the configuration file.

## New Keybinds

To make it brief, the original keybinds that have been replaced are not mentioned here.

- Press (<kbd>Shift</kbd>+)<kbd>\`</kbd> to change editing mode, unless we are editing song info or instrument names. The song name editor is skipped.
- Press (<kbd>Shift</kbd>+)<kbd>Tab</kbd> to switch channel in the pattern editor.
- Hold <kbd>Alt</kbd> to toggle menu options at top (`PLAY`, `SAVE`, `LOAD`, etc.).
- Press <kbd>Shift</kbd>+<kbd>D</kbd> to clear all selection on the screen.
- In online help, press <kbd>Tab</kbd> to toggle context, and <kbd>F12</kbd> or <kbd>Esc</kbd> to exit help.
- At top right, left click to switch to the next multiplier option and right click to switch to the previous one.

## Other Changes

- Cursor is set to hidden after any key stroke (except <kbd>Alt</kbd>) and re-appears as soon as you move the mouse again.
- The pattern editor always automatically scrolls during a playback.
- Default to nearest-neighbor scaling (i.e. setting `SDL12COMPAT_SCALE_METHOD=nearest` internally).
- In the three input fields of the file selector, entry will scroll accordingly if its length exceeds the boundary.
- In all other occasions, long file/folder names are truncated with an ellipsis in the middle.

## Font

The original font used by GoatTracker 2, [IBM VGA 8x16](https://int10h.org/oldschool-pc-fonts/fontlist/font?ibm_vga_8x16), is replaced with a custom variation of **Commodore 64 font**. About the first half of this font is cloned from the original C64 font, the rest are designed by me (most of which are international letters):

<p align="center"><img width="512" height="576" alt="font_c64" src="https://github.com/user-attachments/assets/7db11fdd-1bea-4e3d-b6c9-2607195b0bbd" /></p>

The following is the original font:

<p align="center"><img width="512" height="1024" alt="font_gt" src="https://github.com/user-attachments/assets/1c969495-511c-4ffc-bb43-8fa010e29a20" /></p>

Notice that the new font uses a different character encoding than the original. The new encoding is primarily [Latin-1](https://en.wikipedia.org/wiki/ISO/IEC_8859-1), with some extra characters (e.g. box drawing characters that I utilize to create a nice border for the file selector pop-up), while the original encoding is something similar to [CP437](https://en.wikipedia.org/wiki/Code_page_437). I did this instead of sticking to the original encoding because I find it cleaner this way.

Theoretically, this could potentially lead to inconsistency: If someone working on a song with the original GoatTracker 2 typed some unusual characters in the song information, these characters will look different on this fork. However, I don't see why any user would consciously do this. Even if such cases exist, I don't consider them as a problem. International letters are perfectly fine, because the international letters in the original encoding are exactly where there are in Latin-1.

In the `src/` folder, the original font can be found as `chargen_original.bin` and the new one as `chargen.bin`.
