//
// GOATTRACKER v2.77
//
// This program is free software; you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation; either version 2 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program; if not, write to the Free Software
// Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
//

#define GOATTRK2_C

#ifdef __WIN32__
#include <windows.h>
#endif

#include "goattrk2.h"
#include "bme.h"

int menu = 0;
int editmode = EDIT_PATTERN;
int recordmode = 1;
int hexnybble = -1;
int stepsize = 4;
int autoadvance = 0;
int defaultpatternlength = 64;
int cursorflash = 0;
int cursorcolortable[] = {1,2,7,2};
int exitprogram = 0;
int eacolumn = 0;
int eamode = 0;

unsigned keypreset = KEY_TRACKER;
unsigned playerversion = 0;
int fileformat = FORMAT_PRG;
int zeropageadr = 0xfc;
int playeradr = 0x1000;
unsigned sidmodel = 0;
unsigned multiplier = 1;
unsigned adparam = 0x0f00;
unsigned ntsc = 0;
unsigned patterndispmode = 0;
unsigned sidaddress = 0xd400;
unsigned finevibrato = 1;
unsigned optimizepulse = 1;
unsigned optimizerealtime = 1;
unsigned customclockrate = 0;
unsigned usefinevib = 0;
unsigned b = DEFAULTBUF;
unsigned mr = DEFAULTMIXRATE;
unsigned writer = 0;
unsigned hardsid = 0;
unsigned catweasel = 0;
unsigned interpolate = 0;
unsigned residdelay = 0;
unsigned hardsidbufinteractive = 20;
unsigned hardsidbufplayback = 400;
float basepitch = 0.0f;
float equaldivisionsperoctave = 12.0f;
int tuningcount = 0;
double tuning[96];
extern unsigned bigwindow;

unsigned forcecompact = 0;
unsigned scanlines = 0;
int consolewidthwin = 80;
int consoleheightwin = 50;
char custompalette[74];

int consolewidth = 80;
int consoleheight = 50;
bool compact;
int pattcolumns;
int visiblepattrows;
int visibleorderlist;
int visibletablerows;
int pattleft;
int instrleft;
int instrtop;
int instrlabelw;
int tablestop [MAX_TABLES];
int tablesleft[MAX_TABLES];
int toolbarleft;
int fileselleft;
int fileseltop;

char configbuf[MAX_PATHNAME];
char loadedsongfilename[MAX_FILENAME];
char songfilename[MAX_FILENAME];
char songfilter[MAX_FILENAME];
char songpath[MAX_PATHNAME];
char instrfilename[MAX_FILENAME];
char instrfilter[MAX_FILENAME];
char instrpath[MAX_PATHNAME];
char packedpath[MAX_PATHNAME];

extern char *notename[];
char *programname = "$VER: GoatTracker v2.77-L1.5";
char specialnotenames[186];
char scalatuningfilepath[MAX_PATHNAME];
char tuningname[64];

char textbuffer[MAX_PATHNAME];

unsigned char hexkeytbl[] = {'0', '1', '2', '3', '4', '5', '6', '7',
  '8', '9', 'a', 'b', 'c', 'd', 'e', 'f'};

extern unsigned char datafile[];

char* usage[] = {
    "Usage: goattrk2 [songname] [options]",
    "Options:",
    "-Axx Set ADSR parameter for hardrestart in hex. DEFAULT=0F00",
    "-Bxx Set sound buffer length in milliseconds DEFAULT=100",
    "-Cxx Use CatWeasel MK3 PCI SID (0 = off, 1 = on)",
    "-Dxx Pattern row display (0 = decimal, 1 = hex, 2 = decimal w/dots, 3 = hex w/dots)",
    "-Exx Set emulated SID model (0 = 6581 1 = 8580) DEFAULT=6581",
    "-Fxx Set custom SID clock cycles per second (0 = use PAL/NTSC default)",
    "-Gxx Set pitch of A-4 in Hz (0 = use default frequencytable, close to 440Hz)",
    "-Hxx Use HardSID (0 = off, 1 = HardSID ID0 2 = HardSID ID1 etc.)",
    "-Ixx Set reSID interpolation (0 = off, 1 = on, 2 = distortion, 3 = distortion & on) DEFAULT=off",
    "-Jxx Set special note names (2 chars for every note in an octave/cycle, e.g. C-DbD-EbE-F-GbG-AbA-BbB-)",
    "-Kxx Note-entry mode (0 = Protracker, 1 = DMC, 2 = Janko) DEFAULT=Protracker",
    "-Lxx SID memory location in hex. DEFAULT=D400",
    "-Mxx Set sound mixing rate DEFAULT=44100",
    "-Oxx Set pulseoptimization/skipping (0 = off, 1 = on) DEFAULT=on",
    "-Qxx Set equal divisions per octave (12 = default, 8.2019143 = Bohlen-Pierce)",
    "-Rxx Set realtime-effect optimization/skipping (0 = off, 1 = on) DEFAULT=on",
    "-Sxx Set speed multiplier (0 for 25Hz, 1 for 1x, 2 for 2x etc.)",
    "-Txx Set HardSID interactive mode sound buffer length in milliseconds DEFAULT=20, max.buffering=0",
    "-Uxx Set HardSID playback mode sound buffer length in milliseconds DEFAULT=400, max.buffering=0",
    "-Vxx Set finevibrato conversion (0 = off, 1 = on) DEFAULT=on",
    "-Xxx Set window type (0 = window, 1 = fullscreen, 2 = adaptive fullscreen) DEFAULT=window",
    "-Yxx Path to a Scala tuning file .scl",
    "-Zxx Set random reSID write delay in cycles (0 = off) DEFAULT=off",
    "-wxx Set window scale factor (1 = no scaling, 2 to 4 = 2 to 4 times bigger window) DEFAULT=1",
    "-axx Set console width (>= 70) DEFAULT=80",
    "-bxx Set console height (>= 35) DEFAULT=50",
    "-cxx Force compact layout (0 = no, 1 = yes) DEFAULT=0",
    "-sxx Render scanlines (0 = no, 1 = yes) DEFAULT=0",
    "-pxx Custom palette (0 = default palette) DEFAULT=0",
    "-N   Use NTSC timing",
    "-P   Use PAL timing (DEFAULT)",
    "-W   Write sound output to a file SIDAUDIO.RAW",
    "-?   Show this info again",
    "-??  Standalone online help window",
};

int usagelen = (sizeof usage / sizeof usage[0]);

