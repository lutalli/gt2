//
// GOATTRACKER v2 screen display routines
//

#define GDISPLAY_C

#include "goattrk2.h"

char *notename[] =
 {"C-0", "C#0", "D-0", "D#0", "E-0", "F-0", "F#0", "G-0", "G#0", "A-0", "A#0", "B-0",
  "C-1", "C#1", "D-1", "D#1", "E-1", "F-1", "F#1", "G-1", "G#1", "A-1", "A#1", "B-1",
  "C-2", "C#2", "D-2", "D#2", "E-2", "F-2", "F#2", "G-2", "G#2", "A-2", "A#2", "B-2",
  "C-3", "C#3", "D-3", "D#3", "E-3", "F-3", "F#3", "G-3", "G#3", "A-3", "A#3", "B-3",
  "C-4", "C#4", "D-4", "D#4", "E-4", "F-4", "F#4", "G-4", "G#4", "A-4", "A#4", "B-4",
  "C-5", "C#5", "D-5", "D#5", "E-5", "F-5", "F#5", "G-5", "G#5", "A-5", "A#5", "B-5",
  "C-6", "C#6", "D-6", "D#6", "E-6", "F-6", "F#6", "G-6", "G#6", "A-6", "A#6", "B-6",
  "C-7", "C#7", "D-7", "D#7", "E-7", "F-7", "F#7", "G-7", "G#7", "...", "---", "+++"};

char timechar[] = {':', ' '};

int timemin = 0;
int timesec = 0;
int timeframe = 0;

void printmainscreen(void)
{
  clearscreen();
  printstatus();
  fliptoscreen();
}

void displayupdate(void)
{
  if (cursorflashdelay >= 6)
  {
    cursorflashdelay %= 6;
    cursorflash++;
    cursorflash &= 3;
  }
  printstatus();
  fliptoscreen();
}

