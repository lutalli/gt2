/*
 * GOATTRACKER "console" output routines
 */

#define GCONSOLE_C

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "goattrk2.h"

int gfxinitted = 0;
unsigned *scrbuffer = NULL;
unsigned *prevscrbuffer = NULL;
unsigned char *chardata = NULL;
int key = 0;
int rawkey = 0;
int shiftpressed = 0;
int ctrlpressed = 0;
int altpressed = 0;
int cursorflashdelay = 0;
int mouseb = 0;
int prevmouseb = 0;
unsigned mousex = 0;
unsigned mousey = 0;
unsigned mousepixelx = 0;
unsigned mousepixely = 0;
unsigned oldmousepixelx = 0xffffffff;
unsigned oldmousepixely = 0xffffffff;
int mouseheld = 0;
int *region = NULL;
int mousesizex = 11;
int mousesizey = 20;
unsigned bigwindow = 1;

int fontwidth  = FONT_WIDTH;
int fontheight = FONT_HEIGHT;
bool hidemousenow = false;
bool hidemouse    = false;

void applycustompalette(char *palette);
void initicon(void);

inline void setcharcolor(unsigned *dptr, short ch, short color)
{
  *dptr = (ch & 0xff) | (color << 16);
}

inline void setcolor(unsigned *dptr, short color)
{
  *dptr = (*dptr & 0xffff) | (color << 16);
}

int initscreen(void)
{
  int handle;

  if (bigwindow > 1)
  {
    fontwidth *= bigwindow;
    fontheight *= bigwindow;
    mousesizex *= 2;
    mousesizey *= 2;
  }

  if (!SDL_getenv("SDL12COMPAT_SCALE_METHOD")) SDL_putenv("SDL12COMPAT_SCALE_METHOD=nearest");

  if (win_openwindow("GoatTracker", NULL) == BME_ERROR) return 0;
  win_setmousemode(MOUSE_ALWAYS_HIDDEN);
  initicon();

  // Calculate console dimensions
  consolewidth  = consolewidthwin;
  consoleheight = consoleheightwin;
  if (win_fullscreen == 2)
  {
    const SDL_VideoInfo *videoinfo = SDL_GetVideoInfo();
    if (videoinfo)
    {
      consolewidth  = videoinfo->current_w / fontwidth;
      consoleheight = videoinfo->current_h / fontheight;
    }
  }

  if (!gfx_init(consolewidth * fontwidth, consoleheight * fontheight, 60, 0))
  {
    win_fullscreen = 0;
    if (!gfx_init(consolewidth * fontwidth, consoleheight * fontheight, 60, 0))
      return 0;
  }

  scrbuffer = (unsigned*)malloc(consolewidth * consoleheight * sizeof(unsigned));
  prevscrbuffer = (unsigned*)malloc(consolewidth * consoleheight * sizeof(unsigned));
  if ((!scrbuffer) || (!prevscrbuffer)) return 0;

  region = calloc((size_t)consoleheight, sizeof(*region));

  chardata = (unsigned char*)malloc(256 * FONT_HEIGHT);
  if (!chardata) return 0;
  handle = io_open("chargen.bin");
  if (handle == -1) return 0;
  io_read(handle, &chardata[0], 256 * FONT_HEIGHT);
  io_close(handle);

  if (custompalette[0] == '0' && custompalette[1] == '\0')
    gfx_loadpalette("palette.bin");
  else
    applycustompalette(custompalette);

  gfx_setpalette();

  if (bigwindow - 1) gfx_loadsprites(0, "bcursor.bin");
  else gfx_loadsprites(0, "cursor.bin");

  gfxinitted = 1;
  clearscreen();
  atexit(closescreen);
  return 1;
}