int main(int argc, char **argv)
{
  char filename[MAX_PATHNAME];
  FILE *configfile;
  int c,d;

  programname += sizeof "$VER:";
  // Open datafile
  io_openlinkeddatafile(datafile);

  // Load configuration
  #ifdef __WIN32__
  GetModuleFileName(NULL, filename, MAX_PATHNAME);
  filename[strlen(filename)-3] = 'c';
  filename[strlen(filename)-2] = 'f';
  filename[strlen(filename)-1] = 'g';
  #elif __amigaos__
  strcpy(filename, "PROGDIR:goattrk2.cfg");
  #else
  strcpy(filename, getenv("HOME"));
  strcat(filename, "/.goattrk/goattrk2.cfg");
  #endif

  // CRUTIAL FIX: The original code here was
  //
  //    specialnotenames[0] = 0;
  //    scalatuningfilepath[0] = 0;
  //
  // which would set both as empty strings. Saving options as empty strings is problematic and can lead
  // to surprising bugs, because the configuration file is read line by line, so empty options will
  // be skipped, which will cause an offset in loading and thus saving (!) the options.

  specialnotenames[0] = '0';
  specialnotenames[1] = '\0';
  scalatuningfilepath[0] = '0';
  scalatuningfilepath[1] = '\0';

  custompalette[0] = '0';
  custompalette[1] = '\0';

  configfile = fopen(filename, "rt");
  if (configfile)
  {
    getparam(configfile, &b);
    getparam(configfile, &mr);
    getparam(configfile, &hardsid);
    getparam(configfile, &sidmodel);
    getparam(configfile, &ntsc);
    getparam(configfile, (unsigned *)&fileformat);
    getparam(configfile, (unsigned *)&playeradr);
    getparam(configfile, (unsigned *)&zeropageadr);
    getparam(configfile, &playerversion);
    getparam(configfile, &keypreset);
    getparam(configfile, (unsigned *)&stepsize);
    getparam(configfile, &multiplier);
    getparam(configfile, &catweasel);
    getparam(configfile, &adparam);
    getparam(configfile, &interpolate);
    getparam(configfile, &patterndispmode);
    getparam(configfile, &sidaddress);
    getparam(configfile, &finevibrato);
    getparam(configfile, &optimizepulse);
    getparam(configfile, &optimizerealtime);
    getparam(configfile, &residdelay);
    getparam(configfile, &customclockrate);
    getparam(configfile, &hardsidbufinteractive);
    getparam(configfile, &hardsidbufplayback);
    getfloatparam(configfile, &filterparams.distortionrate);
    getfloatparam(configfile, &filterparams.distortionpoint);
    getfloatparam(configfile, &filterparams.distortioncfthreshold);
    getfloatparam(configfile, &filterparams.type3baseresistance);
    getfloatparam(configfile, &filterparams.type3offset);
    getfloatparam(configfile, &filterparams.type3steepness);
    getfloatparam(configfile, &filterparams.type3minimumfetresistance);
    getfloatparam(configfile, &filterparams.type4k);
    getfloatparam(configfile, &filterparams.type4b);
    getfloatparam(configfile, &filterparams.voicenonlinearity);
    getparam(configfile, (unsigned*)&win_fullscreen);
    getparam(configfile, &bigwindow);
    getfloatparam(configfile, &basepitch);
    getfloatparam(configfile, &equaldivisionsperoctave);
    getstringparam(configfile, specialnotenames);
    getstringparam(configfile, scalatuningfilepath);
    getparam(configfile, (unsigned *)&consolewidthwin);
    getparam(configfile, (unsigned *)&consoleheightwin);
    getparam(configfile, &forcecompact);
    getparam(configfile, &scanlines);
    getstringparam(configfile, custompalette);
    fclose(configfile);
  }

  // Init pathnames
  initpaths();

  // Scan command line
  for (c = 1; c < argc; c++)
  {
    #ifdef __WIN32__
    if ((argv[c][0] == '-') || (argv[c][0] == '/'))
    #else
    if (argv[c][0] == '-')
    #endif
    {
      int y;
      switch (argv[c][1]) //switch (toupper(argv[c][1]))
      {
        case '-':
        if (strcmp(argv[c], "--help"))
            break;
        case '?':
        if(argv[c][2]=='?')
        {
          if (!initscreen())
            return EXIT_FAILURE;
          onlinehelp(1,0);
          return EXIT_SUCCESS;
        }
#ifdef __WIN32__
        if (!initscreen())
          return EXIT_FAILURE;
        for (y = 0; y < usagelen; ++y)
          printtext(0,y,15,usage[y]);
        waitkeynoupdate();
#else
        for (y = 0; y < usagelen; ++y)
          printf("%s\n", usage[y]);
#endif
        return EXIT_SUCCESS;
        
        case 'Z':
        sscanf(&argv[c][2], "%u", &residdelay);
        break;

        case 'A':
        sscanf(&argv[c][2], "%x", &adparam);
        break;

        case 'S':
        sscanf(&argv[c][2], "%u", &multiplier);
        break;

        case 'B':
        sscanf(&argv[c][2], "%u", &b);
        break;

        case 'D':
        sscanf(&argv[c][2], "%u", &patterndispmode);
        break;

        case 'E':
        sscanf(&argv[c][2], "%u", &sidmodel);
        break;

        case 'I':
        sscanf(&argv[c][2], "%u", &interpolate);
        break;

        case 'K':
        sscanf(&argv[c][2], "%u", &keypreset);
        break;

        case 'L':
        sscanf(&argv[c][2], "%x", &sidaddress);
        break;

        case 'N':
        ntsc = 1;
        customclockrate = 0;
        break;

        case 'P':
        ntsc = 0;
        customclockrate = 0;
        break;

        case 'F':
        sscanf(&argv[c][2], "%u", &customclockrate);
        break;

        case 'M':
        sscanf(&argv[c][2], "%u", &mr);
        break;

        case 'O':
        sscanf(&argv[c][2], "%u", &optimizepulse);
        break;

        case 'R':
        sscanf(&argv[c][2], "%u", &optimizerealtime);
        break;

        case 'H':
        sscanf(&argv[c][2], "%u", &hardsid);
        break;

        case 'V':
        sscanf(&argv[c][2], "%u", &finevibrato);
        break;

        case 'T':
        sscanf(&argv[c][2], "%u", &hardsidbufinteractive);
        break;

        case 'U':
        sscanf(&argv[c][2], "%u", &hardsidbufplayback);
        break;

        case 'W':
        writer = 1;
        break;

        case 'X':
        sscanf(&argv[c][2], "%u", &win_fullscreen);
        break;

        case 'C':
        sscanf(&argv[c][2], "%u", &catweasel);
        break;

        case 'G':
        sscanf(&argv[c][2], "%f", &basepitch);
        break;
 
        case 'Q':
        sscanf(&argv[c][2], "%f", &equaldivisionsperoctave);
        break;
 
        case 'J':
        sscanf(&argv[c][2], "%s", specialnotenames);
        break;
  
        case 'Y':
        sscanf(&argv[c][2], "%s", scalatuningfilepath);
        break;
  
        case 'w':
        sscanf(&argv[c][2], "%u", &bigwindow);
        break;

        case 'a':
        sscanf(&argv[c][2], "%u", &consolewidthwin);
        break;

        case 'b':
        sscanf(&argv[c][2], "%u", &consoleheightwin);
        break;

        case 'c':
        sscanf(&argv[c][2], "%u", &forcecompact);
        break;

        case 's':
        sscanf(&argv[c][2], "%u", &scanlines);
        break;

        case 'p':
        sscanf(&argv[c][2], "%s", custompalette);
        break;
      }
    }
    else
    {
      char startpath[MAX_PATHNAME];

      strcpy(songfilename, argv[c]);
      for (d = strlen(argv[c])-1; d >= 0; d--)
      {
        if ((argv[c][d] == '/') || (argv[c][d] == '\\'))
        {
          strcpy(startpath, argv[c]);
          startpath[d+1] = 0;
          if (chdir(startpath) == -1) {
            printf("Invalid starting directory: %s\n", startpath);
            return EXIT_FAILURE;
          }
          initpaths();
          strcpy(songfilename, &argv[c][d+1]);
          break;
        }
      }
    }
  }

  // Validate parameters
  sidmodel &= 1;
  adparam &= 0xffff;
  zeropageadr &= 0xff;
  playeradr &= 0xff00;
  sidaddress &= 0xffff;
  if (!stepsize) stepsize = 4;
  if (multiplier > 16) multiplier = 16;
  if (keypreset > 2) keypreset = 0;
  if ((finevibrato == 1) && (multiplier < 2)) usefinevib = 1;
  if (finevibrato > 1) usefinevib = 1;
  if (optimizepulse > 1) optimizepulse = 1;
  if (optimizerealtime > 1) optimizerealtime = 1;
  if (residdelay > 63) residdelay = 63;
  if (customclockrate < 100) customclockrate = 0;
  if (bigwindow < 1) bigwindow = 1;
  if (bigwindow > 4) bigwindow = 4;
  if (consolewidthwin < 70) consolewidthwin = 70;
  if (consoleheightwin < 35) consoleheightwin = 35;

  // Read Scala tuning file
  if (scalatuningfilepath[0] != '0' && scalatuningfilepath[1] != '\0')
  {
    readscalatuningfile();
  }

  // Calculate frequencytable if necessary
  if (basepitch < 0.0f)
    basepitch = 0.0f;
  if (basepitch > 0.0f)
    calculatefreqtable();

  // Set special note names
  if (specialnotenames[1] != '\0')
  {
    setspecialnotenames();
  }

  // Set screenmode
  if (!initscreen())
    return EXIT_FAILURE;

  // Calculate UI measurements
  pattcolumns = 15 * MAX_CHN + 1;

  compact = forcecompact || (consolewidth <= pattcolumns + 38);

  if (compact)
  {
    pattleft         = (consolewidth - pattcolumns - 19) / 2;
    visibletablerows = (consoleheight - MAX_CHN - 17) / 2;
    instrtop         = consoleheight - MAX_CHN - 2 * visibletablerows - 12;
    instrlabelw      = 6;
  }
  else
  {
    pattleft         = (consolewidth - pattcolumns - 38) / 2;
    visibletablerows = consoleheight - MAX_CHN - 16;
    instrtop         = 6;
    instrlabelw      = 16;
  }

  instrleft        = pattleft + pattcolumns;
  visiblepattrows  = consoleheight - (MAX_CHN + 9);
  visibleorderlist = (consolewidth - 11) / 3;
  toolbarleft      = (consolewidth - 69) / 2;
  fileselleft      = (consolewidth  - FILESEL_WIDTH ) / 2;
  fileseltop       = (consoleheight - FILESEL_HEIGHT) / 2;

  if (compact)
  {
    tablesleft[0] = tablesleft[2] = instrleft;
    tablesleft[1] = tablesleft[3] = instrleft + 10;
    tablestop [0] = tablestop [1] = instrtop + 8;
    tablestop [2] = tablestop [3] = instrtop + 10 + visibletablerows;
  }
  else
  {
    for (int c = 0; c < MAX_TABLES; c++)
    {
      tablesleft[c] = instrleft + 10 * c;
      tablestop [c] = instrtop + 8;
    }
  }

  // Reset channels/song
  initchannels();
  clearsong(1,1,1,1,1);

  // Init sound
  if (!sound_init(b, mr, writer, hardsid, sidmodel, ntsc, multiplier, catweasel, interpolate, customclockrate))
  {
    printtextc(consoleheight / 2 - 1, 15, "Sound init failed. Press any key to run without sound (notice that song timer won't start)");
    waitkeynoupdate();
  }

  // Load song if applicable
  if (strlen(songfilename)) loadsong();

  // Start editor mainloop
  printmainscreen();
  while (!exitprogram)
  {
    waitkeymouse();
    docommand();
  }

  // Shutdown sound output now
  sound_uninit();

  // Save configuration
  #ifndef __WIN32__
  #ifdef __amigaos__
  strcpy(filename, "PROGDIR:goattrk2.cfg");
  #else
  strcpy(filename, getenv("HOME"));
  strcat(filename, "/.goattrk");
  mkdir(filename, S_IRUSR | S_IWUSR | S_IXUSR);
  strcat(filename, "/goattrk2.cfg");
  #endif
  #endif
  configfile = fopen(filename, "wt");
  if (configfile)
  {
    fprintf(configfile, ";------------------------------------------------------------------------------\n"
                        ";GT2 config file. Rows starting with ; are comments. Hexadecimal parameters are\n"
                        ";to be preceded with $ and decimal parameters with nothing.                    \n"
                        ";------------------------------------------------------------------------------\n"
                        "\n"
                        ";reSID buffer length (in milliseconds)\n%d\n\n"
                        ";reSID mixing rate (in Hz)\n%d\n\n"
                        ";Hardsid device number (0 = off)\n%d\n\n"
                        ";reSID model (0 = 6581, 1 = 8580)\n%d\n\n"
                        ";Timing mode (0 = PAL, 1 = NTSC)\n%d\n\n"
                        ";Packer/relocator fileformat (0 = SID, 1 = PRG, 2 = BIN)\n%d\n\n"
                        ";Packer/relocator player address\n$%04x\n\n"
                        ";Packer/relocator zeropage baseaddress\n$%02x\n\n"
                        ";Packer/relocator player type (0 = standard ... 3 = minimal)\n%d\n\n"
                        ";Key entry mode (0 = Protracker, 1 = DMC, 2 = Janko)\n%d\n\n"
                        ";Pattern highlight step size\n%d\n\n"
                        ";Speed multiplier (0 = 25Hz, 1 = 1X, 2 = 2X etc.)\n%d\n\n"
                        ";Use CatWeasel SID (0 = off, 1 = on)\n%d\n\n"
                        ";Hardrestart ADSR parameter\n$%04x\n\n"
                        ";reSID interpolation (0 = off, 1 = on, 2 = distortion, 3 = distortion & on)\n%d\n\n"
                        ";Pattern display mode (0 = decimal, 1 = hex, 2 = decimal w/dots, 3 = hex w/dots)\n%d\n\n"
                        ";SID baseaddress\n$%04x\n\n"
                        ";Finevibrato mode (0 = off, 1 = on)\n%d\n\n"
                        ";Pulseskipping (0 = off, 1 = on)\n%d\n\n"
                        ";Realtime effect skipping (0 = off, 1 = on)\n%d\n\n"
                        ";Random reSID write delay in cycles (0 = off)\n%d\n\n"
                        ";Custom SID clock cycles per second (0 = use PAL/NTSC default)\n%d\n\n"
                        ";HardSID interactive mode buffer size (in milliseconds, 0 = maximum/no flush)\n%d\n\n"
                        ";HardSID playback mode buffer size (in milliseconds, 0 = maximum/no flush)\n%d\n\n"
                        ";reSID-fp distortion rate\n%f\n\n"
                        ";reSID-fp distortion point\n%f\n\n"
                        ";reSID-fp distortion CF threshold\n%f\n\n"
                        ";reSID-fp type 3 base resistance\n%f\n\n"
                        ";reSID-fp type 3 base offset\n%f\n\n"
                        ";reSID-fp type 3 base steepness\n%f\n\n"
                        ";reSID-fp type 3 minimum FET resistance\n%f\n\n"
                        ";reSID-fp type 4 k\n%f\n\n"
                        ";reSID-fp type 4 b\n%f\n\n"
                        ";reSID-fp voice nonlinearity\n%f\n\n"
                        ";Window type (0 = window, 1 = fullscreen, 2 = adaptive fullscreen)\n%d\n\n"
                        ";window scale factor (1 = no scaling, 2 to 4 = 2 to 4 times bigger window)\n%d\n\n"
                        ";Base pitch of A-4 in Hz (0 = use default frequencytable)\n%f\n\n"
                        ";Equal divisions per octave (12 = default, 8.2019143 = Bohlen-Pierce)\n%f\n\n"
                        ";Special note names (2 chars for every note in an octave/cycle)\n%s\n\n"
                        ";Path to a Scala tuning file .scl\n%s\n\n"
                        ";Console columns (>= 70)\n%d\n\n"
                        ";Console rows (>= 24)\n%d\n\n"
                        ";Force compact layout (0 = no, 1 = yes)\n%d\n\n"
                        ";Render scanlines (0 = no, 1 = yes)\n%d\n\n"
                        ";Custom palette (0 = default palette)\n%s\n\n",
    b,
    mr,
    hardsid,
    sidmodel,
    ntsc,
    fileformat,
    playeradr,
    zeropageadr,
    playerversion,
    keypreset,
    stepsize,
    multiplier,
    catweasel,
    adparam,
    interpolate,
    patterndispmode,
    sidaddress,
    finevibrato,
    optimizepulse,
    optimizerealtime,
    residdelay,
    customclockrate,
    hardsidbufinteractive,
    hardsidbufplayback,
    filterparams.distortionrate,
    filterparams.distortionpoint,
    filterparams.distortioncfthreshold,
    filterparams.type3baseresistance,
    filterparams.type3offset,
    filterparams.type3steepness,
    filterparams.type3minimumfetresistance,
    filterparams.type4k,
    filterparams.type4b,
    filterparams.voicenonlinearity,
    win_fullscreen,
    bigwindow,
    basepitch,
    equaldivisionsperoctave,
    specialnotenames,
    scalatuningfilepath,
    consolewidthwin,
    consoleheightwin,
    forcecompact,
    scanlines,
    custompalette);
    fclose(configfile);
  }

  // Exit
  return EXIT_SUCCESS;
}

