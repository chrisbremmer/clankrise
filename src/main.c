/* Clankrise. A tiny wrecking crew on the night shift. */
#include <gb/gb.h>
#include <gb/cgb.h>
#include <stdint.h>

typedef uint8_t byte;
#define CYAN 1
#define PINK 2
#define GOLD 3
#define HEAT 4
#define STEEL 5
#define SKY 6
#define LIT 7
#define FLIP 32
#define TOP 24
#define FUEL 18

/* Signwork, lettering, the little rigger and the setting sun.
   0..31 scaffold, 32..90 lettering, 91..126 logo, 128..146 sprites. */
static const byte art[] = {
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    255,0,137,68,137,100,137,0,255,0,237,100,137,100,137,0,
    0,0,66,56,122,56,66,56,0,0,122,0,122,0,0,0,
    7,0,7,8,7,8,247,8,247,40,215,40,247,8,247,8,
    0,0,0,0,0,16,56,16,0,16,0,0,0,0,0,0,
    0,0,0,127,127,127,127,0,64,0,64,0,64,0,64,0,
    64,0,64,0,64,0,64,0,127,0,0,127,127,0,0,0,
    0,0,0,255,255,255,255,0,0,0,0,56,28,28,14,14,
    63,0,127,63,252,124,192,120,192,113,192,99,192,99,192,99,
    252,0,254,252,63,62,1,30,1,142,1,198,1,198,1,198,
    192,96,192,96,192,99,192,99,192,99,192,99,64,63,63,0,
    1,6,1,6,1,198,1,198,1,198,1,198,2,252,252,0,
    63,0,127,63,224,96,192,96,192,99,192,99,192,99,192,96,
    252,0,254,252,31,30,1,14,1,198,1,198,1,198,1,14,
    192,96,192,99,192,99,192,99,192,96,192,96,64,63,63,0,
    1,14,1,198,1,198,1,198,1,14,1,30,2,252,252,0,
    14,14,28,28,0,56,0,0,255,0,0,255,255,0,0,0,
    0,0,0,255,255,255,255,0,0,0,12,60,12,60,12,60,
    12,60,12,60,12,60,0,0,255,0,0,255,255,0,0,0,
    0,0,1,1,1,1,1,3,1,3,127,127,63,63,31,31,
    0,0,128,128,128,128,128,192,128,192,252,254,248,252,240,248,
    11,15,1,15,0,15,1,14,0,28,0,24,0,16,0,0,
    192,240,128,240,0,240,128,112,0,56,0,24,0,8,0,0,
    0,0,0,0,0,192,192,240,240,60,60,15,15,3,3,0,
    126,0,0,126,255,0,153,102,153,102,255,0,0,126,126,0,
    0,0,0,0,0,0,0,0,0,0,0,0,255,0,0,255,
    0,0,0,0,0,0,255,0,0,255,126,255,0,255,255,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,120,120,252,252,198,254,130,254,130,254,255,0,0,255,
    0,0,16,0,56,16,116,24,240,60,226,124,193,126,0,255,
    0,0,0,0,0,0,32,0,114,32,229,50,201,118,0,255,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    48,48,48,48,48,48,48,48,48,48,0,0,48,48,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    16,16,16,16,124,124,124,124,56,56,108,108,68,68,0,0,
    0,0,16,16,16,16,124,124,16,16,16,16,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,124,124,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    4,4,12,12,8,8,24,24,48,48,32,32,96,96,0,0,
    56,56,108,108,108,108,108,108,108,108,108,108,56,56,0,0,
    16,16,48,48,112,112,48,48,48,48,48,48,120,120,0,0,
    120,120,12,12,12,12,56,56,96,96,96,96,124,124,0,0,
    120,120,12,12,12,12,56,56,12,12,12,12,120,120,0,0,
    24,24,56,56,120,120,88,88,124,124,24,24,24,24,0,0,
    124,124,96,96,96,96,120,120,12,12,12,12,120,120,0,0,
    56,56,96,96,96,96,120,120,108,108,108,108,56,56,0,0,
    124,124,12,12,12,12,24,24,48,48,48,48,48,48,0,0,
    56,56,108,108,108,108,56,56,108,108,108,108,56,56,0,0,
    56,56,108,108,108,108,60,60,12,12,12,12,56,56,0,0,
    0,0,48,48,48,48,0,0,48,48,48,48,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    8,8,24,24,48,48,96,96,48,48,24,24,8,8,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    64,64,96,96,48,48,24,24,48,48,96,96,64,64,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    56,56,108,108,108,108,124,124,108,108,108,108,108,108,0,0,
    120,120,108,108,108,108,120,120,108,108,108,108,120,120,0,0,
    60,60,96,96,96,96,96,96,96,96,96,96,60,60,0,0,
    120,120,108,108,108,108,108,108,108,108,108,108,120,120,0,0,
    124,124,96,96,96,96,120,120,96,96,96,96,124,124,0,0,
    124,124,96,96,96,96,120,120,96,96,96,96,96,96,0,0,
    60,60,96,96,96,96,108,108,108,108,108,108,60,60,0,0,
    108,108,108,108,108,108,124,124,108,108,108,108,108,108,0,0,
    120,120,48,48,48,48,48,48,48,48,48,48,120,120,0,0,
    28,28,12,12,12,12,12,12,12,12,108,108,56,56,0,0,
    108,108,108,108,120,120,112,112,120,120,108,108,108,108,0,0,
    96,96,96,96,96,96,96,96,96,96,96,96,124,124,0,0,
    68,68,108,108,124,124,84,84,68,68,68,68,68,68,0,0,
    68,68,100,100,116,116,124,124,92,92,76,76,68,68,0,0,
    56,56,108,108,108,108,108,108,108,108,108,108,56,56,0,0,
    120,120,108,108,108,108,120,120,96,96,96,96,96,96,0,0,
    56,56,108,108,108,108,108,108,108,108,120,120,60,60,0,0,
    120,120,108,108,108,108,120,120,120,120,108,108,108,108,0,0,
    60,60,96,96,96,96,56,56,12,12,12,12,120,120,0,0,
    124,124,48,48,48,48,48,48,48,48,48,48,48,48,0,0,
    108,108,108,108,108,108,108,108,108,108,108,108,56,56,0,0,
    108,108,108,108,108,108,108,108,108,108,56,56,16,16,0,0,
    68,68,68,68,68,68,84,84,84,84,124,124,40,40,0,0,
    108,108,108,108,56,56,16,16,56,56,108,108,108,108,0,0,
    108,108,108,108,108,108,56,56,48,48,48,48,48,48,0,0,
    124,124,12,12,24,24,48,48,96,96,96,96,124,124,0,0,
    15,15,15,15,127,126,127,126,127,126,127,126,127,126,1,126,
    255,255,255,255,255,0,255,0,0,0,0,0,0,0,0,0,
    127,126,127,126,127,126,127,126,127,126,127,126,127,126,1,126,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    15,15,15,15,127,126,127,126,127,126,127,126,127,127,0,127,
    252,248,252,248,255,63,255,63,63,63,63,63,255,255,0,255,
    120,112,120,112,127,126,127,126,127,127,127,127,127,127,0,127,
    7,7,7,7,7,7,7,7,231,199,231,199,255,255,0,255,
    127,126,127,126,127,126,127,126,127,127,127,127,127,127,0,127,
    63,63,63,63,63,63,63,63,255,248,255,248,252,192,60,192,
    127,127,127,127,127,126,127,126,127,126,127,126,127,127,0,127,
    252,248,252,248,255,63,255,63,63,63,63,63,255,248,7,248,
    127,127,127,127,127,15,63,15,15,15,15,15,15,15,0,15,
    252,248,252,248,252,192,252,192,224,192,224,192,224,192,32,192,
    15,15,15,15,127,126,127,126,127,126,127,126,127,15,48,15,
    255,255,255,255,255,0,255,0,0,0,0,0,252,248,4,248,
    127,127,127,127,127,126,127,126,127,126,127,126,127,127,0,127,
    255,255,255,255,255,0,255,0,0,0,0,0,252,248,4,248,
    1,126,1,126,1,126,1,126,112,15,48,15,15,0,7,0,
    0,0,0,0,0,0,0,0,0,255,0,255,255,0,255,0,
    1,126,1,126,1,126,1,126,0,127,0,127,127,0,63,0,
    0,0,0,0,0,0,0,0,0,255,0,255,255,0,255,0,
    1,126,1,126,1,126,1,126,1,126,1,126,127,0,63,0,
    192,63,192,63,0,63,0,63,0,63,0,63,63,0,31,0,
    14,113,14,113,9,112,8,112,8,112,8,112,120,0,56,0,
    0,255,0,255,192,63,192,63,56,7,24,7,7,0,3,0,
    0,127,0,127,1,126,1,126,1,126,1,126,127,0,63,0,
    4,248,4,248,192,63,192,63,0,63,0,63,63,0,31,0,
    0,127,0,127,1,126,1,126,1,126,1,126,127,0,63,0,
    4,248,4,248,192,63,192,63,0,63,0,63,63,0,31,0,
    0,15,0,15,0,15,0,15,0,127,0,127,127,0,63,0,
    32,192,32,192,32,192,32,192,4,248,4,248,252,0,252,0,
    15,0,7,0,0,0,0,0,0,127,0,127,127,0,63,0,
    192,63,192,63,0,63,0,63,7,248,7,248,252,0,252,0,
    1,126,1,126,1,126,1,126,0,127,0,127,127,0,63,0,
    252,0,252,0,0,0,0,0,0,255,0,255,255,0,255,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    1,0,6,1,9,7,19,15,22,15,32,31,32,31,127,0,
    255,0,60,255,219,189,90,189,90,189,66,189,66,189,255,0,
    128,0,96,128,144,224,8,240,8,240,4,248,4,248,254,0,
    95,63,127,0,47,16,47,17,47,17,47,17,31,0,6,1,
    255,255,255,0,255,0,255,129,255,129,255,129,255,0,255,0,
    242,252,254,0,244,8,244,136,244,136,244,136,248,0,96,128,
    6,1,11,5,10,5,15,0,1,0,2,1,4,3,7,0,
    0,255,255,60,255,56,0,255,255,0,195,0,66,129,195,0,
    96,128,208,160,80,160,240,0,128,0,64,128,32,192,224,0,
    62,0,91,60,137,126,129,126,135,120,65,62,62,0,0,0,
    60,0,66,60,90,60,126,0,66,60,90,60,126,0,0,0,
    0,0,16,16,16,16,124,124,40,56,16,16,0,0,0,0,
    124,0,194,124,196,56,78,48,142,124,228,24,40,16,48,0,
    0,0,36,36,36,36,24,60,24,60,0,24,0,16,0,0,
    0,0,24,24,60,60,102,102,195,195,24,24,60,60,102,102,
    16,16,24,24,28,28,30,30,28,28,24,24,16,16,0,0,
    0,0,102,102,60,60,24,24,60,60,102,102,0,0,0,0,
    255,0,255,0,255,0,255,0,255,0,255,0,255,0,255,0,
    255,0,255,0,255,0,255,60,255,0,255,0,255,0,255,0,
    0,255,0,255,0,255,0,255,0,255,0,255,0,255,0,255,
    0,0,0,255,255,255,255,0,0,0,0,60,60,60,24,60,
    24,60,60,60,0,60,0,0,255,0,0,255,255,0,0,0,
    0,0,0,255,255,255,255,0,0,0,36,24,90,60,165,102,
    165,102,90,60,36,24,0,0,255,0,0,255,255,0,0,0,
    0,0,0,0,0,0,3,3,7,7,15,15,31,31,31,31,
    7,7,63,63,255,255,255,255,255,255,255,255,255,255,255,255,
    224,224,252,252,255,255,255,255,255,255,255,255,255,255,255,255,
    0,0,0,0,0,0,192,192,224,224,240,240,248,248,248,248,
    63,63,63,63,127,127,127,127,127,127,255,255,0,255,0,255,
    255,255,255,255,255,255,255,255,255,255,255,255,0,255,0,255,
    255,255,255,255,255,255,255,255,255,255,255,255,0,255,0,255,
    252,252,252,252,254,254,254,254,254,254,255,255,0,255,0,255,
    0,255,0,255,0,255,0,127,0,0,127,0,63,0,63,0,
    0,255,0,255,0,255,0,255,0,0,255,0,255,0,255,0,
    0,255,0,255,0,255,0,255,0,0,255,0,255,0,255,0,
    0,255,0,255,0,255,0,254,0,0,254,0,252,0,252,0,
    31,0,0,0,15,0,0,0,3,0,0,0,0,0,0,0,
    255,0,0,0,255,0,0,0,255,0,255,0,63,0,7,0,
    255,0,0,0,255,0,0,0,255,0,255,0,252,0,224,0,
    248,0,0,0,240,0,0,0,192,0,0,0,0,0,0,0,
    0,0,60,0,102,24,219,60,189,126,153,126,195,60,255,0,
    255,0,129,126,255,126,255,0,0,0,0,0,0,0,0,0,
    0,0,24,0,40,16,72,48,129,126,72,48,40,16,24,0,
    0,0,126,0,129,126,189,126,189,126,129,126,126,0,0,0,
    0,0,0,0,60,0,90,60,90,60,66,60,126,0,0,0,
    0,0,0,127,127,127,127,0,64,0,64,7,71,7,67,3,
    67,3,71,7,64,7,64,0,127,0,0,127,127,0,0,0,
    0,0,0,127,127,127,127,0,64,0,70,6,70,6,70,6,
    70,6,70,6,70,6,64,0,127,0,0,127,127,0,0,0,
    0,0,0,0,0,0,60,60,60,126,195,60,126,0,0,0,
    0,0,0,0,128,0,196,128,170,196,190,196,29,238,0,255,
    0,0,32,0,112,32,114,32,213,98,203,118,205,246,0,255,
    0,0,0,0,0,0,0,0,0,0,0,0,0,16,255,0,
    0,0,0,0,0,0,0,0,0,0,0,0,127,0,159,127,
    0,0,0,0,0,0,0,0,0,0,240,0,255,0,24,255,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    102,0,255,102,255,126,255,126,126,60,60,24,24,0,0,0,
    0,0,16,16,48,48,124,124,24,24,16,16,0,0,0,0,
    60,0,90,60,66,60,126,0,66,60,90,60,126,0,60,0,
    0,0,40,16,40,16,68,56,186,124,68,56,40,16,40,16,
    0,0,0,0,0,0,16,16,0,16,0,0,0,0,0,0,
    0,0,0,0,40,16,68,56,186,124,186,124,68,56,56,0,
    0,0,127,0,128,127,255,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,16,0,16,0,
    0,0,0,0,0,0,56,0,0,56,56,0,16,0,16,0,
    16,0,56,0,56,0,0,56,124,0,254,0,255,0,255,0,
    255,0,255,48,207,48,255,0,255,0,255,4,251,4,255,0,
};