void applycustompalette(char *palette)
{
  int c;
  int indices[10] = { 0, 1, 8, 7, 15, 10, 3, 12, 2, 255 };

  for (c = 0; c < 10; c++)
  {
    gfx_palette[indices[c] * 3    ] =
      ( (palette[c * 7    ] >= 'a' ? palette[c * 7    ] - 'W' : palette[c * 7    ] - '0') * 16 +
        (palette[c * 7 + 1] >= 'a' ? palette[c * 7 + 1] - 'W' : palette[c * 7 + 1] - '0') ) / 4;
    gfx_palette[indices[c] * 3 + 1] =
      ( (palette[c * 7 + 2] >= 'a' ? palette[c * 7 + 2] - 'W' : palette[c * 7 + 2] - '0') * 16 +
        (palette[c * 7 + 3] >= 'a' ? palette[c * 7 + 3] - 'W' : palette[c * 7 + 3] - '0') ) / 4;
    gfx_palette[indices[c] * 3 + 2] =
      ( (palette[c * 7 + 4] >= 'a' ? palette[c * 7 + 4] - 'W' : palette[c * 7 + 4] - '0') * 16 +
        (palette[c * 7 + 5] >= 'a' ? palette[c * 7 + 5] - 'W' : palette[c * 7 + 5] - '0') ) / 4;
  }

  gfx_calcpalette(64, 0, 0, 0);

  cursorcolortable[0] = indices[palette[70] - '0'];
  cursorcolortable[1] = indices[palette[71] - '0'];
  cursorcolortable[2] = indices[palette[72] - '0'];
  cursorcolortable[3] = indices[palette[73] - '0'];
}

void initicon(void)
{
  int handle = io_open("goattrk2.bmp");
  if (handle != -1)
  {
    SDL_RWops *rw;
    SDL_Surface *icon;
    char *iconbuffer;
    int size;

    size = io_lseek(handle, 0, SEEK_END);
    io_lseek(handle, 0, SEEK_SET);
    iconbuffer = (char*)malloc(size);
    if (iconbuffer)
    {
      io_read(handle, iconbuffer, size);
      io_close(handle);
      rw = SDL_RWFromMem(iconbuffer, size);
      icon = SDL_LoadBMP_RW(rw, 0);
      SDL_WM_SetIcon(icon, 0);
      free(iconbuffer);
    }
  }
}
void closescreen(void)
{
  if (scrbuffer)
  {
    free(scrbuffer);
    scrbuffer = NULL;
  }
  if (prevscrbuffer)
  {
    free(prevscrbuffer);
    prevscrbuffer = NULL;
  }
  if (chardata)
  {
    free(chardata);
    chardata = NULL;
  }

  gfxinitted = 0;

  SDL_Quit();
}

void clearscreen(void)
{
  int c;
  unsigned *dptr = scrbuffer;

  if (!gfxinitted) return;

  for (c = 0; c < consoleheight * consolewidth; c++)
  {
    setcharcolor(dptr, 0x20, 0x7);
    dptr++;
  }
}

void printtext(int x, int y, int color, const char *text)
{
  unsigned *dptr = scrbuffer + (x + y * consolewidth);

  if (!gfxinitted) return;
  if (y < 0) return;
  if (y >= consoleheight) return;
  while (*text)
  {
    setcharcolor(dptr, *text, color);
    dptr++;
    text++;
  }
}

void printtextc(int y, int color, const char *text)
{
  int x = (consolewidth - strlen(text)) / 2;

  printtext(x, y, color, text);
}

void printtextcp(int cp, int y, int color, const char *text)
{
  int x = cp - (strlen(text) / 2);

  printtext(x, y, color, text);
}


void printblank(int x, int y, int length)
{
  unsigned *dptr = scrbuffer + (x + y * consolewidth);

  if (!gfxinitted) return;
  if (y < 0) return;
  if (y >= consoleheight) return;
  while (length--)
  {
    setcharcolor(dptr, 0x20, 0x7);
    dptr++;
  }
}

void printblankc(int x, int y, int color, int length)
{
  unsigned *dptr = scrbuffer + (x + y * consolewidth);

  if (!gfxinitted) return;
  if (y < 0) return;
  if (y >= consoleheight) return;
  while (length--)
  {
    setcharcolor(dptr, 0x20, color);
    dptr++;
  }
}