void waitkey(void)
{
  for (;;)
  {
    displayupdate();
    getkey();
    if (rawkey || key)
    {
      if (!hidemouse && rawkey != KEY_ALT) hidemouse = hidemousenow = true;
      break;
    }
    if (win_quitted) break;
  }

  converthex();
}

void waitkeymouse(void)
{
  for (;;)
  {
    displayupdate();
    getkey();
    if (rawkey || key)
    {
      if (!hidemouse && rawkey != KEY_ALT) hidemouse = hidemousenow = true;
      break;
    }
    if (win_quitted) break;
    if (mouseb) break;
  }

  converthex();
}

void waitkeymousenoupdate(void)
{
  for (;;)
  {
    fliptoscreen();
    getkey();
    if (rawkey || key)
    {
      if (!hidemouse && rawkey != KEY_ALT) hidemouse = hidemousenow = true;
      break;
    }
    if (win_quitted) break;
    if (mouseb) break;
  }

  converthex();
}

void waitkeynoupdate(void)
{
  for (;;)
  {
    fliptoscreen();
    getkey();
    if (rawkey || key)
    {
      if (!hidemouse && rawkey != KEY_ALT) hidemouse = hidemousenow = true;
      break;
    }
    if (mouseb && !prevmouseb) break;
    if (win_quitted) break;
  }
}