static const palette_color_t wall[] = {
    RGB(2,2,6), RGB(4,5,10), RGB(8,10,16), RGB(30,30,27),
    RGB(2,3,7), RGB(1,12,18), RGB(5,28,29), RGB(27,31,30),
    RGB(2,3,7), RGB(15,4,15), RGB(31,11,21), RGB(31,26,27),
    RGB(2,2,6), RGB(17,6,6), RGB(31,20,3), RGB(31,30,17),
    RGB(2,2,6), RGB(17,3,7), RGB(31,8,5), RGB(31,23,8),
    RGB(2,2,6), RGB(5,6,12), RGB(10,11,18), RGB(17,14,25),
    RGB(7,5,15), RGB(10,7,17), RGB(19,9,19), RGB(23,16,26),
    RGB(3,3,9), RGB(7,6,14), RGB(14,9,18), RGB(27,14,12)
};
static const palette_color_t enamel[] = {
    0,RGB(1,1,4),RGB(31,17,1),RGB(31,31,26),
    0,RGB(1,1,4),RGB(4,24,26),RGB(22,31,29),
    0,RGB(1,1,4),RGB(30,6,18),RGB(31,23,28),
    0,RGB(1,1,4),RGB(31,15,1),RGB(31,30,11),
    0,RGB(2,1,3),RGB(31,4,3),RGB(31,20,6)
};