void printstatus(void)
{
  bool playinghere;
  int c, d, p, chnrow, view, color, color2, tx, ty;
  int cc = cursorcolortable[cursorflash];
  menu = 0;

  if (altpressed && (!eamode)) menu = 1;

  printblankc(0, 0, 15+16, consolewidth);

  if (!menu)
  {
    if (!strlen(loadedsongfilename))
      sprintf(textbuffer, "%s", programname);
    else
    {
      sprintf(textbuffer, "%s", loadedsongfilename);
      truncateel(textbuffer, 25);
    }
    printtext(0, 0, 15+16, textbuffer);

    if (!etlock)          printtext(consolewidth - 42, 0, 15+16, "U" );

    if (usefinevib)       printtext(consolewidth - 40, 0, 15+16, "FV");

    if (optimizepulse)    printtext(consolewidth - 37, 0, 15+16, "PO");

    if (optimizerealtime) printtext(consolewidth - 34, 0, 15+16, "RO");

    printtext(consolewidth - 31, 0, 15+16, ntsc ? "NTSC" : " PAL");

    printtext(consolewidth - 26, 0, 15+16, sidmodel ? "8580" : "6581");

    sprintf(textbuffer, "HR:%04X", adparam);
    printtext(consolewidth - 21, 0, 15+16, textbuffer);
    if (eamode) printbg(consolewidth - 18 + eacolumn, 0, cc, 1);

    if (multiplier)
    {
      sprintf(textbuffer, "%2dX", multiplier);
      printtext(consolewidth - 13, 0, 15+16, textbuffer);
    }
    else printtext(consolewidth - 13, 0, 15+16, "25Hz");

    printtext(consolewidth - 8, 0, 15+16, "F12=HELP");
  }
  else
  {
    printtext(toolbarleft, 0, 15+16, "PLAY  PLAYPOS  PLAYPATT  STOP  LOAD  SAVE  PACK/RL  HELP  CLEAR  QUIT");
  }

  if (isplaying())
  {
    for (c = 0; c < MAX_CHN; c++)
    {
      int newpos = chn[c].pattptr / 4;
      if (chn[c].advance) epnum[c] = chn[c].pattnum;

      if (newpos > pattlen[epnum[c]]) newpos = pattlen[epnum[c]];

      if (c == epchn)
      {
        eppos = newpos;
        epview = newpos - visiblepattrows / 2;
      }

      // @ENDPOSFIX
      // `chn[c].songptr` appears to be the song position that is *going to be played next*,
      // not the one currently being played. Usually that's right after the current one, so we
      // can compute  chnpos--  to deduce the actual current playing position.
      // However, if we are looping between a start position and an end position, this method
      // wouldn't work when we reach the end position, where the target position is the start
      // position. So in this specific case, we set `chnpos` to the end position instead of
      // subtracting 1 from it.                                           -- Luta, 2026-12-28
      newpos = chn[c].songptr;
      if (lastsonginit == PLAY_POS && newpos == espos[c])
        newpos = esend[c];
      else
      {
        newpos--;
        if (newpos < 0) newpos = 0;
      }
      if (newpos > songlen[esnum][c]) newpos = songlen[esnum][c];

      if ((c == eschn) && (chn[c].advance))
      {
        eseditpos = newpos;
        if (newpos - esview < 0)
        {
          esview = newpos;
        }
        if (newpos - esview >= visibleorderlist)
        {
          esview = newpos - visibleorderlist + 1;
        }
      }
    }
  }

  for (c = 0; c < MAX_CHN; c++)
  {
    sprintf(textbuffer, "CHN %d PATT.%02X", c+1, epnum[c]);
    printtext(pattleft + c * 15, 6, CTITLE, textbuffer);

    // During a playback, we compute a different view for each channel so everyone always stays
    // in sight. Otherwise, use epview. This is how GoatTracker 1.5x worked.
    if (playinghere = (epnum[c] == chn[c].pattnum && isplaying()))
    {
      chnrow = chn[c].pattptr / 4;
      if (chnrow > pattlen[chn[c].pattnum]) chnrow = pattlen[chn[c].pattnum];
      view = chnrow - visiblepattrows / 2;
    }
    else
      view = epview;

    for (d = 0; d < visiblepattrows; d++)
    {
      p = view + d;

      if      (recordmode  && p == eppos) color = CEDIT;
      else if (playinghere && p == chnrow)
      {
        if (recordmode)                   color = CEDIT;
        else                              color = CPLAYING;
      }
      else                                color = CNORMAL;

      if (chn[c].mute && color != CEDIT)  color = CMUTE;

      if ((p < 0) || (p > pattlen[epnum[c]]))
      {
        sprintf(textbuffer, "             ");
      }
      else
      {
        if (!(patterndispmode & 1))
        {
          if (p < 100)
            sprintf(textbuffer, " %02d", p);
          else
            sprintf(textbuffer, "%03d", p);
        }
        else
          sprintf(textbuffer, " %02X", p);

        if (pattern[epnum[c]][p*4] == ENDPATT)
        {
          sprintf(&textbuffer[3], " PATT. END");
          if (color == CNORMAL) color = CCOMMAND;
        }
        else
        {
          sprintf(&textbuffer[3], " %s %02X%01X%02X",
            notename[pattern[epnum[c]][p*4]-FIRSTNOTE],
            pattern[epnum[c]][p*4+1],
            pattern[epnum[c]][p*4+2],
            pattern[epnum[c]][p*4+3]);
          if (patterndispmode & 2)
          {
            if (!pattern[epnum[c]][p*4+1])
              memset(&textbuffer[8], '.', 2);
            if (!pattern[epnum[c]][p*4+2])
              memset(&textbuffer[10], '.', 3);
          }
        }
      }
      textbuffer[3] = 0;
      if (p%stepsize)
      {
        printtext(pattleft + c * 15, 7 + d, CNORMAL, textbuffer);
      }
      else
      {
        printtext(pattleft + c * 15, 7 + d, CCOMMAND, textbuffer);
      }
      if (color == CNORMAL)
        color2 = CCOMMAND;
      else
        color2 = color;
      printtext(pattleft + 4  + c * 15, 7 + d, color2, &textbuffer[4]);
      printtext(pattleft + 8  + c * 15, 7 + d, color,  &textbuffer[8]);
      printtext(pattleft + 10 + c * 15, 7 + d, color2, &textbuffer[10]);
      printtext(pattleft + 11 + c * 15, 7 + d, color,  &textbuffer[11]);
      if (c == epmarkchn)
      {
        if (epmarkstart <= epmarkend)
        {
          if ((p >= epmarkstart) && (p <= epmarkend))
            printbg(pattleft + c * 15 + 4, 7 + d, 1, 9);
        }
        else
        {
          if ((p <= epmarkstart) && (p >= epmarkend))
            printbg(pattleft + c * 15 + 4, 7 + d, 1, 9);
        }
      }
      if ((p == eppos) && (editmode == EDIT_PATTERN) && (epchn == c))
      {
        switch(epcolumn)
        {
          case 0:
          if (!eamode) printbg(pattleft + c * 15 + 4, 7 + d, cc, 3);
          break;

          default:
          if (!eamode) printbg(pattleft + c * 15 + 7 + epcolumn, 7 + d, cc, 1);
          break;
        }
      }
    }
  }

  sprintf(textbuffer, "CHN ORDERLIST (SUBTUNE %02X, POS %02X)", esnum, eseditpos);
  printtext(0, consoleheight - MAX_CHN - 1, CTITLE, textbuffer);
  for (c = 0; c < MAX_CHN; c++)
  {
    sprintf(textbuffer, " %d ", c+1);
    printtext(0, consoleheight - MAX_CHN + c, 15, textbuffer);
    for (d = 0; d < visibleorderlist; d++)
    {
      int p = esview+d;
      color = CNORMAL;

      if (p == espos[c]) color = CEDIT;
      if ((esend[c]) && (p == esend[c])) color = CEDIT;

      if (isplaying())
      {
        // See @ENDPOSFIX
        int chnpos = chn[c].songptr;
        if (lastsonginit == PLAY_POS && chnpos == espos[c])
          chnpos = esend[c];
        else
        {
          chnpos--;
          if (chnpos < 0) chnpos = 0;
        }
        if ((p == chnpos) && (chn[c].advance)) color = CPLAYING;
      }

      if ((p < 0) || (p > (songlen[esnum][c]+1)) || (p > MAX_SONGLEN+1))
      {
        sprintf(textbuffer, "   ");
      }
      else
      {
        if (songorder[esnum][c][p] < LOOPSONG)
        {
          if ((songorder[esnum][c][p] < REPEAT) || (p >= songlen[esnum][c]))
          {
            sprintf(textbuffer, "%02X ", songorder[esnum][c][p]);
            if ((p >= songlen[esnum][c]) && (color == CNORMAL)) color = CCOMMAND;
          }
          else
          {
            if (songorder[esnum][c][p] >= TRANSUP)
            {
              sprintf(textbuffer, "+%01X ", songorder[esnum][c][p]&0xf);
              if (color == CNORMAL) color = CCOMMAND;
            }
            else
            {
              if (songorder[esnum][c][p] >= TRANSDOWN)
              {
                sprintf(textbuffer, "-%01X ", 16-(songorder[esnum][c][p] & 0x0f));
                if (color == CNORMAL) color = CCOMMAND;
              }
              else
              {
                sprintf(textbuffer, "R%01X ", (songorder[esnum][c][p]+1) & 0x0f);
                if (color == CNORMAL) color = CCOMMAND;
              }
            }
          }
        }
        if (songorder[esnum][c][p] == LOOPSONG)
        {
          sprintf(textbuffer, "RST");
          if (color == CNORMAL) color = CCOMMAND;
        }
      }
      printtext(4 + d * 3, consoleheight - MAX_CHN + c, color, textbuffer);
      if (c == esmarkchn)
      {
        if (esmarkstart <= esmarkend)
        {
          if ((p >= esmarkstart) && (p <= esmarkend))
          {
            if (p != esmarkend)
              printbg(4 + d * 3, consoleheight - MAX_CHN + c, 1, 3);
            else
              printbg(4 + d * 3, consoleheight - MAX_CHN + c, 1, 2);
          }
        }
        else
        {
          if ((p <= esmarkstart) && (p >= esmarkend))
          {
            if (p != esmarkstart)
              printbg(4 + d * 3, consoleheight - MAX_CHN + c, 1, 3);
            else
              printbg(4 + d * 3, consoleheight - MAX_CHN + c, 1, 2);
          }
        }
      }
      if ((p == eseditpos) && (editmode == EDIT_ORDERLIST) && (eschn == c))
      {
        if (!eamode) printbg(4 + d * 3 + escolumn, consoleheight - MAX_CHN + c, cc, 1);
      }
    }
  }

  if (compact)
  {
    sprintf(textbuffer, "%02X:%-16s", einum, instr[einum].name);
    printtext(instrleft, instrtop, CTITLE, textbuffer);

    sprintf(textbuffer, "A/D   %02X", instr[einum].ad);
    if (eipos == 0) color = CEDIT; else color = CNORMAL;
    printtext(instrleft, instrtop + 1, color, textbuffer);

    sprintf(textbuffer, "S/R   %02X", instr[einum].sr);
    if (eipos == 1) color = CEDIT; else color = CNORMAL;
    printtext(instrleft, instrtop + 2, color, textbuffer);

    sprintf(textbuffer, "WAVE  %02X", instr[einum].ptr[WTBL]);
    if (eipos == 2) color = CEDIT; else color = CNORMAL;
    printtext(instrleft, instrtop + 3, color, textbuffer);

    sprintf(textbuffer, "PULSE %02X", instr[einum].ptr[PTBL]);
    if (eipos == 3) color = CEDIT; else color = CNORMAL;
    printtext(instrleft, instrtop + 4, color, textbuffer);

    sprintf(textbuffer, "FILTR %02X", instr[einum].ptr[FTBL]);
    if (eipos == 4) color = CEDIT; else color = CNORMAL;
    printtext(instrleft, instrtop + 5, color, textbuffer);

    sprintf(textbuffer, "VP    %02X", instr[einum].ptr[STBL]);
    if (eipos == 5) color = CEDIT; else color = CNORMAL;
    printtext(instrleft + 10, instrtop + 1, color, textbuffer);

    sprintf(textbuffer, "VD    %02X", instr[einum].vibdelay);
    if (eipos == 6) color = CEDIT; else color = CNORMAL;
    printtext(instrleft + 10, instrtop + 2, color, textbuffer);

    sprintf(textbuffer, "HR/GT %02X", instr[einum].gatetimer);
    if (eipos == 7) color = CEDIT; else color = CNORMAL;
    printtext(instrleft + 10, instrtop + 3, color, textbuffer);

    sprintf(textbuffer, "FFW   %02X", instr[einum].firstwave);
    if (eipos == 8) color = CEDIT; else color = CNORMAL;
    printtext(instrleft + 10, instrtop + 4, color, textbuffer);
  }
  else
  {
    sprintf(textbuffer, "INSTRUMENT NUM. %02X  %-16s", einum, instr[einum].name);
    printtext(instrleft, instrtop, CTITLE, textbuffer);

    sprintf(textbuffer, "Attack/Decay    %02X", instr[einum].ad);
    if (eipos == 0) color = CEDIT; else color = CNORMAL;
    printtext(instrleft, instrtop + 1, color, textbuffer);

    sprintf(textbuffer, "Sustain/Release %02X", instr[einum].sr);
    if (eipos == 1) color = CEDIT; else color = CNORMAL;
    printtext(instrleft, instrtop + 2, color, textbuffer);

    sprintf(textbuffer, "Wavetable Pos   %02X", instr[einum].ptr[WTBL]);
    if (eipos == 2) color = CEDIT; else color = CNORMAL;
    printtext(instrleft, instrtop + 3, color, textbuffer);

    sprintf(textbuffer, "Pulsetable Pos  %02X", instr[einum].ptr[PTBL]);
    if (eipos == 3) color = CEDIT; else color = CNORMAL;
    printtext(instrleft, instrtop + 4, color, textbuffer);

    sprintf(textbuffer, "Filtertable Pos %02X", instr[einum].ptr[FTBL]);
    if (eipos == 4) color = CEDIT; else color = CNORMAL;
    printtext(instrleft, instrtop + 5, color, textbuffer);

    sprintf(textbuffer, "Vibrato Param   %02X", instr[einum].ptr[STBL]);
    if (eipos == 5) color = CEDIT; else color = CNORMAL;
    printtext(instrleft + 20, instrtop + 1, color, textbuffer);

    sprintf(textbuffer, "Vibrato Delay   %02X", instr[einum].vibdelay);
    if (eipos == 6) color = CEDIT; else color = CNORMAL;
    printtext(instrleft + 20, instrtop + 2, color, textbuffer);

    sprintf(textbuffer, "HR/Gate Timer   %02X", instr[einum].gatetimer);
    if (eipos == 7) color = CEDIT; else color = CNORMAL;
    printtext(instrleft + 20, instrtop + 3, color, textbuffer);

    sprintf(textbuffer, "1stFrame Wave   %02X", instr[einum].firstwave);
    if (eipos == 8) color = CEDIT; else color = CNORMAL;
    printtext(instrleft + 20, instrtop + 4, color, textbuffer);
  }

  if (editmode == EDIT_INSTRUMENT)
  {
    if (eipos < 9)
    {
      if (!eamode) printbg(instrleft + (instrlabelw + 4) * (eipos / 5) + instrlabelw + eicolumn, (eipos % 5) + instrtop + 1, cc, 1);
    }
    else
    {
      if (!eamode) printbg(instrleft + (compact ? 3 : instrlabelw + 4) + strlen(instr[einum].name), instrtop, cc, 1);
    }
  }

  if (compact)
  {
    sprintf(textbuffer, "WAVE TBL  PULSETBL");
    printtext(instrleft, instrtop + 7, CTITLE, textbuffer);
    sprintf(textbuffer, "FILTRTBL  SPEEDTBL");
    printtext(instrleft, instrtop + visibletablerows + 9, CTITLE, textbuffer);
  }
  else
  {
    sprintf(textbuffer, "WAVE TBL  PULSETBL  FILTRTBL  SPEEDTBL");
    printtext(instrleft, instrtop + 7, CTITLE, textbuffer);
  }

  for (c = 0; c < MAX_TABLES; c++)
  {
    if (compact)
    {
      tx = instrleft + 10 * (c % 2);
      if (c <= 1) ty = instrtop + 7;
      else        ty = instrtop + visibletablerows + 9;
    }
    else
    {
      tx = instrleft + 10 * c;
      ty = 13;
    }

    for (d = 0; d < visibletablerows; d++)
    {
      int p = etview[c]+d;

      color = CNORMAL;
      switch (c)
      {
        case WTBL:
        if (ltable[c][p] >= WAVECMD) color = CCOMMAND;
        break;

        case PTBL:
        if (ltable[c][p] >= 0x80) color = CCOMMAND;
        break;

        case FTBL:
        if ((ltable[c][p] >= 0x80) || ((!ltable[c][p]) && (rtable[c][p]))) color = CCOMMAND;
        break;
      }
      if ((p == etpos) && (etnum == c)) color = CEDIT;
      sprintf(textbuffer, "%02X:%02X %02X", p+1, ltable[c][p], rtable[c][p]);
      printtext(tx, ty + d + 1, color, textbuffer);

      if (etmarknum == c)
      {
        if (etmarkstart <= etmarkend)
        {
          if ((p >= etmarkstart) && (p <= etmarkend))
            printbg(tx + 3, ty + d + 1, 1, 5);
        }
        else
        {
          if ((p <= etmarkstart) && (p >= etmarkend))
            printbg(tx + 3, ty + d + 1, 1, 5);
        }
      }
    }
  }

  if (editmode == EDIT_TABLES)
  {
    if (!eamode) printbg(tablesleft[etnum] + 3 + (etcolumn & 1) + (etcolumn / 2) * 3,
                         tablestop[etnum] + etpos - etview[etnum], cc, 1);
  }

  printtext(pattleft, 2, CTITLE, "NAME   ");
  sprintf(textbuffer, "%-32s", songname);
  printtext(pattleft + 7, 2, CEDIT, textbuffer);

  printtext(pattleft, 3, CTITLE, "AUTHOR ");
  sprintf(textbuffer, "%-32s", authorname);
  printtext(pattleft + 7, 3, CEDIT, textbuffer);

  printtext(pattleft, 4, CTITLE, "COPYR. ");
  sprintf(textbuffer, "%-32s", copyrightname);
  printtext(pattleft + 7, 4, CEDIT, textbuffer);

  if ((editmode == EDIT_NAMES) && (!eamode))
  {
    switch(enpos)
    {
      case 0:
      printbg(pattleft + 7 + strlen(songname), 2, cc, 1);
      break;
      case 1:
      printbg(pattleft + 7 + strlen(authorname), 3, cc, 1);
      break;
      case 2:
      printbg(pattleft + 7 + strlen(copyrightname), 4, cc, 1);
      break;
    }
  }

  sprintf(textbuffer, "ADD   %02d", autoadvance);
  printtext(compact ? instrleft : instrleft + 5, 2, CTITLE, textbuffer);

  sprintf(textbuffer, "OCTAVE %d", epoctave);
  printtext(compact ? instrleft + 10 : instrleft + 25, 2, CTITLE, textbuffer);

  printtext(compact ? instrleft : instrleft + 5, 3, color, recordmode ? "EDITMODE" : "JAM MODE");

  printtext(consolewidth - 7, consoleheight - MAX_CHN - 1, CTITLE, isplaying() ? "PLAYING" : "STOPPED");

  if (multiplier)
  {
    if (!ntsc)
      sprintf(textbuffer, " %02d%c%02d ", timemin, timechar[timeframe/(25*multiplier) & 1], timesec);
    else
      sprintf(textbuffer, " %02d%c%02d ", timemin, timechar[timeframe/(30*multiplier) & 1], timesec);
  }
  else
  {
    if (!ntsc)
      sprintf(textbuffer, " %02d%c%02d ", timemin, timechar[(timeframe/13) & 1], timesec);
    else
      sprintf(textbuffer, " %02d%c%02d ", timemin, timechar[(timeframe/15) & 1], timesec);
  }

  printtext(compact ? instrleft + 10 : instrleft + 25, 3, CEDIT, textbuffer);

  for (c = 0; c < MAX_CHN; c++)
  {
    int chnpos = chn[c].songptr;
    int chnrow = chn[c].pattptr/4;
    // See @ENDPOSFIX
    if (lastsonginit == PLAY_POS && chnpos == espos[c])
      chnpos = esend[c];
    else
    {
      chnpos--;
      if (chnpos < 0) chnpos = 0;
    }
    if (chnrow > pattlen[chn[c].pattnum]) chnrow = pattlen[chn[c].pattnum];

    sprintf(textbuffer, (patterndispmode & 1) ? "%03X/%03X" : "%03d/%03d", chnpos, chnrow);
    printtext(consolewidth - 7, consoleheight - MAX_CHN + c, CEDIT, textbuffer);
  }
}


void resettime(void)
{
  timemin = 0;
  timesec = 0;
  timeframe = 0;
}

void incrementtime(void)
{
  {
    timeframe++;
    if (!ntsc)
    {
      if (((multiplier) && (timeframe >= PALFRAMERATE*multiplier))
          || ((!multiplier) && (timeframe >= PALFRAMERATE/2)))
      {
        timeframe = 0;
        timesec++;
      }
    }
    else
    {
      if (((multiplier) && (timeframe >= NTSCFRAMERATE*multiplier))
          || ((!multiplier) && (timeframe >= NTSCFRAMERATE/2)))
      {
        timeframe = 0;
        timesec++;
      }
    }
    if (timesec == 60)
    {
      timesec = 0;
      timemin++;
      timemin %= 60;
    }
  }
}