void converthex()
{
  int c;

  hexnybble = -1;
  if (ctrlpressed) return;
  for (c = 0; c < 16; c++)
  {
    if (tolower(key) == hexkeytbl[c])
    {
      if (c >= 10)
      {
        if (!shiftpressed) hexnybble = c;
      }
      else
      {
        hexnybble = c;
      }
    }
  }
}


void docommand(void)
{
  // "GUI" operation :)
  mousecommands();

  // Mode-specific commands
  switch(editmode)
  {
    case EDIT_ORDERLIST:
    orderlistcommands();
    break;

    case EDIT_INSTRUMENT:
    instrumentcommands();
    break;

    case EDIT_TABLES:
    tablecommands();
    break;

    case EDIT_PATTERN:
    patterncommands();
    break;

    case EDIT_NAMES:
    namecommands();
    break;
  }

  // General commands
  generalcommands();
}

void mousecommands(void)
{
  int c;

  if (!mouseb) return;

  // Pattern editpos & pattern number selection
  for (c = 0; c < MAX_CHN; c++)
  {
    if ((mousey == 6) && (mousex >= pattleft + c * 15 + 11) && (mousex <= pattleft + c * 15 + 12))
    {
        if ((!prevmouseb) || (mouseheld > HOLDDELAY))
        {
        if (mouseb & MOUSEB_LEFT)
        {
          epchn = c;
          nextpattern();
        }
        if (mouseb & MOUSEB_RIGHT)
        {
          epchn = c;
          prevpattern();
        }
      }
    }
    else
    {
      if ((mousey >= 6) && (mousey <= visiblepattrows + 7) &&
          (mousex >= pattleft + c * 15 + 4) && (mousex <= pattleft + c * 15 + 12))
      {
        int x = mousex - pattleft - c * 15 - 4;
        int newpos = mousey + epview - 7;
        if (newpos < 0) newpos = 0;
        if (newpos > pattlen[epnum[epchn]]) newpos = pattlen[epnum[epchn]];

        editmode = EDIT_PATTERN;

        if ((mouseb & (MOUSEB_RIGHT|MOUSEB_MIDDLE)) && (!prevmouseb))
        {
          if ((epmarkchn != c) || (newpos != epmarkend))
          {
            epmarkchn = c;
            epmarkstart = epmarkend = newpos;
          }
        }

        if (mouseb & MOUSEB_LEFT)
        {
          epchn = c;
          if (x < 4) epcolumn = 0;
          if (x >= 4) epcolumn = x-3;
        }

        if (!prevmouseb)
        {
          if (mouseb & MOUSEB_LEFT)
            eppos = newpos;
        }
        else
        {
          if (mouseb & MOUSEB_LEFT)
          {
            if      (mousey == 6)                   eppos--;
            else if (mousey == 7 + visiblepattrows) eppos++;
          }
        }
        if (eppos < 0) eppos = 0;
        if (eppos > pattlen[epnum[epchn]]) eppos = pattlen[epnum[epchn]];

        if (mouseb & (MOUSEB_RIGHT|MOUSEB_MIDDLE)) epmarkend = newpos;
      }
    }
  }

  // Song editpos & songnumber selection
  if ((mousey >= consoleheight - MAX_CHN) && (mousey <= consoleheight - 1) &&
      (mousex >= 4) && (mousex <= consolewidth - 9))
  {
    int newpos = esview + (mousex-4) / 3;
    int newcolumn = (mousex-4) % 3;
    int newchn = mousey - consoleheight + MAX_CHN;
    if (newcolumn < 0) newcolumn = 0;
    if (newcolumn > 1) newcolumn = 1;
    if (newpos < 0)
    {
      newpos = 0;
      newcolumn = 0;
    }
    if (newpos == songlen[esnum][eschn])
    {
      newpos++;
      newcolumn = 0;
    }
    if (newpos > songlen[esnum][eschn]+1)
    {
      newpos = songlen[esnum][eschn] + 1;
      newcolumn = 1;
    }

    editmode = EDIT_ORDERLIST;

    if ((mouseb & (MOUSEB_RIGHT|MOUSEB_MIDDLE)) && (!prevmouseb) && (newpos < songlen[esnum][eschn]))
    {
      if ((esmarkchn != newchn) || (newpos != esmarkend))
      {
        esmarkchn = newchn;
        esmarkstart = esmarkend = newpos;
      }
    }

    if (mouseb & MOUSEB_LEFT)
    {
      eschn = newchn;
      eseditpos = newpos;
      escolumn = newcolumn;
    }

    if ((mouseb & (MOUSEB_RIGHT|MOUSEB_MIDDLE)) && (newpos < songlen[esnum][eschn])) esmarkend = newpos;
  }
  if (((!prevmouseb) || (mouseheld > HOLDDELAY)) && (mousey == consoleheight - 4) && (mousex >= 23) && (mousex <= 24))
  {
    if (mouseb & MOUSEB_LEFT) nextsong();
    if (mouseb & MOUSEB_RIGHT) prevsong();
  }

  // Instrument editpos & instrument number selection

  if (    (mousey >= instrtop + 1)
       && (mousey <= instrtop + 5)
       && (mousex >= instrleft + instrlabelw)
       && (mousex <= instrleft + instrlabelw + 1) )
  {
    editmode = EDIT_INSTRUMENT;
    eipos = mousey - (instrtop + 1);
    eicolumn = mousex - (instrleft + instrlabelw);
  }
  if (    (mousey >= instrtop + 1)
       && (mousey <= instrtop + 4)
       && (mousex >= instrleft + 2 * instrlabelw + 4)
       && (mousex <= instrleft + 2 * instrlabelw + 5) )
  {
    editmode = EDIT_INSTRUMENT;
    eipos = mousey - (instrtop - 4);
    eicolumn = mousex - instrleft - 2 * instrlabelw - 4;
  }
  if (    (mousey == instrtop)
       && (mousex >= instrleft + (compact ? 3 : (instrlabelw + 4))) )
  {
    editmode = EDIT_INSTRUMENT;
    eipos = 9;
  }
  if (    ((!prevmouseb) || (mouseheld > HOLDDELAY))
       && (mousey == instrtop)
       && (compact ?
           (mousex >= instrleft)               && (mousex <= instrleft + 1) :
           (mousex >= instrleft + instrlabelw) && (mousex <= instrleft + instrlabelw + 1)) )
  {
    if (mouseb & MOUSEB_LEFT) nextinstr();
    if (mouseb & MOUSEB_RIGHT) previnstr();
  }


  // Table editpos
  for (c = 0; c < MAX_TABLES; c++)
  {
    if (    (mousey >= tablestop[c])
         && (mousey <= tablestop[c] + visibletablerows)
         && (mousex >= tablesleft[c] + 3)
         && (mousex <= tablesleft[c] + 7) )
    {
      int newpos = mousey - tablestop[c] + etview[etnum];
      if (newpos < 0) newpos = 0;
      if (newpos >= MAX_TABLELEN) newpos = MAX_TABLELEN-1;

      editmode = EDIT_TABLES;

      if ((mouseb & (MOUSEB_RIGHT|MOUSEB_MIDDLE)) && (!prevmouseb))
      {
        if ((etmarknum != etnum) || (newpos != etmarkend))
        {
          etmarknum = c;
          etmarkstart = etmarkend = newpos;
        }
      }
      if (mouseb & MOUSEB_LEFT)
      {
        etnum = c;
        etpos = mousey - tablestop[c] + etview[etnum];
        etcolumn = mousex - tablesleft[c] - 3;
      }
      if (etcolumn >= 2) etcolumn--;
      if (etpos < 0) etpos = 0;
      if (etpos > MAX_TABLELEN-1) etpos = MAX_TABLELEN-1;

      if (mouseb & (MOUSEB_RIGHT|MOUSEB_MIDDLE)) etmarkend = newpos;

      break;
    }
  }

  // Name editpos
  if ((mousey >= 2) && (mousey <= 4) && (mousex >= pattleft + 7) && (mousex <= instrleft - 3))
  {
    editmode = EDIT_NAMES;
    enpos = mousey - 2;
  }

  // Status panel
  if (    (!prevmouseb)
       && (mousex >= (compact ? instrleft     : instrleft + 5))
       && (mousex <= (compact ? instrleft + 7 : instrleft + 12))
       && (mousey == 2) )
  {
    if (mouseb & MOUSEB_LEFT)
      if (epoctave < 7) epoctave++;
    if (mouseb & MOUSEB_RIGHT)
      if (epoctave > 0) epoctave--;
  }

  if (    (!prevmouseb)
       && (mousex >= (compact ? instrleft     : instrleft + 5 ))
       && (mousex <= (compact ? instrleft + 7 : instrleft + 12))
       && (mousey == 3) )
  {
    recordmode ^= 1;
  }

  if (    (!prevmouseb)
       && (mousex >= (compact ? instrleft + 10 : instrleft + 25))
       && (mousex <= (compact ? instrleft + 17 : instrleft + 32))
       && (mousey == 2) )
  {
    if (mouseb & MOUSEB_LEFT)
    {
      if (++autoadvance > 2) autoadvance = 0;
      if (keypreset == KEY_TRACKER && autoadvance == 1) autoadvance = 2;
    }
    else if (mouseb & MOUSEB_RIGHT)
    {
      if (--autoadvance < 0) autoadvance = 2;
      if (keypreset == KEY_TRACKER && autoadvance == 1) autoadvance = 0;
    }
  }

  for (c = 0; c < MAX_CHN; c++)
    if ((!prevmouseb) && (mousey == consoleheight - MAX_CHN + c) && (mousex >= consolewidth - 7))
    {
      mutechannel(c);
      break;
    }

  // Titlebar actions
  if (!menu)
  {
    if ((mousey == 0) && (!prevmouseb))
    {
      if (mouseb == MOUSEB_LEFT)
      {
        if (mousex == consolewidth - 42)
          etlock ^= 1;

        if ((mousex >= consolewidth - 40) && (mousex <= consolewidth - 39))
          usefinevib ^= 1;

        if ((mousex >= consolewidth - 37) && (mousex <= consolewidth - 36))
          optimizepulse ^= 1;

        if ((mousex >= consolewidth - 34) && (mousex <= consolewidth - 33))
          optimizerealtime ^= 1;

        if ((mousex >= consolewidth - 31) && (mousex <= consolewidth - 28))
        {
          ntsc ^= 1;
          sound_init(b, mr, writer, hardsid, sidmodel, ntsc, multiplier, catweasel, interpolate, customclockrate);
        }

        if ((mousex >= consolewidth - 26) && (mousex <= consolewidth - 23))
        {
          sidmodel ^= 1;
          sound_init(b, mr, writer, hardsid, sidmodel, ntsc, multiplier, catweasel, interpolate, customclockrate);
        }

        if ((mousex >= consolewidth - 18) && (mousex <= consolewidth - 15))
          editadsr();

        if ((mousex >= consolewidth - 13) && (mousex <= consolewidth - 10))
          nextmultiplier();

      }
      else if (mouseb == MOUSEB_RIGHT)
      {
        if ((mousex >= consolewidth - 13) && (mousex <= consolewidth - 10))
          prevmultiplier();
      }
    }
  }
  else
  {
    if ((!mousey) && (mouseb & MOUSEB_LEFT) && (!(prevmouseb & MOUSEB_LEFT)))
    {
      if ((mousex >= toolbarleft) && (mousex <= toolbarleft + 3))
        initsong(esnum, PLAY_BEGINNING);

      if ((mousex >= toolbarleft + 6) && (mousex <= toolbarleft + 12))
        initsong(esnum, PLAY_POS);

      if ((mousex >= toolbarleft + 15) && (mousex <= toolbarleft + 22))
        initsong(esnum, PLAY_PATTERN);

      if ((mousex >= toolbarleft + 25) && (mousex <= toolbarleft + 28))
        stopsong();

      if ((mousex >= toolbarleft + 31) && (mousex <= toolbarleft + 34))
        load();

      if ((mousex >= toolbarleft + 37) && (mousex <= toolbarleft + 40))
        save();

      if ((mousex >= toolbarleft + 43) && (mousex <= toolbarleft + 49))
        relocator();

      if ((mousex >= toolbarleft + 52) && (mousex <= toolbarleft + 55))
        onlinehelp(0,0);

      if ((mousex >= toolbarleft + 58) && (mousex <= toolbarleft + 62))
        clear();

      if ((mousex >= toolbarleft + 65) && (mousex <= toolbarleft + 68))
        quit();
    }
  }
}