/* The top story is a shutdown switch. A star pays only on a leap. */
static const byte grips[] = {
    0,1,2,1,2,2,1,2,1, 1,2,2,1,2,1,1,2, 1,2,1,2,2,1,1,2
};
static const byte prizes[] = {
    0,0,0,1,0,0,0,1,0, 0,1,0,0,0,1,0,0, 0,1,0,0,0,1,0,0
};
static const uint16_t notes[] = {
    1547,1651,1714,1798,1849,1881,1923,1949,1965
};
static const byte hop[] = {
    0,0,0,0,0,1,3,7,12,16,20,23,24,24,24,24
};
static const byte jump[] = {
    0,0,0,0,0,0,0,0,0,1,3,6,10,15,21,28,35,40,44,47,48,48,48,48
};
static const palette_color_t dusk[] = {
    RGB(7,5,15),RGB(10,7,17),RGB(19,9,19),RGB(23,16,26),
    RGB(5,6,15),RGB(6,9,18),RGB(11,14,23),RGB(20,18,29),
    RGB(12,5,16),RGB(15,7,17),RGB(20,10,17),RGB(26,17,21)
};
static const palette_color_t beacon[] = {
    RGB(12,5,16),RGB(22,7,10),RGB(31,17,4),RGB(31,29,16)
};
static const byte skyline[] = {
    5,3,7,7,6,5,4,3,2,4,3,4,5,4,6,4,5,7,6,7
};

