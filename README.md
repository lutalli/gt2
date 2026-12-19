# gt2

<p align="center"><img width="1280" height="900" alt="gt2" src="https://github.com/user-attachments/assets/5497db1c-c90e-49d8-95dd-6cb0ade6a670" /></p>

This is a personal fork of [GoatTracker 2](https://sourceforge.net/projects/goattracker2/).

Current version: `v2.77-L1.2`

## Change Summary

This fork introduces a more flexible interface, improved fullscreen rendering and several minor changes. Also the [Commodore 64](https://en.wikipedia.org/wiki/Commodore_64) font is used instead of [IBM VGA 8x16](https://int10h.org/oldschool-pc-fonts/fontlist/font?ibm_vga_8x16).

### New Options

- `-axx`: Set console width (≥ `70`, DEFAULT = `80`)
- `-bxx`: Set console height (≥ `35`, DEFAULT = `50`)
- `-cxx`: Whether to force compact layout (`0` = no, `1` = yes, DEFAULT = `0`)
- `-Xxx`: Window type (`0` = window, `1` = fullscreen, `2` = **adaptive fullscreen**, DEFAULT = `0`)

### New Keybinds

- Press (<kbd>Shift</kbd>+)<kbd>\`</kbd> to switch editing mode. Disabled while editing song info or instrument names. Song name editor is skipped.
- Press (<kbd>Shift</kbd>+)<kbd>Tab</kbd> to switch channels in the pattern editor.
- Hold <kbd>Alt</kbd> to toggle menu options at top of the screen (`PLAY`, `SAVE`, `LOAD`, etc.).
- Press <kbd>Shift</kbd>+<kbd>D</kbd> to clear all selections on the screen.
- In online help, press <kbd>Tab</kbd> to toggle context. Press <kbd>F12</kbd> or <kbd>Esc</kbd> to exit help.
- At top right, left click to switch to the next multiplier option and right click to switch to the previous one.

## Flexible Interface

The command line options `-axx` and `-bxx` allow you to customize the width and height of GoatTracker's emulated console.

Unlike the original GoatTracker, where positions and dimensions of UI components are hard-coded, this fork calculates them dynamically so that UI components are always properly positioned and resized.

## Compact Layout

To make the interface usable in narrower windows, a **compact layout** is designed where the instrument parameters and tables are displayed in a more compact way. This layout will be automatically applied if the given width is below a certain threshold, otherwise the regular layout is applied. However, you can choose to always use the compact layout by setting `-c01`.

## Pixel-Perfect Fullscreen Rendering

In the original GoatTracker, fullscreen mode stretches the interface to fit the entire screen, making characters blurry. Even if you set `SDL12COMPAT_SCALE_METHOD=nearest` to use nearest-neighbor scaling, they will still appear uneven, unless your screen resolution happens to fit.

The fork uses a different rendering approach. Instead of stretching, it keeps the same dimensions and scale as in windowed mode, centering it on the screen. Unfilled space will appear as black bars.

You can reduce or even eliminate these black bars by increasing the console dimensions (with `-axx` and `-bxx`). The font used by this fork has a character size of **8x9 pixels**, so if your screen resolution is divisible by 8 horizontally and 9 vertically, you can resize the console in a way where there is no black bar at all.

In fact, you can enable the **adaptive fullscreen mode** with `-X02` to make the program resize it for you. It will expand the console to use as much of the available screen space as possible. Here is the underlying math (`scale factor` is the one you set for `-wxx`):

```
(console width)  = ⌊ (screen width)  / (8 * scale factor) ⌋
(console height) = ⌊ (screen height) / (9 * scale factor) ⌋
```

This mode does not modify the saved values of `-axx` and `-bxx`.

The scaling filter is also defaulted to nearest-neighbor instead of linear, therefore no blur.

## New Font

The original GoatTracker uses [IBM VGA 8x16](https://int10h.org/oldschool-pc-fonts/fontlist/font?ibm_vga_8x16) as its font:

<p align="center"><img width="512" height="1024" alt="font_gt" src="https://github.com/user-attachments/assets/1c969495-511c-4ffc-bb43-8fa010e29a20" /></p>

It has been replaced with a custom variation of the **Commodore 64 font**, with a character size of 8x9. Roughly the first half of the new font is based on the original C64 font, and the rest are designed by myself (most of which are international letters):

<p align="center"><img width="512" height="576" alt="font_c64" src="https://github.com/user-attachments/assets/7db11fdd-1bea-4e3d-b6c9-2607195b0bbd" /></p>

In the `src/` folder, the original font can be found as `chargen_original.bin` and the new one as `chargen.bin`.

### Character Encoding

As you can see, the new font uses a different character encoding from the original. It is primarily [Latin-1](https://en.wikipedia.org/wiki/ISO/IEC_8859-1), with some additional characters (e.g. box-drawing characters that I utilize to create a nice border for the file selector); while the original encoding is something similar to [CP437](https://en.wikipedia.org/wiki/Code_page_437). I did this instead of sticking to the original encoding because I find it cleaner and more convenient this way.

This change could theoretically cause inconsistencies: If someone created a song with the original GoatTracker and typed some unusual characters in song information, they may look different on this fork. Though I don't really consider this as an issue. International letters are unaffected, as their positions are retained in the new encoding. In fact, the new font offers a few more international letters than the original.

## Other Changes

- The mouse cursor is hidden after any key press (except <kbd>Alt</kbd>) and reappears as soon as the mouse is moved.
- The pattern editor always automatically scrolls during a playback. There is no "non-following playback" anymore.
- Text entries in file selector will scroll horizontally if the text exceeds the available space.
- Outside text entries in file selector, long file and directory names are truncated with an ellipsis in the middle.