void generalcommands(void)
{
  int c;

  switch(key)
  {
    case '?':
    case '-':
    if ((editmode != EDIT_NAMES) && (editmode != EDIT_ORDERLIST))
    {
      if (!((editmode == EDIT_INSTRUMENT) && (eipos == 9))) previnstr();
    }
    break;

    case '+':
    case '_':
    if ((editmode != EDIT_NAMES) && (editmode != EDIT_ORDERLIST))
    {
      if (!((editmode == EDIT_INSTRUMENT) && (eipos >= 9))) nextinstr();

    }
    break;

    case '*':
    if (editmode != EDIT_NAMES)
    {
      if (!((editmode == EDIT_INSTRUMENT) && (eipos >= 9)))
      {
        if (epoctave < 7) epoctave++;
      }
    }
    break;

    case '/':
    case '\'':
    if (editmode != EDIT_NAMES)
    {
      if (!((editmode == EDIT_INSTRUMENT) && (eipos >= 9)))
      {
        if (epoctave > 0) epoctave--;
      }
    }
    break;

    case '<':
    if (((editmode == EDIT_INSTRUMENT) && (eipos != 9)) || (editmode == EDIT_TABLES))
      previnstr();
    break;

    case '>':
    if (((editmode == EDIT_INSTRUMENT) && (eipos != 9)) || (editmode == EDIT_TABLES))
      nextinstr();
    break;

    case ';':
    for (c = 0; c < MAX_CHN; c++)
    {
      if (espos[c]) espos[c]--;
      if (espos[c] < esview)
      {
        esview = espos[c];
        eseditpos = espos[c];
      }
    }
    updateviewtopos();
    rewindsong();
    break;

    case ':':
    for (c = 0; c < MAX_CHN; c++)
    {
      if (espos[c] < songlen[esnum][c]-1)
        espos[c]++;
      if (espos[c] - esview >= visibleorderlist)
      {
        esview = espos[c] - visibleorderlist + 1;
        eseditpos = espos[c];
      }
    }
    updateviewtopos();
    rewindsong();
    break;

  }
  if (win_quitted) exitprogram = 1;
  switch(rawkey)
  {
    case KEY_ESC:
    if (ctrlpressed)
      quit();
    else if (shiftpressed)
      clear();
    break;

    case KEY_KPMULTIPLY:
    if ((editmode != EDIT_NAMES) && (!key))
    {
      if (!((editmode == EDIT_INSTRUMENT) && (eipos >= 9)))
      {
        if (epoctave < 7) epoctave++;
      }
    }
    break;

    case KEY_KPDIVIDE:
    if ((editmode != EDIT_NAMES) && (!key))
    {
      if (!((editmode == EDIT_INSTRUMENT) && (eipos >= 9)))
      {
        if (epoctave > 0) epoctave--;
      }
    }
    break;

    case KEY_F12:
      onlinehelp(0, shiftpressed);
    break;

    case KEY_APOST2:
    // If we are not editing song info or instrument name
    if (    (editmode != EDIT_NAMES)
         && !(editmode == EDIT_INSTRUMENT && eipos == 9) )
    {
      if (!shiftpressed) editmode++;
      else               editmode--;

      if (editmode > EDIT_TABLES)  editmode = EDIT_PATTERN;
      if (editmode < EDIT_PATTERN) editmode = EDIT_TABLES;
    }
    break;

    case KEY_F1:
    initsong(esnum, PLAY_BEGINNING);
    break;

    case KEY_F2:
    initsong(esnum, PLAY_POS);
    break;

    case KEY_F3:
    initsong(esnum, PLAY_PATTERN);
    break;

    case KEY_F4:
    if (shiftpressed)
      mutechannel(epchn);
    else
    stopsong();
    break;

    case KEY_F5:
    if (!shiftpressed)
      editmode = EDIT_PATTERN;
    else prevmultiplier();
    break;

    case KEY_F6:
    if (!shiftpressed)
      editmode = EDIT_ORDERLIST;
    else nextmultiplier();
    break;

    case KEY_F7:
    if (!shiftpressed)
    {
      if (editmode == EDIT_INSTRUMENT)
        editmode = EDIT_TABLES;
      else
        editmode = EDIT_INSTRUMENT;
    }
    else editadsr();
    break;

    case KEY_F8:
    if (!shiftpressed)
      editmode = EDIT_NAMES;
    else
    {
      sidmodel ^= 1;
      sound_init(b, mr, writer, hardsid, sidmodel, ntsc, multiplier, catweasel, interpolate, customclockrate);
    }
    break;

    case KEY_F9:
    relocator();
    break;

    case KEY_D:
    if (ctrlpressed)
    {
      epmarkchn = -1;
      etmarknum = -1;
      esmarkchn = -1;
    }
    break;

    case KEY_O: if (ctrlpressed) load();  break;

    case KEY_S: if (ctrlpressed) save();  break;

    case KEY_M: if (ctrlpressed) merge(); break;
  }
}