static byte field[20],paint[20],frame,was,keys,hit;
static byte story,stars,seconds,part,side,leap,moving,miss,bonus;
static byte best,record,quake,pending,buffer,offset;


static void chime(byte n,byte v) {
    uint16_t hz=notes[n];
    NR21_REG=0x80;
    NR22_REG=v;
    NR23_REG=(byte)hz;
    NR24_REG=0x80u | (byte)(hz>>8);
}
static void crunch(byte pitch,byte v) {
    NR41_REG=0;
    NR42_REG=v;
    NR43_REG=pitch;
    NR44_REG=0x80;
}
static void sample(void) {
    vsync();
    ++frame;
    keys=joypad();
    hit=keys & ~was;
    was=keys;
}
static void row(byte y) {
    set_bkg_tiles(0,y,20,1,field);
    VBK_REG=1;
    set_bkg_tiles(0,y,20,1,paint);
    VBK_REG=0;
}
static void clearline(void) {
    byte i;
    for(i=0;i<20;i++)field[i]=paint[i]=0;
}
static void letter(byte x,byte y,byte t,byte pal) {
    set_bkg_tile_xy(x,y,t);
    set_bkg_attribute_xy(x,y,pal);
}
static void print(byte x,byte y,const char *s,byte pal) {
    while(*s)letter(x++,y,*s++,pal);
}
static void obj(byte id,byte x,byte y,byte t,byte p) {
    set_sprite_tile(id,t);
    set_sprite_prop(id,p);
    move_sprite(id,x+8,y+16);
}
static void hide(byte start,byte end) {
    while(start<end)hide_sprite(start++);
}
static void prepare(void) {
    DISPLAY_OFF;
    HIDE_WIN;
    HIDE_SPRITES;
    hide(0,40);
    move_bkg(0,0);
    clearline();
}
static void reveal(void) {
    SHOW_SPRITES;
    SHOW_BKG;
    DISPLAY_ON;
}

