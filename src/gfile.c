//
// GOATTRACKER v2 file selector
//

#define GFILE_C

#ifdef __WIN32__
#include <windows.h>
#endif

#include "goattrk2.h"

DIRENTRY direntry[MAX_DIRFILES];

void initpaths(void)
{
  int c;

  for (c = 0; c < MAX_DIRFILES; c++)
     direntry[c].name = NULL;

  memset(loadedsongfilename, 0, sizeof loadedsongfilename);
  memset(songfilename, 0, sizeof songfilename);
  memset(instrfilename, 0, sizeof instrfilename);
  memset(songpath, 0, sizeof songpath);
  memset(instrpath, 0, sizeof instrpath);
  memset(packedpath, 0, sizeof packedpath);
  strcpy(songfilter, "*.sng");
  strcpy(instrfilter, "*.ins");

  getcwd(songpath, MAX_PATHNAME);
  strcpy(instrpath, songpath);
  strcpy(packedpath, songpath);
}

int fileselector(char *name, char *path, char *filter, char *title, int filemode)
{
  int c, d, scrrep;
  int color;
  int files;
  int filepos = 0;
  int fileview = 0;
  int lastclick = 0;
  int lastfile = 0;
  int lowest;
  int exitfilesel;

  DIR *dir;
  struct dirent *de;
  struct stat st;
  #ifdef __WIN32__
  char drivestr[] = "A:\\";
  char driveexists[26];
  #endif
  char cmpbuf[MAX_PATHNAME];
  char tempname[MAX_PATHNAME];

  // Set initial path (if any)
  if (strlen(path)) chdir(path);

  // Scan for all existing drives
  #ifdef __WIN32__
  for (c = 0; c < 26; c++)
  {
    drivestr[0] = 'A'+c;
    if (GetDriveType(drivestr) > 1) driveexists[c] = 1;
    else driveexists[c] = 0;
  }
  #endif

  // Read new directory
  NEWPATH:
  getcwd(path, MAX_PATHNAME);
  files = 0;
  // Deallocate old names
  for (c = 0; c < MAX_DIRFILES; c++)
  {
    if (direntry[c].name)
    {
      free(direntry[c].name);
      direntry[c].name = NULL;
    }
  }
  #ifdef __WIN32__
  // Create drive letters
  for (c = 0; c < 26; c++)
  {
    if (driveexists[c])
    {
      drivestr[0] = 'A'+c;
      direntry[files].name = strdup(drivestr);
      direntry[files].attribute = 2;
      files++;
    }
  }
  #endif

  // Process directory
  #ifdef __amigaos__
  dir = opendir("");
  #else
  dir = opendir(".");
  #endif
  if (dir)
  {
    char *filtptr = strstr(filter, "*");
    if (!filtptr) filtptr = filter;
    else filtptr++;
    for (c = 0; c < strlen(filter); c++)
      filter[c] = tolower(filter[c]);

    while ((de = readdir(dir)))
    {
      if ((files < MAX_DIRFILES) && (strlen(de->d_name) < MAX_FILENAME))
      {
        direntry[files].name = strdup(de->d_name);
        direntry[files].attribute = 0;
        stat(de->d_name, &st);
        if (st.st_mode & S_IFDIR)
        {
          direntry[files].attribute = 1;
          files++;
        }
        else
        {
          int c;
          // If a file, must match filter
          strcpy(cmpbuf, de->d_name);
          if ((!strcmp(filtptr, "*")) || (!strcmp(filtptr, ".*")))
            files++;
          else
          {
            for (c = 0; c < strlen(cmpbuf); c++)
              cmpbuf[c] = tolower(cmpbuf[c]);
            if (strstr(cmpbuf, filtptr))
              files++;
            else
            {
              free(direntry[files].name);
              direntry[files].name = NULL;
            }
          }
        }
      }
    }
    closedir(dir);
  }
  // Sort the filelist in a most horrible fashion
  for (c = 0; c < files; c++)
  {
    lowest = c;
    for (d = c+1; d < files; d++)
    {
      if (direntry[d].attribute < direntry[lowest].attribute)
      {
        lowest = d;
      }
      else
      {
        if (direntry[d].attribute == direntry[lowest].attribute)
        {
          if (cmpname(direntry[d].name, direntry[lowest].name) < 0)
          {
            lowest = d;
          }
        }
      }
    }
    if (lowest != c)
    {
      DIRENTRY swaptemp = direntry[c];
      direntry[c] = direntry[lowest];
      direntry[lowest] = swaptemp;
    }
  }

  // Search for the current filename
  fileview = 0;
  filepos = 0;
  for (c = 0; c < files; c++)
  {
    if ((!direntry[c].attribute) && (!cmpname(name, direntry[c].name)))
    {
      filepos = c;
    }
  }

  exitfilesel = -1;
  while (exitfilesel < 0)
  {
    int cc = cursorcolortable[cursorflash];
    if (cursorflashdelay >= 6)
    {
      cursorflashdelay %= 6;
      cursorflash++;
      cursorflash &= 3;
    }
    fliptoscreen();
    getkey();
    if ((rawkey) || (key))
      if (!hidemouse && rawkey != KEY_ALT) hidemouse = hidemousenow = true;
    if (lastclick) lastclick--;

    if (win_quitted)
    {
      exitprogram = 1;
      for (c = 0; c < MAX_DIRFILES; c++)
      {
        if (direntry[c].name)
        {
          free(direntry[c].name);
          direntry[c].name = NULL;
        }
      }
      return 0;
    }

    if (mouseb)
    {
      // Cancel (click outside)
      if (    (mousey < fileseltop - 1)
           || (mousey > fileseltop + FILESEL_HEIGHT)
           || (mousex < fileselleft - 1)
           || (mousex > fileselleft + FILESEL_WIDTH) )
      {
        if ((!prevmouseb) && (lastclick)) exitfilesel = 0;
      }

      // Select path, name, filter
      else if (    (mousey >= fileseltop + FILESEL_HEIGHT - 3)
                && (mousey <= fileseltop + FILESEL_HEIGHT - 1)
                && (mousex >= fileselleft + 8)
                && (mousex <= fileselleft + FILESEL_WIDTH - 1) )
      {
        filemode = mousey - (fileseltop + FILESEL_HEIGHT - 3) + 1;
        if ((filemode == 3) && (!prevmouseb) && (lastclick)) goto ENTERFILE;
      }

      // Select file from list
      else if (    (mousey >= fileseltop)
                && (mousey <= fileseltop + FILESEL_HEIGHT - 4)
                && (mousex >= fileselleft)
                && (mousex <= fileselleft + FILESEL_WIDTH - 1) )
      {
        filemode = 0;
        filepos = mousey - fileseltop + fileview - 1;
        if (filepos < 0) filepos = 0;
        if (filepos > files-1) filepos = files - 1;

        if (!direntry[filepos].attribute)
          strcpy(name, direntry[filepos].name);

        if ((!prevmouseb) && (lastclick) && (lastfile == filepos)) goto ENTERFILE;
      }
    }

    if (!filemode)
    {
      if (((key >= '0') && (key <= '0')) || ((key >= 'a') && (key <= 'z')) || ((key >= 'A') && (key <= 'Z')))
      {
        char k = tolower(key);
        int oldfilepos = filepos;

        for (filepos = oldfilepos + 1; filepos < files; filepos++)
          if (tolower(direntry[filepos].name[0]) == k) break;
        if (filepos >= files)
        {
          for (filepos = 0; filepos < oldfilepos; filepos++)
             if (tolower(direntry[filepos].name[0]) == k) break;
        }

        if (!direntry[filepos].attribute) strcpy(name, direntry[filepos].name);
      }
    }

    switch(rawkey)
    {
      case KEY_ESC:
      exitfilesel = 0;
      break;

      case KEY_BACKSPACE:
      if (!filemode)
      {
      #ifdef __amigaos__
        chdir("/");
      #else
        chdir("..");
      #endif
        goto NEWPATH;
      }
      break;

      case KEY_HOME:
      if (!filemode)
      {
        filepos = 0;
        if (!direntry[filepos].attribute) strcpy(name, direntry[filepos].name);
      }
      break;

      case KEY_END:
      if (!filemode)
      {
        filepos = files-1;
        if (!direntry[filepos].attribute) strcpy(name, direntry[filepos].name);
      }
      break;

      case KEY_PGUP:
      for (scrrep = PGUPDNREPEAT; scrrep; scrrep--)
      {
        if ((!filemode) && (filepos > 0))
        {
          filepos--;
          if (!direntry[filepos].attribute) strcpy(name, direntry[filepos].name);
        }
      }
      break;

      case KEY_UP:
      if ((!filemode) && (filepos > 0))
      {
        filepos--;
        if (!direntry[filepos].attribute) strcpy(name, direntry[filepos].name);
      }
      break;

      case KEY_PGDN:
      for (scrrep = PGUPDNREPEAT; scrrep; scrrep--)
      {
        if ((!filemode) && (filepos < files-1))
        {
          filepos++;
          if (!direntry[filepos].attribute) strcpy(name, direntry[filepos].name);
        }
      }
      break;

      case KEY_DOWN:
      if ((!filemode) && (filepos < files-1))
      {
        filepos++;
        if (!direntry[filepos].attribute) strcpy(name, direntry[filepos].name);
      }
      break;

      case KEY_TAB:
      if (!shiftpressed)
      {
        filemode++;
        if (filemode > 3) filemode = 0;
      }
      else
      {
        filemode--;
        if (filemode < 0) filemode = 3;
      }
      break;

      case KEY_ENTER:
      ENTERFILE:
      switch(filemode)
      {
        case 0:
        switch (direntry[filepos].attribute)
        {
          case 0:
          strcpy(name, direntry[filepos].name);
          exitfilesel = 1;
          break;

          case 1:
          chdir(direntry[filepos].name);
          goto NEWPATH;

          case 2:
          strcpy(tempname, direntry[filepos].name);
          if (strlen(tempname))
          {
            if (tempname[strlen(tempname)-1] != '\\')
              strcat(tempname, "\\");
          }
          chdir(tempname);
          goto NEWPATH;
        }
        break;

        case 1:
        chdir(path);
        case 2:
        filemode = 0;
        goto NEWPATH;

        case 3:
        exitfilesel = 1;
        break;
      }
      break;
    }

    switch(filemode)
    {
      case 1:
      editstring(path, MAX_PATHNAME);
      break;

      case 2:
      editstring(filter, MAX_FILENAME);
      break;

      case 3:
      editstring(name, MAX_FILENAME);
      break;
    }

    // Validate filelist view
    if (filepos < fileview) fileview = filepos;
    if (filepos - fileview >= FILESEL_HEIGHT - 5) fileview = filepos - (FILESEL_HEIGHT - 5) + 1;

    // Refresh fileselector display
    if (isplaying()) printstatus();
    for (c = 0; c < FILESEL_HEIGHT + 2; c++)
    {
      printblank(fileselleft - 1, fileseltop - 1 + c, FILESEL_WIDTH + 2);
    }
    drawbox(fileselleft - 1, fileseltop - 1, 15, FILESEL_WIDTH + 2, FILESEL_HEIGHT + 2);
    printblankc(fileselleft, fileseltop, 15+16, FILESEL_WIDTH);
    printtext(fileselleft, fileseltop, 15+16, title);

    for (c = 0; c < FILESEL_HEIGHT - 5; c++)
    {
      color = CNORMAL;
      if ((fileview+c) == filepos) color = CEDIT;

      if ((fileview+c >= 0) && (fileview+c < files))
      {
        sprintf(textbuffer, "%s", direntry[fileview+c].name);
        truncateel(textbuffer, FILESEL_WIDTH - 6);

        switch (direntry[fileview+c].attribute)
        {
          case 0:
          printtext(fileselleft + FILESEL_WIDTH - 6, fileseltop + 1 + c, color, "      ");
          break;

          case 1:
          printtext(fileselleft + FILESEL_WIDTH - 6, fileseltop + 1 + c, color, " <DIR>");
          break;

          case 2:
          printtext(fileselleft + FILESEL_WIDTH - 6, fileseltop + 1 + c, color, " <DRV>");
          break;
        }
      }
      else
      {
        sprintf(textbuffer, "%*s", FILESEL_WIDTH, "");
      }

      printtext(fileselleft, fileseltop + 1 + c, color, textbuffer);
      if ((!filemode) && ((fileview+c) == filepos)) printbg(fileselleft, fileseltop + 1 + c, cc, FILESEL_WIDTH);
    }

    printtext(fileselleft, fileseltop + FILESEL_HEIGHT - 3, 15, "PATH:   ");
    sprintf(textbuffer, "%s", (strlen(path) < FILESEL_WIDTH - 9) ? path : path + strlen(path) - (FILESEL_WIDTH - 9));
    textbuffer[MAX_FILENAME] = 0;
    color = CNORMAL;
    if (filemode == 1) color = CEDIT;
    printtext(fileselleft + 8, fileseltop + FILESEL_HEIGHT - 3, color, textbuffer);
    if (filemode == 1) printbg(fileselleft + 8 + strlen(textbuffer), fileseltop + FILESEL_HEIGHT - 3, cc, 1);

    printtext(fileselleft, fileseltop + FILESEL_HEIGHT - 2, 15, "FILTER: ");
    sprintf(textbuffer, "%s", (strlen(filter) < FILESEL_WIDTH - 9) ? filter : filter + strlen(filter) - (FILESEL_WIDTH - 9));
    textbuffer[MAX_FILENAME] = 0;
    color = CNORMAL;
    if (filemode == 2) color = CEDIT;
    printtext(fileselleft + 8, fileseltop + FILESEL_HEIGHT - 2, color, textbuffer);
    if (filemode == 2) printbg(fileselleft + 8 + strlen(textbuffer), fileseltop + FILESEL_HEIGHT - 2, cc, 1);

    printtext(fileselleft, fileseltop + FILESEL_HEIGHT - 1, 15, "NAME:   ");
    sprintf(textbuffer, "%s", (strlen(name) < FILESEL_WIDTH - 9) ? name : name + strlen(name) - (FILESEL_WIDTH - 9));
    textbuffer[MAX_FILENAME] = 0;
    color = CNORMAL;
    if (filemode == 3) color = CEDIT;
    printtext(fileselleft + 8, fileseltop + FILESEL_HEIGHT - 1, color, textbuffer);
    if (filemode == 3) printbg(fileselleft + 8 + strlen(textbuffer), fileseltop + FILESEL_HEIGHT - 1, cc, 1);

    if (win_quitted) exitfilesel = 0;

    if ((mouseb) && (!prevmouseb))
    {
      lastclick = DOUBLECLICKDELAY;
      lastfile = filepos;
    }
  }

  // Deallocate all used names
  for (c = 0; c < MAX_DIRFILES; c++)
  {
    if (direntry[c].name)
    {
      free(direntry[c].name);
      direntry[c].name = NULL;
    }
  }

  // Restore screen & exit
  printmainscreen();
  return exitfilesel;
}

void editstring(char *buffer, int maxlength)
{
  int len = strlen(buffer);

  if (key && !ctrlpressed)
  {
    if ((key >= 32) && (key < 256))
    {
      if (len < maxlength-1)
      {
        buffer[len] = key;
        buffer[len+1] = 0;
      }
    }
    if ((key == 8) && (len > 0))
    {
      buffer[len-1] = 0;
    }
  }
}

int cmpname(char *string1, char *string2)
{
  for (;;)
  {
    unsigned char char1 = tolower(*string1++);
    unsigned char char2 = tolower(*string2++);
    if (char1 < char2) return -1;
    if (char1 > char2) return 1;
    if ((!char1) || (!char2)) return 0;
  }
}

void truncateel(char *buffer, int maxlength)
{
  int len = strlen(buffer);

  if (len <= maxlength) return;

  int a = maxlength / 2;
  int b = (maxlength - 1) / 2;
  int i;

  buffer[b] = CHAR_EL;

  for (i = 0; i < a; i++) buffer[b + 1 + i] = buffer[len - a + i];

  buffer[maxlength] = 0;
}
