#ifndef GCONSOLE_H
#define GCONSOLE_H

#define HOLDDELAY 24
#define DOUBLECLICKDELAY 15

#define FONT_WIDTH  8
#define FONT_HEIGHT 9

#define BOX_H  '\x84'
#define BOX_V  '\x83'
#define BOX_TL '\x89'
#define BOX_TR '\x8A'
#define BOX_BL '\x8B'
#define BOX_BR '\x8C'

int initscreen(void);
void closescreen(void);
void clearscreen(void);
void fliptoscreen(void);
void printtext(int x, int y, int color, const char *text);
void printtextc(int y, int color, const char *text);
void printtextcp(int cp, int y, int color, const char *text);
void printblank(int x, int y, int length);
void printblankc(int x, int y, int color, int length);
void drawbox(int x, int y, int color, int sx, int sy);
void printbg(int x, int y, int color, int length);
void getkey(void);

#ifndef GCONSOLE_C
extern int key, rawkey, shiftpressed, altpressed, cursorflashdelay;
extern int mouseb, prevmouseb;
extern int mouseheld;
extern int mousex, mousey;
extern unsigned bigwindow;
#endif

#endif