/* Bot origin at the middle of the visor. */
static void bot(byte x,byte y,byte color) {
    byte i,dx=x-12,dy=y-12;
    for(i=0;i<9;i++) {
        obj(i,dx,dy,128+i,color);
        dx+=8;
        if(i==2 || i==5) {
            dy+=8;
            dx=x-12;
        }
    }
    if((frame&127)<6 || miss) {
        obj(9,x-4,y-4,146,color);
    } else hide_sprite(9);
}
static void glow(byte x,byte y,byte k) {
    byte i;
    for(i=0;i<4;i++)obj(25+i,x+((i&1)?k:-k),y+((i&2)?k:-k),139,3);
}
static void marquee(void) {
    byte x,y;
    for(y=0;y<18;y++){
        clearline();
        if(y<11){
            for(x=0;x<20;x++) {
                if(y>=11-skyline[x]){
                    field[x]=y==11-skyline[x]?3:((x+y)&1?2:1);
                    paint[x]=x&1?STEEL:LIT;
                } else {
                    field[x]=((x*11+y*7)%19==0)?4:0;
                    paint[x]=SKY;
                }
            }
            if(y>=5 && y<9)for(x=8;x<12;x++){
                field[x]=152+(y-5)*4+x-8;
                paint[x]=GOLD;
            }
        }
        if(y==1 || y==2){
            for(x=1;x<19;x++){
                field[x]=91+(y-1)*18+x-1;
                paint[x]=x<=10?GOLD:CYAN;
            }
        }
        if(y==10)for(x=0;x<20;x++){
            field[x]=26;
            paint[x]=x&1?GOLD:STEEL;
        }
        row(y);
    }
    print(2,4,"HIT ROOF SWITCH!",0);
    print(1,11,"A LEFT",CYAN);
    print(12,11,"B RIGHT",PINK);
    print(1,12,"UP + HAND   LEAP 2",0);
    print(1,13,"LEAP TO * FOR TIME",GOLD);
    print(5,15,"START  RUN",GOLD);
    print(4,17,"BEAT THE FIRE",PINK);
}
static void intro(void) {
    byte dy;
    prepare();
    marquee();
    reveal();
    do {
        sample();
        dy=(frame&32)?0:2;
        bot(80,60+dy,0);
        obj(10,59,57+dy,137,CYAN);
        obj(11,93,57+dy,137,PINK|FLIP);
        obj(12,68,71+dy,141,HEAT);
        obj(13,84,71+dy,141,HEAT);
        obj(14,27+(frame>>3&1)*2,120,143,GOLD);
        obj(15,125-(frame>>3&1)*2,120,143,GOLD|FLIP);
        glow(76,56+dy,16+(frame>>2&3));
        if(frame==2)chime(0,0x92);
        if(frame==10)chime(2,0x92);
        if(frame==18)chime(4,0x94);
    } while(!(hit&(J_START|J_A|J_B)));
}


