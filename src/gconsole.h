#ifndef GCONSOLE_H
#define GCONSOLE_H

#define HOLDDELAY 24
#define DOUBLECLICKDELAY 15

#define FONT_WIDTH  8
#define FONT_HEIGHT 9

#define STR_UP     "\x7F"
#define STR_DOWN   "\x80"
#define STR_LEFT   "\x81"
#define STR_RIGHT  "\x82"
#define STR_PM     "\xB1"
#define CHAR_BOXV  '\x83'
#define CHAR_BOXH  '\x84'
#define CHAR_BOXTL '\x89'
#define CHAR_BOXTR '\x8A'
#define CHAR_BOXBL '\x8B'
#define CHAR_BOXBR '\x8C'
#define CHAR_EL    '\x97'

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
extern bool hidemouse, hidemousenow;
extern int key, rawkey, shiftpressed, ctrlpressed, altpressed, cursorflashdelay;
extern int mouseb, prevmouseb;
extern int mouseheld;
extern int mousex, mousey;
extern unsigned bigwindow;
#endif

#endif
