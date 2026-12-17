# gt2

This is a personal fork of [GoatTracker 2](https://sourceforge.net/projects/goattracker2/).

Current version: `v2.77-L0.4`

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

The original font used by GoatTracker 2, [IBM VGA 8x16](https://int10h.org/oldschool-pc-fonts/fontlist/font?ibm_vga_8x16), is replaced with a custom variation of **Commodore 64 font**. About the first half of this font is cloned from the original C64 font, and the rest are designed by me (most of which are international letters).

Notice that the new font uses a different character encoding than the original. The new encoding is primarily [Latin-1](https://en.wikipedia.org/wiki/ISO/IEC_8859-1), with some extra characters (e.g. box drawing characters that I utilize to create a nice border for the file selector pop-up). I did this instead of sticking to the original encoding because I find it cleaner this way.

Theoretically, this could potentially lead to inconsistency: If someone working on a song with the original GoatTracker 2 typed some unusual characters in the song information, these characters will look different on this fork. However, I don't see why any user would consciously do this. Even if such cases exist, I don't consider them as a problem. International letters are perfectly fine, because the international letters in the original encoding are exactly where there are in Latin-1 (the original encoding is something similar to [CP437](https://en.wikipedia.org/wiki/Code_page_437)).

In the `src/` folder, the original font can be found as `chargen_original.bin` and the new one as `chargen.bin`.

## New Keybinds

- Press (<kbd>Shift</kbd>+)<kbd>\`</kbd> to change editing mode instead of <kbd>Tab</kbd>, unless we are editing song info or instrument names. The song name editor is skipped during the looping.
- Press (<kbd>Shift</kbd>+)<kbd>Tab</kbd> to switch channel in the pattern editor instead of <kbd>\`</kbd>.
- Hold <kbd>Alt</kbd> to toggle menu options at top (`PLAY`, `SAVE`, `LOAD`, etc.), instead of holding the right mouse button.
- At top right, left click to switch to the next multiplier option and right click to switch to the previous one, instead of clicking at the left / right part of its label.

## Other Changes

- "Non-following playback" is no longer a concept. The pattern editor always automatically scrolls during a playback.
- Default to nearest-neighbor scaling (i.e. setting `SDL12COMPAT_SCALE_METHOD=nearest` internally).
- In the three input fields of the file selector, entry will scroll accordingly if its length exceeds the pop-up's width.