void load(void)
{
  if ((editmode != EDIT_INSTRUMENT) && (editmode != EDIT_TABLES))
  {
    if (fileselector(songfilename, songpath, songfilter, "LOAD SONG", 0))
      loadsong();
  }
  else
  {
    if (einum)
    {
      if (fileselector(instrfilename, instrpath, instrfilter, "LOAD INSTRUMENT", 0))
        loadinstrument();
    }
  }
  key = 0;
  rawkey = 0;
}

void save(void)
{
  if ((editmode != EDIT_INSTRUMENT) && (editmode != EDIT_TABLES))
  {
    int done = 0;

    // Repeat until quit or save successful
    while (!done)
    {
      if (strlen(loadedsongfilename)) strcpy(songfilename, loadedsongfilename);
      if (fileselector(songfilename, songpath, songfilter, "SAVE SONG", 3))
        done = savesong();
      else done = 1;
    }
  }
  else
  {
    if (einum)
    {
      int done = 0;
      int useinstrname = 0;
      char tempfilename[MAX_FILENAME];

      // Repeat until quit or save successful
      while (!done)
      {
        if ((!strlen(instrfilename)) && (strlen(instr[einum].name)))
        {
          useinstrname = 1;
          strcpy(instrfilename, instr[einum].name);
          strcat(instrfilename, ".ins");
          strcpy(tempfilename, instrfilename);
        }

        if (fileselector(instrfilename, instrpath, instrfilter, "SAVE INSTRUMENT", 3))
          done = saveinstrument();
        else done = 1;

        if (useinstrname)
        {
          if (!strcmp(tempfilename, instrfilename))
            memset(instrfilename, 0, sizeof instrfilename);
        }
      }
    }
  }
  key = 0;
  rawkey = 0;
}

