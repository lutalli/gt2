# GoatTracker v2.77-L20

<img width="1920" height="1200" alt="image" src="https://github.com/user-attachments/assets/f4e9fa0d-22af-4410-b87d-f4035e1b0ba5" />

## Summary

This is a personal fork of [GoatTracker 2](https://sourceforge.net/projects/goattracker2/). It introduces

- a more flexible interface,
- improved fullscreen rendering,
- simpler custom palette support,
- new keybinds,
- a few bug fixes and quality-of-life changes.

Also, the [Commodore 64](https://en.wikipedia.org/wiki/Commodore_64) font is used!

### New Command Line Options

| Option | Description | Default |
| :----: | :---------- | :-----: |
| `-axx` | Set console width (minimum: `70`) | `80` |
| `-bxx` | Set console height (minimum: `35`) | `50` |
| `-cxx` | Whether to force compact layout (`0` = no, `1` = yes) | `0` |
| `-sxx` | Whether to render scanlines (`0` = no, `1` = yes) | `0` |
| `-Xxx` | Window type (`0` = window, `1` = fullscreen, `2` = *adaptive fullscreen*) | `0` |
| `-pxx` | Custom palette (`0` = default palette) | `0` |

### New Keybinds

Notice that <kbd>Shift</kbd> and <kbd>Ctrl</kbd> are no longer equivalent!

| Context | Key | Action |
| :-----: | :-: | :----: |
| General | <kbd>Ctrl</kbd>+<kbd>O</kbd> | Load song/instrument |
| General | <kbd>Ctrl</kbd>+<kbd>S</kbd> | Save song/instrument |
| General | <kbd>Ctrl</kbd>+<kbd>M</kbd> | Merge-load song |
| General | Hold <kbd>Alt</kbd> | Toggle menu options |
| | | |
| General | <kbd>Ctrl</kbd>+<kbd>Esc</kbd> | Quit |
| General | <kbd>Shift</kbd>+<kbd>Esc</kbd> | Optimize music data |
| Pattern Editor | <kbd>Esc</kbd> | Toggle EDIT/JAM mode |
| Pattern Editor | <kbd>Space</kbd> | Play current patterns / Stop playback |
| Pattern Editor | <kbd>Shift</kbd>+<kbd>Space</kbd> | Play from start position |
| Pattern Editor | <kbd>Ctrl</kbd>+<kbd>Space</kbd> | Play from beginning |
| | | |
| General | <kbd>(</kbd>/<kbd>)</kbd> | Change ADD |
| General<br />(except Song Editor) | <kbd>-</kbd>/<kbd>=</kbd> | Select octave |
| General<br />(except Song Editor) | <kbd>[</kbd>/<kbd>]</kbd> | Select instrument |
| General | <kbd>;</kbd>/<kbd>'</kbd> | Move start position on all channels |
| General | <kbd>:</kbd>/<kbd>"</kbd> | Move start position on all channels |
| | | |
| Song Editor | <kbd>Return</kbd> | Go to pattern on all channels |
| Song Editor | <kbd>Shift</kbd>+<kbd>Return</kbd> | Go to pattern on one channel |
| Song Editor | <kbd>Space</kbd> | Set start position on all channels |
| Song Editor | <kbd>Shift</kbd>+<kbd>Space</kbd> | Set start position on one channel |
| Song Editor | <kbd>Backspace</kbd> | Set end position on all channels |
| Song Editor | <kbd>Shift</kbd>+<kbd>Backspace</kbd> | Set end position on one channel |
| | | |
| General | <kbd>Ctrl</kbd>+<kbd>X</kbd> | Cut |
| General | <kbd>Ctrl</kbd>+<kbd>C</kbd> | Copy |
| General | <kbd>Ctrl</kbd>+<kbd>V</kbd> | Paste |
| Instrument Editor | <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>V</kbd> | Smart paste instrument |
| Pattern Editor<br />Song Editor | <kbd>Ctrl</kbd>+<kbd>A</kbd> | Select all |
| General | <kbd>Ctrl</kbd>+<kbd>D</kbd> | Clear all selections on the screen |
| | | |
| General | (<kbd>Shift</kbd>+)<kbd>\`</kbd> | Switch editing mode<br />(Song Name Editor is skipped) |
| Pattern Editor | <kbd>\<</kbd>/<kbd>\></kbd> | Select pattern |
| Pattern Editor | (<kbd>Shift</kbd>+)<kbd>Tab</kbd> | Select channel |
| Instrument Editor | <kbd>\<</kbd>/<kbd>\></kbd> | Select instrument |
| Instrument Editor | (<kbd>Shift</kbd>+)<kbd>Tab</kbd> | Select parameter |
| Song Editor | <kbd>\<</kbd>/<kbd>\></kbd> | Change value under cursor |
| Song Editor | (<kbd>Shift</kbd>+)<kbd>Tab</kbd> | Go to next/previous position<br />(same as <kbd>Left</kbd>/<kbd>Right</kbd> twice) |
| Song Editor | <kbd>Ctrl</kbd>+<kbd>Left</kbd>/<kbd>Right</kbd> | Fast navigation |
| Table Editor | (<kbd>Shift</kbd>+)<kbd>Tab</kbd> | Select table |
| Help | (<kbd>Shift</kbd>+)<kbd>Tab</kbd> | Toggle context |
| Help | <kbd>Ctrl</kbd>+<kbd>Up</kbd>/<kbd>Down</kbd> | Fast scroll |
| Help | <kbd>F12</kbd>/<kbd>Esc</kbd> | Exit help |
| Song Name Editor | <kbd>Esc</kbd> | Exit Song Name Editor |
| | | |
| General | <kbd>F10</kbd> | Select previous subtune |
| General | <kbd>F11</kbd> | Select next subtune |
| | | |
| Pattern Editor | <kbd>Del</kbd> | Insert rest |
| Pattern Editor | <kbd>Backspace</kbd> | Delete row |
| Pattern Editor<br />(except in DMC mode) | <kbd>A</kbd> | Insert `---` (keyoff) |
| Pattern Editor<br />(except in DMC mode) | <kbd>Shift</kbd>+<kbd>A</kbd> | Insert `+++` (keyon) |

## Flexible Interface

The command line options `-axx` and `-bxx` allow you to customize the width and height of GoatTracker's emulated console.

Unlike the original GoatTracker, where positions and dimensions of UI components are hard-coded, this fork calculates them dynamically so that UI components are always properly positioned and resized.

## Compact Layout

A **compact layout** is designed for narrow windows. It will be automatically applied if the given width is below a certain threshold, otherwise the regular layout is applied. However, you can choose to always use the compact layout by setting `-c01`.

## Pixel-Perfect Fullscreen Rendering

In the original GoatTracker, fullscreen mode stretches the interface to fit the entire screen, making characters blurry. Even if you set `SDL12COMPAT_SCALE_METHOD=nearest` to use nearest-neighbor scaling, they will still appear uneven (unless your screen resolution happens to fit).

This fork uses a different rendering approach. Instead of stretching, **it keeps the same dimensions and scale as in windowed mode,** and unfilled space will appear as black bars.

You can reduce or even eliminate these black bars by increasing the console dimensions. The font used by this fork has a character size of **8x9 pixels**, so if your screen resolution is divisible by 8 horizontally and 9 vertically, you can resize the console in a way where there is no black bar at all.

You can even enable the **adaptive fullscreen mode** with `-X02` to make the program resize it for you. It will expand the console so it uses as much of the available screen space as possible. Here is the underlying math (`scale factor` is the one you set for `-wxx`):

```
(console width)  = ⌊ (screen width)  / (8 * scale factor) ⌋
(console height) = ⌊ (screen height) / (9 * scale factor) ⌋
```

This mode does not modify the saved values of `-axx` and `-bxx`.

The scaling filter is also defaulted to nearest-neighbor instead of linear, therefore no blur.

## Scanlines

In the original GoatTracker, characters will be rendered with scanlines if the scaling is set to 3x or 4x. This fork does not render scanlines by default. You can still turn on scanlines with `-s01`, and it will work with 2x scaling too.

## Custom Palette

Although undocumented, the original GoatTracker 2.77 already has a built-in support for custom palettes. It will apply colors from a file named `custom.pal` in the starting directory, if the file exists. The file must use the JASC-PAL format with exactly 256 colors. However, GoatTracker only uses a subset of the first 16 colors and ignores all other colors.

This fork made it much easier to specify a custom palette. Instead of an external file, you define the whole palette through a special string, using the command line option `-p<palette string>`. This string has the following format:

```
rrggbb:rrggbb:rrggbb:rrggbb:rrggbb:rrggbb:rrggbb:rrggbb:rrggbb:rrggbb:abcd
```

- The `:` characters are only for readability. You can replace them with any other character you like, such as `,` or `|`.
- The first 10 `rrggbb` values are **hexadecimal color codes** for all the colors used by the palette. They must be **written in lowercase**.
- The `abcd` value at the end defines the four color indices for **cursor flash**, in the given order.
  - For example, `0635` means that the cursor flash cycles through the `0`th, `6`th, `3`rd and `5`th colors from the palette.
  - If you set all four indices to the same value, such as `1111`, the cursor will stay at color `1`, i.e. will not flash.
  - In this representation, `1848` is the cursor flash cycle used by the original GoatTracker.
- IMPORTANT: The colors will be converted to **6-bit per channel**!

**Color Roles:**

| Color Index | Roles |
| :---------: | :--------------------- |
| Color `0`   | Background |
| Color `1`   | Selection background, top bar background |
| Color `2`   | Normal text |
| Color `3`   | Notes, commands, highlighted line numbers, etc. |
| Color `4`   | Titles, headings, etc. |
| Color `5`   | Editable text, orderlist start position, etc. |
| Color `6`   | Muted channels |
| Color `7`   | Orderlist playing position |
| Color `8`   | Can only be used by cursor flash |
| Color `9`   | Mouse cursor |

**Examples:**

| Name | Palette & Preview |
| :--: | :---------------: |
| Default | `0` |
| | <img width="1120" height="630" alt="image" src="https://github.com/user-attachments/assets/3718418a-05ff-4a88-a950-caa20f85df36" /> |
| [Catppuccin](https://catppuccin.com/palette) | `1e1e2e:313244:cdd6f4:89b4fa:cba6f7:a6e3a1:6c7086:f38ba8:f9e2af:b4befe:8765` |
| | <img width="1120" height="630" alt="image" src="https://github.com/user-attachments/assets/1f15700b-c33e-4e61-b999-eed3b148e243" /> |
| [Gruvbox](https://github.com/morhetz/gruvbox) | `282828:3c3836:fbf1c7:458588:b16286:d79921:a89984:98971a:cc241d:ebdbb2:8345` |
| | <img width="1120" height="630" alt="image" src="https://github.com/user-attachments/assets/e6835bda-200e-4ed1-9dce-353a98682835" /> |

## Bug Fixes

- FIXED: Pattern editor jerks at the beginning of an auto-follow playback.
- FIXED: "Play current patterns with auto-follow" (originally <kbd>Shift</kbd>+<kbd>F3</kbd>) doesn't do its job, but plays the position the last playback stopped at.
- FIXED: If we are looping between a start position and an end position, the position right before the start position strangely gets highlighted when the end position is being played.
- FIXED: Text entries in file selector will get cut off if the they exceed the available space. Now they will scroll instead.
- FIXED: Segmentation fault on exit, if the program is in fullscreen (hopefully this is fixed in the right way).

## Other Changes

- The pattern editor always automatically scrolls during a playback. There is no "non-following playback" anymore.
- The mouse cursor is hidden after any key press (except <kbd>Alt</kbd>) and reappears as soon as the mouse is moved.
- Outside text entries in file selector, long file and directory names are truncated with an ellipsis in the middle.
- Replace auto-advance mode with "ADD" parameter, which is the number of steps the pattern editor automatically jumps after entering a note.
- The feature "play from cursor position" (<kbd>Shift</kbd>+<kbd>Space</kbd>) is removed.
- Color of currently playing position overrides color of start position and end position.
- Start in jam mode.
- As a clearer way of indicating jam/editmode, pattern editor only highlights current row in edit mode.
- Patterns of shorter length don't go out of sight during a playback. GoatTracker 1.5x used to work like this!
- The channel playing status `XXX/YYY` will be displayed in hexdecimal or decimal according to the configuration.

## Font Stuff

The original GoatTracker uses the [IBM VGA 8x16](https://int10h.org/oldschool-pc-fonts/fontlist/font?ibm_vga_8x16) font:

<img width="768" height="384" alt="font_ibm" src="https://github.com/user-attachments/assets/c2e82ca5-9248-4f29-80aa-1bdcb66da8e6" />

It has been replaced with a custom variation of the **Commodore 64 font**, with a character size of 8x9. Roughly the first half of the new font is based on the original C64 font, and the rest are designed by myself (most of which are international letters):

<img width="768" height="216" alt="font_c64" src="https://github.com/user-attachments/assets/291834f0-9f76-4824-8a6d-865993c62fc4" />

In the `src/` folder, the original font can be found as `chargen_original.bin` and the new one as `chargen.bin`. The tools I used to edit these fonts are [Retro bitmap font editor](https://geekychris.github.io/tools/retro-font/) by Chris Collins and [fed](https://iolo.kr/fed/) by Dongsu Jang.

### Character Encoding

As you can see, the new font uses a different character encoding from the original. It is primarily [Latin-1](https://en.wikipedia.org/wiki/ISO/IEC_8859-1), with some additional characters (e.g. box-drawing characters that I utilize to create a nice border for the file selector); while the original encoding is something similar to [CP437](https://en.wikipedia.org/wiki/Code_page_437). I did this instead of sticking to the original encoding because I find it cleaner and more convenient this way.

This change could theoretically cause inconsistencies: If someone created a song with the original GoatTracker and typed some unusual characters in song information, they may look different on this fork. Though I don't really consider this as an issue. International letters are unaffected, as their positions are retained in the new encoding. In fact, the new font offers a few more international letters than the original.