static void sign(byte n,byte p,byte hand) {
    byte x,j,c,base,flip=hand==PINK?FLIP:0;
    for(j=0;j<8;j++) {
        x=flip?19-j:j;
        c=hand|flip;
        if(j<2)base=j?2:24;
        else if(j==2)base=5+p;
        else if(j<6) {
            if(prizes[n] && j>=4) {
                base=19+p*2+(flip?5-j:j-4);
                c=GOLD;
            } else {
                switch(n&3) {
                    case 0:base=148+p;break;
                    case 1:base=p?16:7;break;
                    case 2:base=150+p;break;
                    default:base=17+p;break;
                }
            }
        } else {
            base=(flip?12:8)+2*p+(flip?7-j:j-6);
            c=hand;
        }
        field[x]=base;
        paint[x]=c;
    }
}
/* Three tile rows per story. Stream into the map ahead of the camera. */
static void draw(byte n,byte p) {
    byte x,seed,h;
    byte y=(11-3*n+p)&31;
    seed=n*7+p*3;
    for(x=0;x<20;x++) {
        h=x<10?x:19-x;
        if(h<2) {
            field[x]=h?2:24;
            paint[x]=STEEL;
        } else if(h<4+((n+(x>9))&1)) {
            field[x]=((seed+x)&3)?1:2;
            paint[x]=((seed+x)&2)?LIT:STEEL;
        } else {
            if(h<=6 && (n+x/10)%4) {
                if((n+x/10)%4==3) {
                    if(p==0)field[x]=h==5?192:0;
                    else if(p==1)field[x]=h==5?193:0;
                    else field[x]=194;
                } else field[x]=194;
            } else field[x]=((x+seed)&7)?0:4;
            paint[x]=SKY;
        }
    }
    if(n<=TOP && p<2){
        if(n==0){
            sign(0,p,CYAN);
            sign(0,p,PINK);
        } else sign(n,p,grips[n]);
        if(n==TOP){
            for(x=0;x<10;x++){
                field[x]=" SHUTDOWN "[x];
                paint[x]=GOLD;
            }
            field[10]=168+p;
            field[11]=168+p;
            paint[10]=paint[11]=HEAT;
            if(p)for(x=0;x<10;x++)field[x]=26;
        }
    }
    if(n>TOP){
        for(x=0;x<20;x++){
            field[x]=((x+seed)&7)?0:4;
            paint[x]=SKY;
        }
        if(n==TOP+2 || (n==TOP+1 && !p)){
            byte r=n==TOP+2?p:3;
            for(x=8;x<12;x++){
                field[x]=152+4*r+x-8;
                paint[x]=STEEL;
            }
        }
        if(n==TOP+1 && p==2) {
            for(x=0;x<20;x++){field[x]=26;paint[x]=GOLD;}
        }
    }
    if(n>=15 && n<=TOP)for(x=0;x<20;x++){
        if(paint[x]==STEEL)paint[x]=LIT;
    }
    row(y);
}
static void hudline(byte y,const char *s,byte pal) {
    byte i,buttons=y==3 && s[0]==' ' && s[1]=='A';
    for(i=0;i<20;i++){
        field[i]=*s?*s++:' ';
        paint[i]=buttons?(i<10?CYAN:PINK):pal;
    }
    set_win_tiles(0,y,20,1,field);
    VBK_REG=1;
    set_win_tiles(0,y,20,1,paint);
    VBK_REG=0;
}
static void digits(byte x,byte v){
    set_win_tile_xy(x,1,'0'+v/10);
    set_win_tile_xy(x+1,1,'0'+v%10);
}
static void stats(void) {
    digits(1,story);
    digits(16,seconds);
    set_win_tile_xy(10,1,'0'+stars);
}
static void fuse(void) {
    byte i;
    for(i=0;i<20;i++){
        if(i==0 || i==19)field[i]=24;
        else if(i<=seconds)field[i]=26;
        else field[i]=178+((frame+i)&1);
        paint[i]=i>seconds || seconds<=5?HEAT:GOLD;
    }
    set_win_tiles(0,0,20,1,field);
    VBK_REG=1;
    set_win_tiles(0,0,20,1,paint);
    VBK_REG=0;
}
static void setup(void) {
    byte i,p;
    prepare();
    set_bkg_palette(SKY,1,dusk);
    set_bkg_palette(STEEL,1,wall+20);
    for(i=0;i<8;i++)for(p=0;p<3;p++)draw(i,p);
    story=stars=side=leap=moving=miss=bonus=quake=buffer=offset=0;
    seconds=FUEL;
    part=60;
    move_win(7,112);
    hudline(1," 00/24   *0/6   18S",0);
    hudline(2,"",0);
    hudline(3," A LEFT     B RIGHT",CYAN);
    VBK_REG=1;
    set_win_tile_xy(9,1,GOLD);
    VBK_REG=0;
    fuse();
    SHOW_WIN;
    reveal();
    chime(1,0x93);
}
static void action(byte command) {
    byte n;
    side=(command&J_A)?CYAN:PINK;
    leap=((command&J_UP) && story<TOP-1)?1:0;
    n=story+1+leap;
    if(n>TOP || grips[n]!=side || (command&(J_A|J_B))==(J_A|J_B)){
        miss=24;
        quake=7;
        crunch(0x52,0xc3);
        if(seconds>1+2*leap)seconds-=1+2*leap;
        else seconds=0;
        fuse();
        stats();
        hudline(3,leap?"  MISSED LEAP  -3S":"  MISSED GRIP  -1S",HEAT);
    } else {
        moving=1;
        chime(leap?5:2,0x72);
    }
}
static void arrive(void) {
    story+=leap+1;
    if(story==8 || story==9)set_bkg_palette(SKY,1,dusk+4);
    if(story==16 || story==17){
        set_bkg_palette(SKY,1,dusk+8);
        set_bkg_palette(STEEL,1,beacon);
    }
    moving=offset=0;
    quake=3;
    crunch(0x32,0x81);
    if(prizes[story] && leap) {
        ++stars;
        if(seconds<FUEL)++seconds;
        bonus=24;
        chime(7,0xc4);
        hudline(3,"    STAR!   +1S",GOLD);
        fuse();
    } else {
        chime((story%5)+1,0xa2);
    }
    stats();
}
static void hint(void) {
    if(story>=23)hudline(3," B  HIT THE SWITCH",PINK);
    else if(prizes[story+2])hudline(3,grips[story+2]==1?"  UP + A   STAR!":"  UP + B   STAR!",GOLD);
    else if(story<4)hudline(3," A LEFT     B RIGHT",0);
    else hudline(3," UP + HAND   LEAP 2",0);
}
static void step(void) {
    byte i;
    if(!--part) {
        --seconds;
        part=60;
        fuse();
        digits(16,seconds);
        if(seconds<5)chime(0,0x84);
    }
    if(!seconds)return;
    if(quake)--quake;
    if(bonus){
        if(bonus==17)chime(8,0xc4);
        if(!--bonus)hint();
    }
    if(miss){
        if(!--miss)hint();
        return;
    }
    if(hit&(J_A|J_B)){
        pending=keys;
        buffer=8;
    }
    if(moving){
        i=moving-1;
        if(i<3)draw(story+8,i);
        if(leap && i>=3 && i<6)draw(story+9,i-3);
        offset=leap?jump[i]:hop[i];
        if(++moving==(leap?25:17)){
            arrive();
            if(!bonus)hint();
        }
    }
    if(buffer && story<TOP){
        if(!moving){
            action(pending);
            buffer=0;
        } else --buffer;
    }
}
static void rig(void){
    byte x,y,hand,d,t,dx,k,aim,n,elbow,reach;
    byte bob=(frame>>4)&1;
    byte right;
    move_bkg(quake?(quake&1?1:255):0,0-24*story-offset);
    hand=grips[story];
    x=hand==CYAN?73:hand==PINK?87:80;
    y=96+bob;
    if(moving){
        d=leap?48:24;
        t=side==CYAN?73:87;
        if(offset>=(d>>1))x=t;
        else if(moving>=4)x=(x+t)>>1;
        if(offset>0 && offset<d){
            y=96-((offset>(d>>1)?d-offset:offset)>>1);
        }
    }
    if(miss){
        x+=miss&2?2:-2;
        y+=2;
    }
    bot(x,y,miss?HEAT:0);
    obj(10,x-16,y+1,137,CYAN);
    obj(11,x+8,y+1,137,PINK|FLIP);
    hide(12,25);
    if(moving || miss){
        right=side==PINK;
        dx=right?97:55;
        d=leap?48:24;
        if(miss)d=miss>12?18:10;
        else if(moving<5)d=(d>>2)*moving;
        t=92+offset-d;
        obj(9+side,dx,t,137,side|(right?FLIP:0));
        elbow=right?x+6:x-14;
        for(k=0;k<7 && t<y;k++){
            t+=8;
            if(dx<elbow)dx+=2;
            else if(dx>elbow)dx-=2;
            obj(12+k,dx,t,186,side);
        }
        reach=dx>elbow?dx-elbow:elbow-dx;
        if(reach>3)obj(22,(dx+elbow)>>1,y+1,177,side);
        if(reach>9)obj(23,elbow,y+1,177,side);
        if(moving && leap){
            obj(23,x-10,y+11,141,HEAT);
            obj(19,x+2,y+11,141,GOLD);
        }
        if(miss)obj(20,x-4,y-22,144,HEAT);
    } else {
        aim=keys&J_UP && story<TOP-1;
        n=story+aim+1;
        right=grips[n]==PINK;
        dx=right?85:67;
        t=68-24*aim;
        obj(20,dx+(right?bob:-bob),t,143,aim?GOLD|(right?0:FLIP):grips[n]|(right?0:FLIP));
        if(story<TOP-1 && prizes[story+2]){
            obj(21,grips[story+2]==1?25:127,43+bob,139,GOLD);
        }
    }
    if(bonus)glow(x-4,y-5,26-bonus);
    else hide(25,29);
    /* Rising cinders make the burning fuse visible below the robot. */
    for(k=0;k<6;k++){
        t=(frame+9*k)&31;
        dx=146-8*k-(t>>2);
        if(18-k>seconds)obj(30+k,dx,108-t,t<8?189:188,HEAT);
        else hide_sprite(30+k);
    }
    if(seconds<=6){
        for(k=0;k<4;k++)obj(36+k,8+10*k,104+((frame+k*3)&3),141,HEAT);
    } else hide(36,40);
}