void merge(void)
{
  if (fileselector(songfilename, songpath, songfilter, "MERGE SONG", 0))
    mergesong();

  key = 0;
  rawkey = 0;
}

void quit(void)
{
  if ((!shiftpressed) || (mouseb))
  {
    printtextcp(consolewidth / 2, 1, 15, "Really Quit (y/n)?");
    waitkey();
    printblank(0, 1, 58);
    if ((key == 'y') || (key == 'Y')) exitprogram = 1;
  }
  key = 0;
  rawkey = 0;
}

void clear(void)
{
  int cs = 0;
  int cp = 0;
  int ci = 0;
  int ct = 0;
  int cn = 0;

  printtextcp(consolewidth / 2, 1, 15, "Optimize everything (y/n)?");
  waitkey();
  printblank(0, 1, consolewidth);
  if ((key == 'y') || (key == 'Y'))
  {
    optimizeeverything(1, 1);
    key = 0;
    rawkey = 0;
    return;
  }

  printtextcp(consolewidth / 2, 1, 15, "Clear orderlists (y/n)?");
  waitkey();
  printblank(0, 1, consolewidth);
  if ((key == 'y') || (key == 'Y')) cs = 1;

  printtextcp(consolewidth / 2, 1, 15, "Clear patterns (y/n)?");
  waitkey();
  if ((key == 'y') || (key == 'Y')) cp = 1;

  printtextcp(consolewidth / 2, 1, 15, "Clear instruments (y/n)?");
  waitkey();
  printblank(0, 1, consolewidth);
  if ((key == 'y') || (key == 'Y')) ci = 1;

  printtextcp(consolewidth / 2, 1, 15, "Clear tables (y/n)?");
  waitkey();
  printblank(0, 1, consolewidth);
  if ((key == 'y') || (key == 'Y')) ct = 1;

  printtextcp(consolewidth / 2, 1, 15, "Clear songname (y/n)?");
  waitkey();
  printblank(0, 1, consolewidth);
  if ((key == 'y') || (key == 'Y')) cn = 1;

  if (cp == 1)
  {
    int selectdone = 0;
    int olddpl = defaultpatternlength;

    while (!selectdone)
    {
      printblank(0, 1, consolewidth);
      sprintf(textbuffer, "Pattern length: %02d (" STR_UP "=+1 " STR_DOWN "=-1 " STR_RIGHT "=+7 " STR_LEFT "=-7)", defaultpatternlength);
      printtextcp(consolewidth / 2, 1, 15, textbuffer);
      waitkey();
      switch(rawkey)
      {
        case KEY_LEFT:
        defaultpatternlength -= 7;
        case KEY_DOWN:
        defaultpatternlength--;
        if (defaultpatternlength < 1) defaultpatternlength = 1;
        break;

        case KEY_RIGHT:
        defaultpatternlength += 7;
        case KEY_UP:
        defaultpatternlength++;
        if (defaultpatternlength > MAX_PATTROWS) defaultpatternlength = MAX_PATTROWS;
        break;

        case KEY_ESC:
        defaultpatternlength = olddpl;
        selectdone = 1;
        break;

        case KEY_ENTER:
        selectdone = 1;
        break;
      }
    }
    printblank(0, 1, consolewidth);
  }

  if (cs | cp | ci | ct | cn)
    memset(songfilename, 0, sizeof songfilename);
  clearsong(cs, cp, ci, ct, cn);

  key = 0;
  rawkey = 0;
}

void editadsr(void)
{
  eamode = 1;
  eacolumn = 0;

  for (;;)
  {
    waitkeymouse();

    if (win_quitted)
    {
      exitprogram = 1;
      key = 0;
      rawkey = 0;
      return;
    }

    if (hexnybble >= 0)
    {
      switch(eacolumn)
      {
        case 0:
        adparam &= 0x0fff;
        adparam |= hexnybble << 12;
        break;

        case 1:
        adparam &= 0xf0ff;
        adparam |= hexnybble << 8;
        break;

        case 2:
        adparam &= 0xff0f;
        adparam |= hexnybble << 4;
        break;

        case 3:
        adparam &= 0xfff0;
        adparam |= hexnybble;
        break;
      }
      eacolumn++;
    }

    switch(rawkey)
    {
      case KEY_F7:
      if (!shiftpressed) break;

      case KEY_ESC:
      case KEY_ENTER:
      case KEY_APOST2:
      eamode = 0;
      key = 0;
      rawkey = 0;
      return;

      case KEY_BACKSPACE:
      if (!eacolumn) break;
      case KEY_LEFT:
      eacolumn--;
      break;

      case KEY_RIGHT:
      eacolumn++;
    }
    eacolumn &= 3;

    if ((mouseb) && (!prevmouseb))
    {
      eamode = 0;
      return;
    }
  }
}