void drawbox(int x, int y, int color, int sx, int sy)
{
  unsigned *dptr;
  unsigned *dptr2;
  int counter;

  if (!gfxinitted) return;
  if (y < 0) return;
  if (y >= consoleheight) return;
  if (y+sy > consoleheight) return;
  if ((!sx) || (!sy)) return;

  dptr = scrbuffer + (x + y * consolewidth);
  dptr2 = scrbuffer + ((x+sx-1) + y * consolewidth);
  counter = sy;

  while (counter--)
  {
    setcharcolor(dptr, CHAR_BOXV, color);
    setcharcolor(dptr2, CHAR_BOXV, color);
    dptr += consolewidth;
    dptr2 += consolewidth;
  }

  dptr = scrbuffer + (x + y * consolewidth);
  dptr2 = scrbuffer + (x + (y+sy-1) * consolewidth);
  counter = sx;

  while (counter--)
  {
    setcharcolor(dptr, CHAR_BOXH, color);
    setcharcolor(dptr2, CHAR_BOXH, color);
    dptr++;
    dptr2++;
  }

  dptr = scrbuffer + (x + y * consolewidth);
  setcharcolor(dptr, CHAR_BOXTL, color);

  dptr = scrbuffer + ((x+sx-1) + y * consolewidth);
  setcharcolor(dptr, CHAR_BOXTR, color);

  dptr = scrbuffer + (x + (y+sy-1) * consolewidth);
  setcharcolor(dptr, CHAR_BOXBL, color);

  dptr = scrbuffer + ((x+sx-1) + (y+sy-1) * consolewidth);
  setcharcolor(dptr, CHAR_BOXBR, color);
}

void printbg(int x, int y, int color, int length)
{
  unsigned *dptr = scrbuffer + (x + y * consolewidth);

  if (!gfxinitted) return;
  if (y < 0) return;
  if (y >= consoleheight) return;
  while (length--)
  {
    setcolor(dptr, 15 | (color << 4));
    dptr++;
  }
}