static void values(byte x,byte y,byte v,byte p){
    letter(x,y,'0'+v/10,p);
    letter(x+1,y,'0'+v%10,p);
}
static void finish(void) {
    byte i,k,win=story==TOP;
    hide(0,40);
    if(win){
        print(0,(11-3*TOP)&31," POWER OFF",CYAN);
        letter(10,(11-3*TOP)&31,28,CYAN);
        letter(11,(11-3*TOP)&31,28,CYAN);
        stats();
    }
    crunch(win?0x25:0x63,0xf6);
    for(i=0;i<28;i++){
        sample();
        move_bkg(i&1?2:254,0-24*story);
        bot(80,win?94-(i>>1):96+i,win?0:HEAT);
        glow(76,92,i);
        if(win && (i&7)==0)chime(3+(i>>3),0xa3);
    }
    if(win && (stars>best || (stars==best && seconds>record))){
        best=stars;
        record=seconds;
    }
    prepare();
    set_bkg_palette(SKY,1,dusk);
    set_bkg_palette(STEEL,1,wall+20);
    for(i=0;i<18;i++) {
        clearline();
        if(i<6)for(k=0;k<20;k++){
            field[k]=i<6-(skyline[k]>>1)?((k*3+i)%7?0:4):1;
            paint[k]=i<6-(skyline[k]>>1)?SKY:STEEL;
        }
        if(i==6 || i==14)for(k=0;k<20;k++) {
            field[k]=win?26:(k&1?29:30);
            paint[k]=win?GOLD:HEAT;
        }
        row(i);
    }
    print(3,1,win?(stars==6?"  ALL STARS!  ":"  ROOF SAVED! "):"   BURNT OUT  ",win?GOLD:HEAT);
    print(2,8,"FLOOR      00/24",0);
    values(13,8,story,0);
    print(2,10,"STARS       0/6",GOLD);
    letter(14,10,'0'+stars,GOLD);
    if(win){
        print(2,9,"LEFT         00S",0);
        values(15,9,seconds,0);
        print(2,12,"BEST   *0    00S",CYAN);
        letter(10,12,'0'+best,CYAN);
        values(15,12,record,CYAN);
    } else print(2,12,"LEAP TO * FOR 1S",CYAN);
    print(3,16,win?"START  REPLAY":"START  RETRY",0);
    reveal();
    chime(win?8:0,0xa6);
    do {
        sample();
        bot(80,35+(frame>>4&1),win?0:HEAT);
        obj(10,60,win?28:38,137,CYAN);
        obj(11,92,win?28:38,137,PINK|FLIP);
        if(win)glow(76,31,12+(frame>>1&7));
        obj(12,12+(frame>>3&1)*2,128,143,GOLD);
    } while(!(hit&(J_START|J_A|J_B)));
}
void main(void) {
    DISPLAY_OFF;
    cpu_fast();
    set_bkg_palette(0,8,wall);
    set_sprite_palette(0,5,enamel);
    set_bkg_data(0,128,art);
    set_sprite_data(128,67,art+2048);
    NR52_REG=0x80;
    NR50_REG=0x77;
    NR51_REG=0xff;
    intro();
    while(1) {
        setup();
        while(story<TOP && seconds){
            sample();
            step();
            if(story<TOP && seconds)rig();
        }
        finish();
    }
}