void getparam(FILE *handle, unsigned *value)
{
  char *configptr;

  for (;;)
  {
    if (feof(handle)) return;
    if (fgets(configbuf, MAX_PATHNAME, handle) == NULL)
      printf("[!] Something went wrong when loading the configuration file.\n");
    if ((configbuf[0]) && (configbuf[0] != ';') && (configbuf[0] != ' ') && (configbuf[0] != 13) && (configbuf[0] != 10)) break;
  }

  configptr = configbuf;
  if (*configptr == '$')
  {
    *value = 0;
    configptr++;
    for (;;)
    {
      char c = tolower(*configptr++);
      int h = -1;

      if ((c >= 'a') && (c <= 'f')) h = c - 'a' + 10;
      if ((c >= '0') && (c <= '9')) h = c - '0';

      if (h >= 0)
      {
        *value *= 16;
        *value += h;
      }
      else break;
    }
  }
  else
  {
    *value = 0;
    for (;;)
    {
      char c = tolower(*configptr++);
      int d = -1;

      if ((c >= '0') && (c <= '9')) d = c - '0';

      if (d >= 0)
      {
        *value *= 10;
        *value += d;
      }
      else break;
    }
  }
}

void getfloatparam(FILE *handle, float *value)
{
  char *configptr;

  for (;;)
  {
    if (feof(handle)) return;
    if (fgets(configbuf, MAX_PATHNAME, handle) == NULL)
      printf("[!] Something went wrong when loading the configuration file.\n");
    if ((configbuf[0]) && (configbuf[0] != ';') && (configbuf[0] != ' ') && (configbuf[0] != 13) && (configbuf[0] != 10)) break;
  }

  configptr = configbuf;
  *value = 0.0f;
  sscanf(configptr, "%f", value);
}

void getstringparam(FILE *handle, char *value)
{
  char *configptr;

  for (;;)
  {
    if (feof(handle)) return;
    if (fgets(configbuf, MAX_PATHNAME, handle) == NULL)
      printf("[!] Something went wrong when loading the configuration file.\n");
    if ((configbuf[0]) && (configbuf[0] != ';') && (configbuf[0] != ' ') && (configbuf[0] != 13) && (configbuf[0] != 10)) break;
  }

  configptr = configbuf;
  
  sscanf(configptr, "%s", value);
}

void prevmultiplier(void)
{
  if (multiplier > 0)
  {
    multiplier--;
    sound_init(b, mr, writer, hardsid, sidmodel, ntsc, multiplier, catweasel, interpolate, customclockrate);
  }
}

void nextmultiplier(void)
{
  if (multiplier < 16)
  {
    multiplier++;
    sound_init(b, mr, writer, hardsid, sidmodel, ntsc, multiplier, catweasel, interpolate, customclockrate);
  }
}

void calculatefreqtable()
{
  double basefreq = (double)basepitch * (16777216.0 / 985248.0) * pow(2.0, 0.25) / 32.0;
  double cyclebasefreq = basefreq;
  double freq = basefreq;
  int c;
  int i;

  if (tuningcount)
  {
    c = 0;
    while (c < 96)
    {
      for (i = 0; i < tuningcount; i++)
      {
        if (c < 96)
        {
          int intfreq = freq + 0.5;
          if (intfreq > 0xffff)
              intfreq = 0xffff;
          freqtbllo[c] = intfreq & 0xff;
          freqtblhi[c] = intfreq >> 8;          
          freq = cyclebasefreq * tuning[i];
          c++;
        }
      }
      cyclebasefreq = freq;
    }
  }
  else
  {
    for (c = 0; c < 8*12 ; c++)
    {
      double note = c;
      double freq = basefreq * pow(2.0, note/(double)equaldivisionsperoctave);
      int intfreq = freq + 0.5;
      if (intfreq > 0xffff)
          intfreq = 0xffff;
      freqtbllo[c] = intfreq & 0xff;
      freqtblhi[c] = intfreq >> 8;
    }
  }
}

void setspecialnotenames()
{
  int i;
  int j;
  int oct;
  char *name;
  char octave[11];
  
  i = 0;
  oct = 0;
  while (i < 93)
  {
    for (j = 0; j < 186; j += 2)
    {
      if (specialnotenames[j] == '\0')
        break;
      if (i < 93)
      {
        name = malloc(4);
        strncpy(name, specialnotenames + j, 2);
        sprintf(octave, "%d", oct);
        strcpy(name + 2, octave);
        notename[i] = name;
        i++;
      }
    }
    oct++;
  }
}

void readscalatuningfile()
{
  FILE *scalatuningfile;
  char *configptr;
  char strbuf[64];
  char name[3];
  int i;
  double numerator;
  double denominator;
  double centvalue;

  scalatuningfile = fopen(scalatuningfilepath, "rt");
  if (scalatuningfile)
  {
    // Tuning name
    for (;;)
    {
      if (feof(scalatuningfile)) return;
      if (fgets(configbuf, MAX_PATHNAME, scalatuningfile) == NULL)
        printf("[!] Something went wrong when loading the scala tuning file.\n");
      if ((configbuf[0]) && (configbuf[0] != '!') && (configbuf[0] != 13) && (configbuf[0] != 10)) break;
    }
    configptr = configbuf;
    sscanf(configptr, "%63[^\t\n]", tuningname);

    // Tuning count
    for (;;)
    {
      if (feof(scalatuningfile)) return;
      if (fgets(configbuf, MAX_PATHNAME, scalatuningfile) == NULL)
        printf("[!] Something went wrong when loading the scala tuning file.\n");
      if ((configbuf[0]) && (configbuf[0] != '!') && (configbuf[0] != 13) && (configbuf[0] != 10)) break;
    }
    configptr = configbuf;
    sscanf(configptr, "%d", &tuningcount);

    // Tunings
    for (i = 0; i < tuningcount; i++)
    {
      for (;;)
      {
        if (feof(scalatuningfile)) return;
        if (fgets(configbuf, MAX_PATHNAME, scalatuningfile) == NULL)
          printf("[!] Something went wrong when loading the scala tuning file.\n");
        if ((configbuf[0]) && (configbuf[0] != '!') && (configbuf[0] != 13) && (configbuf[0] != 10)) break;
      }
      configptr = configbuf;
      name[0] = '\0';
      sscanf(configptr, "%63s %2s", strbuf, name);
      if (!i)
      {
        strcpy(specialnotenames, name);
      }
      else
      {
        if (i == tuningcount - 1)
        {
          char *tmp = strdup(specialnotenames);
          strcpy(specialnotenames, name);
          strcat(specialnotenames, tmp);
          free(tmp);
        }
        else
        {
          strcat(specialnotenames, name);
        }
      }
      if (!strchr(strbuf, '.'))
      {
        sscanf(strbuf, "%lf", &numerator);
        if (strchr(strbuf, '/'))
        {
          sscanf(strchr(strbuf, '/') + 1, "%lf", &denominator);
          tuning[i] = numerator / denominator;
        }
      }
      else
      {
        sscanf(configptr, "%lf", &centvalue);
        tuning[i] = pow(2.0, centvalue / 1200.0);
      }
    }
    fclose(scalatuningfile);
  }  
}