void fliptoscreen(void)
{
  unsigned *sptr = scrbuffer;
  unsigned *cmpptr = prevscrbuffer;
  int x, y, i, j, d;
  int regionschanged = 0;

  if (!gfxinitted) return;

  // Mark previous mousecursor area changed if mouse moved
  if ((mousepixelx != oldmousepixelx) || (mousepixely != oldmousepixely) || hidemousenow)
  {
    if (hidemousenow) hidemousenow = false;
    else              hidemouse    = false;

    if ((oldmousepixelx >= 0) && (oldmousepixely >= 0))
    {
      int sy = oldmousepixely / fontheight;
      int ey = (oldmousepixely + mousesizey - 1) / fontheight;
      int sx = oldmousepixelx / fontwidth;
      int ex = (oldmousepixelx + mousesizex - 1) / fontwidth;

      if (ey >= consoleheight) ey = consoleheight - 1;
      if (ex >= consolewidth) ex = consolewidth - 1;

      for (y = sy; y <= ey; y++)
      {
        for (x = sx; x <= ex; x++)
          prevscrbuffer[y * consolewidth + x] = 0xffffffff;
      }
    }
  }

  // If redraw requested, mark whole screen changed
  if (gfx_redraw)
  {
    gfx_redraw = 0;
    memset(prevscrbuffer, 0xff, consolewidth * consoleheight * sizeof(unsigned));
  }

  if (!gfx_lock()) return;

  // Now redraw text on changed areas
  for (y = 0; y < consoleheight; y++)
  {
    for (x = 0; x < consolewidth; x++)
    {
      // Check if char changed
      if (*sptr != *cmpptr)
      {
        *cmpptr = *sptr;
        region[y] = 1;
        regionschanged = 1;

        {
          unsigned char *chptr = &chardata[(*sptr & 0xffff) * FONT_HEIGHT];
          unsigned char *dptr = (unsigned char*)gfx_screen->pixels + y * fontheight * gfx_screen->pitch + x * fontwidth;
          unsigned char bgcolor = (*sptr) >> 20;
          unsigned char fgcolor = ((*sptr) >> 16) & 0xf;
          int c;
          unsigned char e;

          for (c = 0; c < FONT_HEIGHT; c++)
          {
            e = *chptr++;

            switch (bigwindow)
            {
              case 1:
              if (e & 128) *dptr++ = fgcolor;
              else *dptr++ = bgcolor;
              if (e & 64) *dptr++ = fgcolor;
              else *dptr++ = bgcolor;
              if (e & 32) *dptr++ = fgcolor;
              else *dptr++ = bgcolor;
              if (e & 16) *dptr++ = fgcolor;
              else *dptr++ = bgcolor;
              if (e & 8) *dptr++ = fgcolor;
              else *dptr++ = bgcolor;
              if (e & 4) *dptr++ = fgcolor;
              else *dptr++ = bgcolor;
              if (e & 2) *dptr++ = fgcolor;
              else *dptr++ = bgcolor;
              if (e & 1) *dptr++ = fgcolor;
              else *dptr++ = bgcolor;
              dptr += gfx_screen->pitch - fontwidth;
              break;

              case 2:
              if (scanlines)
              {
                *dptr++ = bgcolor; *dptr++ = bgcolor;
                *dptr++ = bgcolor; *dptr++ = bgcolor;
                *dptr++ = bgcolor; *dptr++ = bgcolor;
                *dptr++ = bgcolor; *dptr++ = bgcolor;
                *dptr++ = bgcolor; *dptr++ = bgcolor;
                *dptr++ = bgcolor; *dptr++ = bgcolor;
                *dptr++ = bgcolor; *dptr++ = bgcolor;
                *dptr++ = bgcolor; *dptr++ = bgcolor;
              }
              else
              {
                if (e & 128) {*dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 64) {*dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 32) {*dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 16) {*dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 8) {*dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 4) {*dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 2) {*dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 1) {*dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor;}
              }
              dptr += gfx_screen->pitch - fontwidth;
              if (e & 128) {*dptr++ = fgcolor; *dptr++ = fgcolor;}
              else {*dptr++ = bgcolor; *dptr++ = bgcolor;}
              if (e & 64) {*dptr++ = fgcolor; *dptr++ = fgcolor;}
              else {*dptr++ = bgcolor; *dptr++ = bgcolor;}
              if (e & 32) {*dptr++ = fgcolor; *dptr++ = fgcolor;}
              else {*dptr++ = bgcolor; *dptr++ = bgcolor;}
              if (e & 16) {*dptr++ = fgcolor; *dptr++ = fgcolor;}
              else {*dptr++ = bgcolor; *dptr++ = bgcolor;}
              if (e & 8) {*dptr++ = fgcolor; *dptr++ = fgcolor;}
              else {*dptr++ = bgcolor; *dptr++ = bgcolor;}
              if (e & 4) {*dptr++ = fgcolor; *dptr++ = fgcolor;}
              else {*dptr++ = bgcolor; *dptr++ = bgcolor;}
              if (e & 2) {*dptr++ = fgcolor; *dptr++ = fgcolor;}
              else {*dptr++ = bgcolor; *dptr++ = bgcolor;}
              if (e & 1) {*dptr++ = fgcolor; *dptr++ = fgcolor;}
              else {*dptr++ = bgcolor; *dptr++ = bgcolor;}
              dptr += gfx_screen->pitch - fontwidth;
              break;

              case 3:
              if (scanlines)
              {
                *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;
                *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;
                *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;
                *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;
                *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;
                *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;
                *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;
                *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;
              }
              else
              {
                if (e & 128) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 64) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 32) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 16) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 8) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 4) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 2) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 1) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
              }
              dptr += gfx_screen->pitch - fontwidth;
              if (e & 128) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
              else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
              if (e & 64) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
              else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
              if (e & 32) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
              else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
              if (e & 16) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
              else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
              if (e & 8) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
              else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
              if (e & 4) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
              else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
              if (e & 2) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
              else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
              if (e & 1) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
              else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
              dptr += gfx_screen->pitch - fontwidth;
              if (e & 128) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
              else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
              if (e & 64) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
              else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
              if (e & 32) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
              else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
              if (e & 16) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
              else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
              if (e & 8) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
              else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
              if (e & 4) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
              else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
              if (e & 2) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
              else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
              if (e & 1) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
              else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
              dptr += gfx_screen->pitch - fontwidth;
              break;

              case 4:
              if (scanlines)
              {
                *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;
                *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;
                *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;
                *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;
                *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;
                *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;
                *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;
                *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;
                dptr += gfx_screen->pitch - fontwidth;
                if (e & 128) {*dptr++ = bgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 64) {*dptr++ = bgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 32) {*dptr++ = bgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 16) {*dptr++ = bgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 8) {*dptr++ = bgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 4) {*dptr++ = bgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 2) {*dptr++ = bgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 1) {*dptr++ = bgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                dptr += gfx_screen->pitch - fontwidth;
                if (e & 128) {*dptr++ = bgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 64) {*dptr++ = bgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 32) {*dptr++ = bgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 16) {*dptr++ = bgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 8) {*dptr++ = bgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 4) {*dptr++ = bgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 2) {*dptr++ = bgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 1) {*dptr++ = bgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                dptr += gfx_screen->pitch - fontwidth;
                if (e & 128) {*dptr++ = bgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 64) {*dptr++ = bgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 32) {*dptr++ = bgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 16) {*dptr++ = bgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 8) {*dptr++ = bgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 4) {*dptr++ = bgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 2) {*dptr++ = bgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 1) {*dptr++ = bgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                dptr += gfx_screen->pitch - fontwidth;
              }
              else
              {
                if (e & 128) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 64) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 32) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 16) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 8) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 4) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 2) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 1) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                dptr += gfx_screen->pitch - fontwidth;
                if (e & 128) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 64) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 32) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 16) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 8) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 4) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 2) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 1) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                dptr += gfx_screen->pitch - fontwidth;
                if (e & 128) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 64) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 32) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 16) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 8) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 4) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 2) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 1) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                dptr += gfx_screen->pitch - fontwidth;
                if (e & 128) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 64) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 32) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 16) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 8) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 4) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 2) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                if (e & 1) {*dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor; *dptr++ = fgcolor;}
                else {*dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor; *dptr++ = bgcolor;}
                dptr += gfx_screen->pitch - fontwidth;
              }
              break;
            }
          }
        }
      }
      sptr++;
      cmpptr++;
    }
  }

  // Redraw mouse if text was redrawn
  if (regionschanged && !hidemouse)
  {
    int sy = mousepixely / fontheight;
    int ey = (mousepixely + mousesizey - 1) / fontheight;
    if (ey >= consoleheight) ey = consoleheight - 1;

    gfx_drawsprite(mousepixelx, mousepixely, 0x1);
    for (y = sy; y <= ey; y++)
      region[y] = 1;
  }

  // Store current mouse position as old
  oldmousepixelx = mousepixelx;
  oldmousepixely = mousepixely;

  // Redraw changed screen regions
  gfx_unlock();
  for (y = 0; y < consoleheight; y++)
  {
    if (region[y])
    {
      SDL_UpdateRect(gfx_screen, 0, y * fontheight, consolewidth * fontwidth, fontheight);
      region[y] = 0;
    }
  }

  if (win_fullscreen) gfx_fullscreenflip();
}

