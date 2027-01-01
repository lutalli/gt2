//
// GOATTRACKER v2 online help
//

#define GHELP_C

#include "goattrk2.h"

#define HELP_HEADER 15
#define HELP_NORMAL 7

int printrows(int column, int row, int color, char *strings[] ) {
  int n = 0;
  while(strings[n]) {
    printtext(column, row++, color, strings[n++]);
  }
  return row;
}

void onlinehelp(int standalone,int context)
{
  char *helpkeys[] = {
    "          " STR_UP "  " STR_DOWN "  Scroll up/down                 TAB  Toggle context",
    "",
    "    PGUP  PGDN  Fast scroll up/down            F12  Exit help",
    "    CTRL+ " STR_UP "  " STR_DOWN "                                 ESC",
    "",
    "    HOME   END  Jump to top/bottom",
    NULL
  };

  char *genkeys[] = {
    "    [HOLD] ALT  Toggle menu",
    "",
    "            F1  Play from beginning",
    "            F2  Play from current position",
    "            F3  Play current patterns",
    "            F4  Stop playing",
    "",
    "            F5  Go to pattern editor",
    "            F6  Go to orderlist editor",
    "            F7  Go to instrument/table editor",
    "            F8  Go to songname editor",
    "",
    "            F9  Pack, relocate and save PRG, SID, etc.",
    "",
    "           F10  Select previous subtune",
    "           F11  Select next subtune",
    "",
    "           F12  This screen",
    "",
    "        CTRL+O  Load song/instrument",
    "        CTRL+S  Save song/instrument",
    "        CTRL+M  Merge-load song",
    "",
    "    (SHIFT+) `  Cycle between editing modes",
    "",
    "          (  )  Change \"ADD\" steps",
    "          -  =  Select octave (except in Song Edit Mode)",
    "          [  ]  Select instrument",
    "          ;  '  Move song start position on all channels",
    "          :  \"  Move song end position on all channels",
    "",
    "        CTRL+D  Clear all selection",
    "",
    "           INS  Insert row",
    "     BACKSPACE  Delete row",
    "                (Press on endmark to change pattern length)",
    "",
    "      SHIFT+F4  Mute current channel",
    "",
    "      SHIFT+F5  Decrease speed multiplier",
    "      SHIFT+F6  Increase speed multiplier",
    "",
    "      SHIFT+F7  Edit hardrestart ADSR",
    "      SHIFT+F8  Switch between 6581 and 8580 SID models",
    "",
    "     SHIFT+ESC  Optimize musicdata, or clear musicdata and set default",
    "                pattern length",
    "",
    "      CTRL+ESC  Exit program",
    NULL
  };

  char *patternkeys[] = {
    "          JAM!  Enter notes according to selected note-entry mode",
    "      0-9  A-F  Enter command parameters",
    "           DEL  Insert rest",
    "",
    "             A  --- (Keyoff)    (except in DMC mode)",
    "       SHIFT+A  +++ (Keyon)     (except in DMC mode)",
    "",
    "        RETURN  Edit table      (on a table-utilizing command)",
    "                Edit instrument (on a non-zero instrument number)",
    "                --- (Keyoff)    (otherwise)",
    "  SHIFT+RETURN  +++ (Keyon)",
    "",
    "          <  >  Select pattern",
    "  (SHIFT+) TAB  Select channel",
    "           ESC  Switch between jam/editmode",
    "",
    "         SPACE  Play current patterns / Stop playback",
    "   SHIFT+SPACE  Play from start position",
    "    CTRL+SPACE  Play from beginning",
    "",
    "     SHIFT+" STR_UP " " STR_DOWN "  Mark pattern",
    "        CTRL+A  Mark/unmark whole pattern",
    "",
    "        CTRL+X  Cut pattern",
    "        CTRL+C  Copy pattern",
    "        CTRL+V  Paste Pattern",
    "",
    "       SHIFT+I  Invert selection/pattern",
    "",
    "       SHIFT+J  Join pattern with next pattern in orderlist",
    "       SHIFT+K  Split pattern from edit position",
    "",
    "       SHIFT+O  Shrink pattern",
    "       SHIFT+P  Expand pattern",
    "",
    "       SHIFT+Q  Transpose halfstep up",
    "       SHIFT+A  Transpose halfstep down",
    "       SHIFT+W  Transpose octave up",
    "       SHIFT+S  Transpose octave down",
    "",
    "       SHIFT+E  Copy effects",
    "       SHIFT+R  Paste effects",
    "",
    "       SHIFT+M  Increase highlighting step",
    "       SHIFT+N  Decrease highlighting step",
    "",
    "       SHIFT+H  Calculate \"hifi\" left/right shifted speedtable entry",
    "                for portamento or vibrato",
    "",
    "       SHIFT+1  Mute channel 1",
    "       SHIFT+2  Mute channel 2",
    "       SHIFT+3  Mute channel 3",
    NULL
  };

  char *songkeys[] = {
    "      0-9  A-F  Enter pattern numbers",
    "          -  +  Insert transpose down/up command",
    "             R  Insert repeat command",
    "",
    "          <  >  Change value under cursor",
    "  (SHIFT+) TAB  Go to next/previous position",
    "                (same as pressing " STR_LEFT " or " STR_RIGHT " twice)",
    "",
    "    PGUP  PGDN  Fast navigation",
    "      CTRL+" STR_LEFT " " STR_RIGHT,
    "",
    "        RETURN  Go to patterns on all channels",
    "  SHIFT+RETURN  Go to pattern on one channel",
    "",
    "         SPACE  Set start positions on all channels",
    "   SHIFT+SPACE  Set start position on one channel",
    "",
    "     BACKSPACE  Set end positions on all channels",
    "SHIFT+BACKSPCE  Set end position on one channel",
    "",
    "     SHIFT+" STR_LEFT " " STR_RIGHT "  Mark orderlist",
    "        CTRL+A  Mark/unmark whole orderlist",
    "",
    "        CTRL+X  Cut channel orderlist",
    "        CTRL+C  Copy channel orderlist",
    "        CTRL+V  Paste channel orderlist",
    "",
    "       SHIFT+1  Swap current channel orderlist with channel 1",
    "       SHIFT+2  Swap current channel orderlist with channel 2",
    "       SHIFT+3  Swap current channel orderlist with channel 3",
    NULL
  };

  char *instkeys[] = {
    "      0-9  A-F  Enter parameters",
    "",
    "          <  >  Select instrument",
    "  (SHIFT+) TAB  Select parameter",
    "        RETURN  Go to table position indicated by",
    "                wave/pulse/filter/vibratoposition.",
    "",
    "         SPACE  Play test note",
    "   SHIFT+SPACE  Silence test note",
    "",
    "        CTRL+X  Cut instrument",
    "        CTRL+C  Copy instrument",
    "        CTRL+V  Paste instrument",
    "  CTRL+SHIFT+V  Smart paste instrument",
    "",
    "       SHIFT+N  Edit instrumentn name",
    "       SHIFT+U  Unlock/lock table scrolling",
    "",
    "     SHIFT+DEL  Delete instrument and table data",
    " or SHIFT+BCSP",
    "",
    "  SHIFT+RETURN  Set tablepointer to empty position or convert old",
    "                style vibrato parameter",
    NULL
  };

  char *tablekeys[] = {
    "      0-9  A-F  Enter parameters",
    "",
    "  (SHIFT+) TAB  Select table",
    "        RETURN  Go to corresponding instrument parameter",
    "",
    "         SPACE  Play test note",
    "   SHIFT+SPACE  Silence test note",
    "",
    "     SHIFT+" STR_UP " " STR_DOWN "  Mark table",
    "",
    "        CTRL+X  Cut table",
    "        CTRL+C  Copy table",
    "        CTRL+V  Paste table",
    "",
    "       SHIFT+U  Unlock/lock table scrolling",
    "",
    "       SHIFT+Q  Tranpose speedtable portamento speed haltstep up",
    "       SHIFT+A  Tranpose speedtable portamento speed haltstep down",
    "       SHIFT+W  Tranpose speedtable portamento speed octave up",
    "       SHIFT+S  Tranpose speedtable portamento speed octave down",
    "",
    "       SHIFT+L  Convert <limit,speed> modulation step to <time,speed>",
    "       SHIFT+N  Negate relative note   (wavetable)",
    "                Negate speed parameter (pulse/filtertable)",
    "       SHIFT+R  Convert note between absolute/relative (wavetable)",
    "",
    "       SHIFT+O  Optimize current table (remove unused entries)",
    NULL
  };

  char *songnamekeys[] = {
    "             " STR_UP   "  Select previous field",
    " RETURN  or  " STR_DOWN "  Select next field",
    "           ESC  Exit Song Name Editor",
    NULL
  };

  char *pattcmds[] = {
    "0XY  Do nothing. Databyte will always be 00.",
    "",
    "1XY  Portamento up. XY is index to a 16-bit speed in speedtable.",
    "",
    "2XY  Portamento down. XY is index to a 16-bit speed in speedtable.",
    "",
    "3XY  Toneportamento. Raise or lower pitch until target note has been",
    "     reached. XY is index to a 16-bit speed or 00 for ""tie note"".",
    "",
    "4XY  Vibrato. XY is index to speedtable. Left side value determines",
    "     how long until the direction changes (speed) and right side value",
    "     is the amount of pitch change each tick (depth).",
    "",
    "5XY  Set attack/decay register to value XY.",
    "",
    "6XY  Set sustain/release register to value XY.",
    "",
    "7XY  Set waveform register to value XY. If a wavetable is actively",
    "     changing the channel's waveform at the same time, will be",
    "     ineffective.",
    "",
    "8XY  Set wavetable pointer. 00 stops wavetable execution.",
    "",
    "9XY  Set pulsetable pointer. 00 stops pulsetable execution.",
    "",
    "AXY  Set filtertable pointer. 00 stops filtertable execution.",
    "",
    "BXY  Set filter control. X is resonance and Y is channel bitmask.",
    "     00 turns filter off and also stops filtertable execution.",
    "",
    "CXY  Set filter cutoff to XY. Can be ineffective if the filtertable is",
    "     active and also changing the cutoff.",
    "",
    "DXY  Set mastervolume to Y, if X is 0. If X is not 0, value XY is",
    "     copied to the timing mark location, which is playeraddress+$3F.",
    "",
    "EXY  Funktempo. XY is an index to speedtable. Will alternate left side",
    "     and right side tempo values on each pattern step.",
    "",
    "FXY  Set tempo. Values 03-7F set tempo on all channels, values 83-FF",
    "     only on current channel (subtract 80 to get actual tempo).",
    "     Tempos 00 and 01 recall the funktempos set by EXY command.",
    NULL
  };

  char *instparm[] = {
    "   Attack/Decay  0 is fastest attack or decay, F is slowest",
    "",
    "Sustain/Release  Sustain level 0 is silent and F is the loudest.",
    "                 Release behaves like Attack & Decay (F is slowest).",
    "",
    "  Wavetable Pos  Wavetable start position. Value 00 stops the",
    "                 wavetable execution and is not very useful.",
    "",
    " Pulsetable Pos  Pulsetable start position. Value 00 will leave pulse",
    "                 execution untouched.",
    "",
    "Filtertable Pos  Filtertable start position. Value 00 will leave",
    "                 filter execution untouched. In most cases it makes",
    "                 sense to have a filter-controlling instrument only on",
    "                 one channel at a time.",
    "",
    "  Vibrato Param  Instrument vibrato parameters. An index to the",
    "                 speedtable, see command 4XY.",
    "",
    "  Vibrato Delay  How many ticks until instrument vibrato starts.",
    "                 Value 00 turns instrument vibrato off.",
    "",
    "  HR/Gate Timer  How many ticks before note start note fetch, gateoff",
    "                 and hard restart happen. Can be at most tempo - 1.",
    "                 So on tempo 4 highest acceptable value is 3.",
    "                 Bitvalue 80 disables hard restart and",
    "                 bitvalue 40 disables gateoff.",
    "",
    "  1stFrame Wave  Waveform used on init frame of the note,",
    "                 usually 09 (gate + testbit).",
    "                 Special values:",
    "                     00  Gate unchanged",
    "                     FE  Leave waveform unchanged and set gate off",
    "                     FF  Gate on",
    NULL
  };

  char *tables[] = {
    "Wavetable left side:",
    "       00  Leave waveform unchanged",
    "    01-0F  Delay this step by 1-15 frames",
    "    10-DF  Waveform values",
    "    E0-EF  Inaudible waveform values 00-0F",
    "    F0-FE  Execute command 0XY-EXY. Right side is parameter",
    "       FF  Jump. Right side tells jump position (00 = stop)",
    "",
    "Wavetable right side:",
    "    00-5F  Relative notes",
    "    60-7F  Negative relative notes (lower pitch)",
    "       80  Keep frequency unchanged",
    "    81-DF  Absolute notes C#0 - B-7",
    "",
    "Pulsetable left side:",
    "    01-7F  Pulse modulation step. Left side indicates time and right",
    "           side the speed (8bit signed value).",
    "    8X-FX  Set pulse width. X is the high 4 bits, right side tells the",
    "           8 low bits.",
    "       FF  Jump. Right side tells jump position (00 = stop)",
    "",
    "Filtertable left side:",
    "       00  Set cutoff, indicated by right side",
    "    01-7F  Filter modulation step. Left side indicates time and right",
    "           side the speed (signed 8bit value)",
    "    80-F0  Set filter parameters. Left side high nybble tells the",
    "           passband (90 = lowpass, A0 = bandpass etc.) and right side",
    "           tells resonance/channel bitmask, as in command BXY.",
    "       FF  Jump. Right side tells jump position (00 = stop)",
    "",
    "Speedtable vibrato:",
    "    XX YY  Left side tells how long until vibrato direction changes",
    "           (speed), right side is the value added to pitch each tick",
    "           (depth).",
    "",
    "Speedtable portamento:",
    "    XX YY  A 16-bit value added to pitch each tick. Left side is the",
    "           MSB and the right side the LSB.",
    "",
    "Speedtable funktempo:",
    "    XX YY  Two 8-bit tempo values that are alternated on each pattern",
    "           row, starting from the left side.",
    "",
    "For both vibrato and portamento, if XX has the high bit ($80) set,",
    "note independent vibrato depth / portamento speed calculation is",
    "enabled, and YY specifies the divisor (higher value " STR_RIGHT " lower result",
    "and more rastertime taken).",
    NULL
  };

  int hview = -1;

  int lastrow=0;

  int left = (consolewidth - 70) / 2;

  for (;;)
  {
    int y = hview + 3;

    clearscreen();
    if(!context) {
      printtext(left, y, HELP_HEADER, "HELP NAVIGATION");
      y += 2;
      y = printrows(left, y, HELP_NORMAL, helpkeys);
      y += 2;

      printtext(left, y, HELP_HEADER, "GENERAL KEYS");
      y += 2;
      y = printrows(left, y, HELP_NORMAL, genkeys);
      y += 2;

      printtext(left, y, HELP_HEADER, "PATTERN EDIT MODE");
      y += 2;
      y = printrows(left, y, HELP_NORMAL, patternkeys);
      y += 2;

      printtext(left, y, HELP_HEADER, "SONG EDIT MODE");
      y += 2;
      y = printrows(left, y, HELP_NORMAL, songkeys);
      y += 2;

      printtext(left, y, HELP_HEADER, "INSTRUMENT EDIT MODE");
      y += 2;
      y = printrows(left, y, HELP_NORMAL, instkeys);
      y += 2;

      printtext(left, y, HELP_HEADER, "TABLE EDIT MODE");
      y += 2;
      y = printrows(left, y, HELP_NORMAL, tablekeys);
      y += 2;

      printtext(left, y, HELP_HEADER, "SONGNAME EDIT MODE");
      y += 2;
      y = printrows(left, y, HELP_NORMAL, songnamekeys);
      y += 2;

      printtext(left, y, HELP_HEADER, "PATTERN COMMANDS");
      y += 2;
      y = printrows(left, y, HELP_NORMAL, pattcmds);
      y += 2;

      printtext(left, y, HELP_HEADER, "INSTRUMENT PARAMETERS");
      y += 2;
      y = printrows(left, y, HELP_NORMAL, instparm);
      y += 2;

      printtext(left, y, HELP_HEADER,"TABLES");
      y += 2;
      y = printrows(left, y, HELP_NORMAL, tables);
      y += 2;
    } else {
      printtext(left, y, HELP_HEADER, "HELP NAVIGATION");
      y += 2;
      y = printrows(left, y, HELP_NORMAL, helpkeys);
      y += 2;

      switch(editmode) {
      case EDIT_PATTERN:
        printtext(left, y, HELP_HEADER, "PATTERN EDIT MODE");
        y += 2;
        y = printrows(left, y, HELP_NORMAL, patternkeys);
        y += 2;
        printtext(left, y, HELP_HEADER, "PATTERN COMMANDS");
        y += 2;
        y = printrows(left, y, HELP_NORMAL, pattcmds);
        y += 2;
        break;
      case EDIT_ORDERLIST:
        printtext(left, y, HELP_HEADER, "SONG EDIT MODE");
        y += 2;
        y = printrows(left, y, HELP_NORMAL, songkeys);
        y += 2;
        break;
      case EDIT_INSTRUMENT:
        printtext(left, y, HELP_HEADER, "INSTRUMENT EDIT MODE");
        y += 2;
        y = printrows(left, y, HELP_NORMAL, instkeys);
        y += 2;
        printtext(left, y, HELP_HEADER, "INSTRUMENT PARAMETERS");
        y += 2;
        y = printrows(left, y, HELP_NORMAL, instparm);
        y += 2;
        break;
      case EDIT_NAMES:
        printtext(left, y, HELP_HEADER, "SONGNAME EDIT MODE");
        y += 2;
        y = printrows(left, y, HELP_NORMAL, songnamekeys);
        y += 2;
        break;
      case EDIT_TABLES:
        printtext(left, y, HELP_HEADER, "TABLE EDIT MODE");
        y += 2;
        y = printrows(left, y, HELP_NORMAL, instkeys);
        y += 2;
        printtext(left, y, HELP_HEADER,"TABLES");
        y += 2;
        y = printrows(left, y, HELP_NORMAL, tables);
        y += 2;
        break;
      default:
        break;
      }

    }

    if(!lastrow) lastrow = y;

    printblank(0, 0, consolewidth);
    sprintf(textbuffer, "%s", programname);
    printtext(0, 0, HELP_HEADER, textbuffer);
    sprintf(textbuffer, "Online Help");
    printtext(consolewidth - 11, 0, HELP_HEADER, textbuffer);

    printbg(0, 0, 1, consolewidth);

    fliptoscreen();
    waitkeymousenoupdate();

    if (win_quitted)
    {
      exitprogram = 1;
      break;
    }

    switch(rawkey)
    {
      case KEY_UP:
        hview += ctrlpressed ? PGUPDNREPEAT : 1;
        break;

      case KEY_DOWN:
        hview -= ctrlpressed ? PGUPDNREPEAT : 1;
        break;

      case KEY_PGUP:
        hview+=PGUPDNREPEAT;
        break;

      case KEY_PGDN:
        hview-=PGUPDNREPEAT;
        break;

      case KEY_HOME:
      hview = -1;
      break;

      case KEY_END:
      hview = -(lastrow-consoleheight+1);
      break;

      case KEY_TAB:
        context = !context;
        hview = -1;
        lastrow = 0;
        continue;
        break;

      case KEY_ESC:
      case KEY_F12:
      goto EXITHELP;
      break;

      break;
    }

    if ((mouseb) && (mousey == 1)) hview++;
    if ((mouseb) && (mousey == consoleheight-1)) hview--;

    if (hview > -1) hview = -1;
    if (hview < -(lastrow-consoleheight+1)) hview = -(lastrow-consoleheight+1);
    if ((mouseb) && (!prevmouseb) && (!mousey)) break;
  }
  EXITHELP: ;
  if(!standalone) {
    printmainscreen();
    key = 0;
    rawkey = 0;
  }
}