void getkey(void)
{
  int c;
  win_asciikey = 0;
  cursorflashdelay += win_getspeed(50);

  prevmouseb = mouseb;

  mou_getpos(&mousepixelx, &mousepixely);
  mouseb = mou_getbuttons();
  mousex = mousepixelx / fontwidth;
  mousey = mousepixely / fontheight;

  if (mouseb) mouseheld++;
  else mouseheld = 0;

  key = win_asciikey;
  rawkey = 0;
  for (c = 0; c < MAX_KEYS; c++)
  {
    if (win_keytable[c])
    {
      if ((c != KEY_LEFTSHIFT) && (c != KEY_RIGHTSHIFT) &&
          (c != KEY_CTRL) && (c != KEY_RIGHTCTRL))
      {
        rawkey = c;
        win_keytable[c] = 0;
        break;
      }
    }
  }

  shiftpressed = win_keystate[KEY_LEFTSHIFT] || win_keystate[KEY_RIGHTSHIFT];
  ctrlpressed  = win_keystate[KEY_LEFTCTRL]  || win_keystate[KEY_RIGHTCTRL];
  altpressed   = win_keystate[KEY_ALT];

  if (rawkey == SDLK_KP_ENTER)
  {
    key = KEY_ENTER;
    rawkey = SDLK_RETURN;
  }

  if (rawkey == SDLK_KP0) key = '0';
  if (rawkey == SDLK_KP1) key = '1';
  if (rawkey == SDLK_KP2) key = '2';
  if (rawkey == SDLK_KP3) key = '3';
  if (rawkey == SDLK_KP4) key = '4';
  if (rawkey == SDLK_KP5) key = '5';
  if (rawkey == SDLK_KP6) key = '6';
  if (rawkey == SDLK_KP7) key = '7';
  if (rawkey == SDLK_KP8) key = '8';
  if (rawkey == SDLK_KP9) key = '9';
}
