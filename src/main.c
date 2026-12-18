/* SPLITWAKE
   An orbital knife fight for Game Boy Color.
   Build with GBDK: lcc -Wm-yC -Wm-ynJAM -o candidate.gbc main.c
*/
#include <gb/gb.h>
#include <gb/cgb.h>
#include <stdint.h>
#include <string.h>

typedef uint8_t u8;
typedef int8_t i8;
typedef uint16_t u16;
typedef int16_t i16;

#define C(h) RGBHTML(0x##h##UL)
#define DEEP C(080c27)
#define WHITE C(fffbe7)
#define AQUA C(58fff4)
#define SUN C(ffcf49)

static const palette_color_t skies[][12] = {
    { DEEP,C(171f46),C(3a4375),C(738ec0),
      DEEP,C(382752),C(743861),C(b96878),
      DEEP,C(17294d),C(244463),C(5795a1) },
    { DEEP,C(1a1649),C(464283),C(966acb),
      DEEP,C(282964),C(364d9a),C(619dd2),
      DEEP,C(241945),C(502965),C(c46887) },
    { DEEP,C(082448),C(29466a),C(4883a5),
      DEEP,C(0a3952),C(176773),C(5ab997),
      DEEP,C(212042),C(513760),C(cf7768) }
};
static const palette_color_t ink[] = {
    DEEP,C(31446d),C(93a5d5),WHITE,
    DEEP,C(143957),C(2ab6e9),AQUA,
    DEEP,C(603451),C(ff7832),SUN,
    DEEP,C(6a2047),C(d42a57),C(ff7891),
    DEEP,C(443369),C(389fee),WHITE
};
static const palette_color_t metal[] = {
    0,C(224ddb),C(4ad7ff),WHITE,
    0,C(de4c23),C(ffac16),C(fff69b),
    0,C(9e1645),C(ff4354),C(ffdf6a),
    0,C(ce006b),C(ff458a),WHITE,
    0,C(007dc5),C(28f4f2),WHITE,
    0,C(5919af),C(c04af8),C(68fff8),
    0,C(f54821),C(ffae33),WHITE,
    0,WHITE,WHITE,WHITE
};

/* Two-bit pixel rows. Leftmost pixel is the high bit on each plane. */
#define PLANE(x) (((x>>21)&128)|((x>>18)&64)|((x>>15)&32)|((x>>12)&16)|((x>>9)&8)|((x>>6)&4)|((x>>3)&2)|(x&1))
#define ROW(x) PLANE(0x##x##UL),PLANE((0x##x##UL>>1))
#define PAIR(x,y) ROW(x),ROW(y)
#define QUAD(a,b,c,d) PAIR(a,b),PAIR(c,d)
#define HALF(a,b,c,d,e,f,g,h) QUAD(a,b,c,d),QUAD(e,f,g,h)
enum {
    SHIP=0, GEM=4, POD=6, RAZOR=8, FIRE=10, DART=12, MINE=16, MASK=20,
    JAW=24, RING=28, CLAW=32, ORB=36, PULSE=38, LANCE=40, PELLET=42,
    STAR=44, BURST=46, SPARK=50, TRAIL=52, DOT=54, DRILL=56, CAP=60, LINK=64
};
static const u8 graphics[] = {
    /* Sleek twin-engine fighter */
    HALF(00000000,00000000,13000000,12300000,12330000,01233300,03122333,03333321),
    HALF(01332333,03122222,01233111,12331000,12310000,13100000,00000000,00000000),
    HALF(00000000,00000000,00000000,00000000,00000000,00000000,33300000,22233330),
    HALF(33333333,22222110,11110000,00000000,00000000,00000000,00000000,00000000),
    /* Blade folded, deployed and cutting */
    HALF(00000000,00000000,00000000,00000000,00000000,30000000,33300000,23333320),
    HALF(12222222,01221100,00110000,00000000,00000000,00000000,00000000,00000000),
    HALF(00000000,00000000,03000000,03300000,02330000,01223000,23222333,33333322),
    HALF(12222111,11122000,00120000,01200000,01000000,00000000,00000000,00000000),
    HALF(00000003,00000032,00000332,00003320,00033210,00332000,03332000,13333210),
    HALF(01233331,00023330,00023300,01233000,02330000,23300000,23000000,30000000),
    /* Exhaust */
    HALF(00000000,00000000,00000000,00000000,00000000,00000012,00001223,01222333),
    HALF(11122233,00000122,00000001,00000000,00000000,00000000,00000000,00000000),
    /* Shrike */
    HALF(00000000,00000000,00000000,00000002,00000222,00001223,00112211,02211122),
    HALF(22333321,01122112,00011222,00000112,00000001,00000000,00000000,00000000),
    HALF(00000000,00000000,00022330,22222100,22211000,21100000,12222100,22111100),
    HALF(11122000,22211100,21100000,22211000,12222100,00011220,00000000,00000000),
    /* Prism */
    HALF(00000001,00000012,00000122,00001231,00012311,00123112,01221123,12211233),
    HALF(12211233,01221123,00122112,00012211,00001221,00000122,00000012,00000001),
    HALF(10000000,21000000,22100000,12210000,11221000,21122100,32112210,33211221),
    HALF(33211221,32112210,21122100,11221000,12210000,22100000,21000000,10000000),
    /* Iris */
    HALF(00000111,00011222,00123211,01231122,01211222,12212211,12121133,12121233),
    HALF(12121233,12121133,12212211,01211222,01221122,00122211,00011222,00000111),
    HALF(11100000,23211000,11222100,22112210,22211210,11221221,33112121,33212121),
    HALF(33212121,33112121,11221221,22211210,22112210,11222100,22211000,11100000),
    /* Serpent */
    HALF(00000000,00000000,00000001,00001122,00012222,00122322,01222233,12212112),
    HALF(22331111,12133121,11001012,10000001,01000112,00112221,00001110,00000000),
    HALF(00000023,00000222,11222221,22221100,22112221,11133111,33312222,21122211),
    HALF(12221122,22112211,11221110,22111000,21112220,11222111,00001122,00000001),
    /* Armoured vertebra */
    HALF(00000000,00000000,00000012,00001223,00112112,01221121,12211223,22112231),
    HALF(12112221,11211223,01121121,00112112,00001222,00000012,00000000,00000000),
    HALF(00000000,00000000,22000000,22210000,11221000,21122110,32112221,12211222),
    HALF(12211221,32112211,21122100,11221000,22210000,11000000,00000000,00000000),
    /* Open talon */
    HALF(00000000,00000011,00011222,00122222,01233221,01222110,12111100,21000000),
    HALF(21000000,12111100,01222110,01233221,00122222,00011222,00000011,00000000),
    HALF(00000000,11110000,22222100,11122210,22111121,12222211,00111221,00011122),
    HALF(00011122,00111221,12222211,22111121,11122210,22222100,11110000,00000000),
    /* Hot enemy round */
    HALF(00000000,00000000,00000000,00000000,00011000,00122100,01233210,12333321),
    HALF(12333321,01233210,00122100,00011000,00000000,00000000,00000000,00000000),
    HALF(00000000,00000000,00000000,00000000,00000000,00000000,00012220,12333332),
    HALF(00012220,00000000,00000000,00000000,00000000,00000000,00000000,00000000),
    HALF(00000000,00000000,00000000,00000000,00000000,00001220,12222222,23333333),
    HALF(23333333,12222222,00001220,00000000,00000000,00000000,00000000,00000000),
    HALF(00000000,00000000,00000000,00000000,00000000,00000000,00122200,01233320),
    HALF(00122200,00000000,00000000,00000000,00000000,00000000,00000000,00000000),
    /* Hits */
    HALF(00000000,00000000,00030000,00030000,00030000,03033020,00333200,33333333),
    HALF(00233300,02033030,00030000,00030000,00030000,00000000,00000000,00000000),
    HALF(00000000,00000020,00002032,02000223,00322233,00233333,02333333,22333333),
    HALF(03333333,00233333,00023333,00222333,02200223,00000023,00000020,00000000),
    HALF(00000000,20000010,32000220,32202200,33332000,33333220,33333320,33333332),
    HALF(33333333,33333220,33332200,33332210,32200220,22000020,02000000,00000000),
    HALF(00000000,00000000,00000001,00000002,01000002,00200002,00020020,00003300),
    HALF(00003300,00200000,02000020,10000002,00000000,00000000,00000000,00000000),
    HALF(00000000,00000000,00000000,00000000,00000000,00000000,00122200,12333321),
    HALF(01233210,00122100,00000000,00000000,00000000,00000000,00000000,00000000),
    HALF(00000000,00000000,00000000,00000000,00000000,00000000,00022000,00033000),
    HALF(00000000,00000000,00000000,00000000,00000000,00000000,00000000,00000000),
    /* Crown */
    HALF(00000000,00000000,00000001,00000112,00012222,00122211,01221133,12211333),
    HALF(12211333,01221133,00122211,00012222,00000112,00000001,00000000,00000000),
    HALF(00000123,00012332,11223221,22222111,21111222,12222211,11211000,31111112),
    HALF(31111112,11211000,12222211,21111222,22222111,11223221,00012332,00000123),
    /* Shoulder fins */
    HALF(00000000,00000000,00000000,00000000,00000001,00000112,00012221,00122112),
    HALF(01221122,12222211,11221122,00111112,00000011,00000000,00000000,00000000),
    HALF(00000120,00001220,00012221,01122211,12221122,22111221,11222111,22211122),
    HALF(11112211,22211100,11112210,22110000,11000000,00000000,00000000,00000000),
    HALF(00000000,00000000,00000000,00011000,00122100,01211210,01111110,01111110),
    HALF(01111110,01111110,01211210,00122100,00011000,00000000,00000000,00000000)
};
/* Narrow seven-pixel display face */
#define F(a,b,c,d,e,f,g) a<<2,b<<2,c<<2,d<<2,e<<2,f<<2,g<<2,0
static const u8 alphabet[] = {
    F(14,17,17,31,17,17,17),F(30,17,17,30,17,17,30),F(15,16,16,16,16,16,15),
    F(30,17,17,17,17,17,30),F(31,16,16,30,16,16,31),F(31,16,16,30,16,16,16),
    F(15,16,16,23,17,17,15),F(17,17,17,31,17,17,17),F(14,4,4,4,4,4,14),
    F(7,2,2,2,2,18,12),F(17,18,20,24,20,18,17),F(16,16,16,16,16,16,31),
    F(17,27,21,21,17,17,17),F(17,25,21,21,19,17,17),F(14,17,17,17,17,17,14),
    F(30,17,17,30,16,16,16),F(14,17,17,17,21,18,13),F(30,17,17,30,20,18,17),
    F(15,16,16,14,1,1,30),F(31,4,4,4,4,4,4),F(17,17,17,17,17,17,14),
    F(17,17,17,17,17,10,4),F(17,17,17,21,21,27,17),F(17,17,10,4,10,17,17),
    F(17,17,10,4,4,4,4),F(31,1,2,4,8,16,31)
};
static const u8 figures[] = {
    F(14,17,19,21,25,17,14),F(4,12,4,4,4,4,14),F(30,1,1,14,16,16,31),
    F(30,1,1,14,1,1,30),F(2,6,10,18,31,2,2),F(31,16,16,30,1,1,30),
    F(14,16,16,30,17,17,14),F(31,1,2,4,8,8,8),F(14,17,17,14,17,17,14),
    F(14,17,17,15,1,1,14)
};
static const u8 marks[] = {
    F(0,0,0,0,0,0,0),F(4,4,4,4,4,0,4),F(10,31,31,31,14,4,0),
    F(0,0,0,0,0,0,0),F(0,0,0,0,0,0,0),F(0,0,0,0,0,0,0),
    F(0,0,0,0,0,0,0),F(0,0,0,0,0,0,0),F(0,0,0,0,0,0,0),
    F(0,0,0,0,0,0,0),F(0,4,21,14,21,4,0),F(0,4,4,31,4,4,0),
    F(0,0,0,0,0,0,0),F(0,0,0,31,0,0,0),F(0,0,0,0,0,12,12),F(1,1,2,4,8,16,16)
};
static const u8 signs[] = {
    F(0,12,12,0,12,12,0),F(0,0,0,0,0,0,0),F(2,6,12,24,12,6,2),
    F(0,0,31,0,31,0,0),F(8,12,6,3,6,12,8),F(14,17,1,6,4,0,4)
};
enum { SKY=92, WORLD=112, LOGO=182 };
static const u8 scenery[] = {
    HALF(00000000,00000000,00000000,00000000,00000000,00000000,00000000,00000000),
    HALF(00000000,00000000,00000000,00000000,00300000,00000000,00000000,00000000),
    HALF(00000000,00000200,00000000,00000000,00000000,01000000,00000000,00000000),
    HALF(00000000,00002000,00003000,00233320,00003000,00002000,00000000,00000000),
    HALF(00000000,00000000,00000000,00122230,00000000,00000000,00000000,00000000),
    HALF(00000000,00000000,00000000,00000000,00000000,10000001,11001111,11111111),
    HALF(00000000,00000000,00000000,00010000,00010000,01111110,01221110,01111110),
    HALF(00000000,00030000,00020000,00010000,00010000,00010000,00211000,00211000),
    HALF(00211000,00211000,02122200,01121100,02111120,02111210,12111211,12111211),
    HALF(00000200,01111200,02111200,12111211,12112211,12111111,12111111,12111321),
    HALF(12111211,12111211,12111211,12111211,12111311,12111211,12111211,12111211),
    HALF(11111111,11121122,11111111,11111111,11211111,11111111,11111112,11111111),
    HALF(11111111,22222222,11111111,11111111,00220000,01110000,01110000,01110000),
    HALF(00000000,00000000,00000000,00000000,33333333,00000000,00000000,00000000),
    HALF(00000000,01111110,01111110,01111110,01111110,01111110,00000000,00000000),
    HALF(00000000,02333330,02222220,02222220,02222220,01111110,00000000,00000000)
};
static const char title[]="SPLITWAKE";
static u8 strip[160], map[32*18], prop[32*18];

/* A slanted masthead, each letter occupies four tiles. */
static void logo(void) {
    u8 c,r,x,s,d;
    u16 m,n;
    for(c=0;c!=9;c++){
        n=0;
        for(r=0;r!=16;r++){
            m=0;
            s=alphabet[((title[c]-'A')<<3)+(r>>1)];
            for(x=0;x!=5;x++){
                m<<=2;
                if(s&64)m|=3;
                s<<=1;
            }
            m=(m|(m<<1))<<(4-(r>>2));
            d=((r&8)<<2)+((r&7)<<1);
            strip[d]=(r<8||r==13?m:0)>>8 | ((n|m)>>8 & ~(m>>8));
            strip[d+16]=(r<8||r==13?m:0) | (n & ~m);
            strip[d+1]=m>>8; strip[d+17]=m;
            n=m;
        }
        set_bkg_data(LOGO+c*4,4,strip);
    }
}

/* Dusk on the terminator, with a low-angle pair of rings. */
static void planet(void) {
    u8 y,x,p,t,lo=0,hi=0,a,b,k,r;
    for(y=0;y!=56;y++){
        a=y<28?27-y:y-28;
        r=0;
        while((u16)r*r+(u16)a*a<25*25) ++r;
        k=(y-(y>>2))>>2;
        for(x=0;x!=80;x++){
            b=x<40?39-x:x-40;
            p=0;
            t=y+(x>>2);
            if(b<r){
                p=(x>31+r-k)?1:(x<38-(r>>1)+k?3:2);
                if((t==22||t==23||t==29||t==31||t==49||t==50||t==51)&&p==2) p=3;
                if((t==40||t==56||t==57)&&p==2)p=1;
                if(b==r-1 && x<40)p=3;
            }
            if(t==39 && !p)p=1;
            if(t==42||t==44||t==45||t==46||t==48){
                if(b<r || (x<6 && t!=44) || (x>73 && t!=44))p=(t==46?3:1);
                else p=t==48?2:3;
            }
            lo=(lo<<1)|(p&1); hi=(hi<<1)|(p>>1);
            if((x&7)==7){
                u8 pos=((x&248)<<1)+((y&7)<<1);
                strip[pos]=lo; strip[pos+1]=hi;
            }
        }
        if((y&7)==7) set_bkg_data(WORLD+(y>>3)*10,10,strip);
    }
}
static void artwork(void) {
    set_sprite_data(0,sizeof(graphics)/16,graphics);
    set_sprite_palette(0,8,metal);
    set_bkg_palette(3,5,ink);
    set_1bpp_colors(3,0);
    set_bkg_1bpp_data('A',26,alphabet);
    set_bkg_1bpp_data('0',10,figures);
    set_bkg_1bpp_data(' ',16,marks);
    set_bkg_1bpp_data(':',6,signs);
    set_bkg_data(SKY,sizeof(scenery)/16,scenery);
    logo();
    planet();
}
static void layer(u8 w,u8 h){
    set_bkg_tiles(0,0,w,h,map);
    VBK_REG=1;set_bkg_tiles(0,0,w,h,prop);VBK_REG=0;
}
static void scene(u8 sector) {
    u8 x,y,r=173,j,l;
    u16 n;
    set_bkg_palette(0,3,skies[sector]);
    for(n=0;n!=576;n++){
        r=r*5+1;
        map[n]=SKY+(r<35?1:r<64?2:r<67?3:r<74?4:0);
        prop[n]=0;
    }
    for(x=0;x<32;x++){
        r=r*5+1;
        l=(r>>6)+(x==14?1:0);
        if(sector==1)l=(x&4)?1:0;
        if(sector==2)l=(x&1)?0:((x&4)?3:2);
        for(y=12-l;y!=16;y++){
            n=32*y+x;
            j=11;
            if(y==12-l)j=l==3?7:6;
            else if(l==3)j=y==10?8:10;
            else if(y==13-l)j=9;
            if(sector==0 && y==15)j=12;
            map[n]=SKY+j;prop[n]=2;
        }
    }
    for(y=0;y!=7;y++)for(x=0;x!=10;x++){
        n=(sector==1?2:9)+x+32*(y+(sector==0?1:2));
        map[n]=WORLD+y*10+x;prop[n]=1;
    }
}

enum { TITLE, PLAY, PAUSE, LOST, WON };
enum { HOME, PARK, CUT };
#define FMAX 6
#define HMAX 8
#define SMAX 10
#define XMAX 4
#define LIFE 5

typedef struct {
    u8 x,y,base,kind,hp,hurt,cut,age;
} Foe;
typedef struct {
    i16 x,y;
    i8 dx,dy;
} Hot;
typedef struct {
    u8 x,y,tile;
    i8 rise;
} Shot;
typedef struct {
    u8 x,y,ttl;
} Fx;
static Foe mob[FMAX];
static Hot round[HMAX];
static Shot shot[SMAX];
static Fx fx[XMAX];
static u8 state,key,press,os,stage,boss,clear,life,hurt,px,py,gcd,wcd,thrust;
static u8 arm,wx,wy,ax,ay,ex,ey,travel,ready,slice,kills,flash,cuts;
static u8 bump,freeze,notice,foes,firing,next,hiLife,fly,muted,sfx,wp,beat;
static u8 pan,repaired,angle,bar,dirty;
static u16 score,best,tick,clock;
static const i8 sine[64]={
     0,3,6,9,12,15,18,20,23,25,27,28,30,31,31,32,
     32,32,31,31,30,28,27,25,23,20,18,15,12,9,6,3,
     0,-3,-6,-9,-12,-15,-18,-20,-23,-25,-27,-28,-30,-31,-31,-32,
     -32,-32,-31,-31,-30,-28,-27,-25,-23,-20,-18,-15,-12,-9,-6,-3
};
static i8 wave(u8 w) { return sine[w&63]; }
static u8 gap(u8 x,u8 y) { return x>=y?x-y:y-x; }
static u8 near(u8 x,u8 y,u8 a,u8 b,u8 radius) {
    return gap(x,a)<=radius && gap(y,b)<=radius;
}

/* Sound. A single pulse arpeggiator leaves the sweep and noise
   channels to the player and engines. */
static const u16 notes[16]={
    455,710,854,985,1104,1253,1379,1452,1517,1575,1650,1714,1750,1783,1812,1850
};
static const u8 riff[64]={
    0,5,10,7,0,5,12,7,0,5,13,7,0,5,12,7,
    2,7,12,10,2,7,13,10,2,7,15,10,2,7,13,10,
    3,8,12,10,3,8,13,10,3,8,15,10,3,8,13,10,
    1,6,11,8,1,6,13,8,1,6,12,8,1,6,11,6
};
static void chirp(u16 note,u8 volume,u8 sweep,u8 time) {
    if(time<sfx)return;
    sfx=time;
    NR10_REG=sweep; NR11_REG=0x80;
    NR12_REG=volume; NR13_REG=note; NR14_REG=0x80|(note>>8);
}
static void noise(u8 level,u8 pitch) {
    NR41_REG=0; NR42_REG=level; NR43_REG=pitch; NR44_REG=128;
}
static void song(void) {
    u16 note;
    u8 n;
    if(sfx)--sfx;
    if(wp){ --wp;return; }
    wp=state==PLAY?(boss?5:6):8;
    if(state==PAUSE)return;
    n=(beat+(stage<<4))&63;
    note=notes[riff[n]];
    NR21_REG=(n&1)?0x40:0x80;
    NR22_REG=(n&3)?0x31:0x62;
    NR23_REG=note;
    NR24_REG=0x80|(note>>8);
    if(!sfx && !(beat&3))noise(0x31,(beat&4)?0x27:0x53);
    ++beat;
}
static void award(u16 value){
    score+=value;
    if(score>best)best=score;
    dirty=1;
}
static void spark(u8 x,u8 y,u8 t) {
    Fx *z=&fx[fly];
    z->x=x;z->y=y;z->ttl=t;
    fly=(fly+1)&3;
}
static void damage(void) {
    if(hurt || !life || clear)return;
    --life; hurt=74;
    bump=13;freeze=5;dirty=1;
    noise(0xf4,0x45); chirp(1033,0xb4,0x2b,18);
    spark(px,py,13);
}
static void hit(Foe *f,u8 power,u8 blade){
    f->hurt=4;
    if(blade){
        f->cut=1;
        ++slice; ++cuts;
        award(20*slice);
        bump=5;flash=46;
        spark(f->x,f->y,8);
        noise(0xb1,0x13);chirp(1634+slice*40,0xa2,0x12,12);
    }
    if(power>=f->hp){
        f->hp=0; --foes;
        award(blade?200:50);
        if(blade){
            ++kills;
            if(kills==2 && !repaired && life<LIFE){
                repaired=2;
                ++life;
                chirp(1850,0xa3,0x14,15);
            }
        }
        spark(f->x,f->y,14);
        noise(blade?0xf2:0xc1,blade?0x34:0x43);
        if(blade)freeze=2;
        if(boss)bump=8;
    }else f->hp-=power;
    if(boss)dirty=1;
}
static void launch(u8 x,u8 y,u8 kind,i8 rise){
    Shot *q=shot;
    u8 i=SMAX;
    while(i--){
        if(!q->x){
            q->x=x+6;q->y=y;q->tile=kind;q->rise=rise;
            return;
        }
        ++q;
    }
}
static void guns(void){
    u8 i,j;
    Shot *q;
    Foe *f;
    if(gcd)--gcd;
    if(wcd)--wcd;
    if(!gcd && key&J_A){
        launch(px,py,(stage && thrust)?LANCE:PULSE,0);
        if(stage==2&&thrust){
            launch(px,py-4,PULSE,-1);
            launch(px,py+4,PULSE,1);
        }
        gcd=stage==2?10:8;
        chirp(1560,0x41,0x19,2);
    }
    if(arm==PARK && !wcd){
        launch(wx,wy-11,PELLET,0);
        launch(wx,wy+11,PELLET,0);
        wcd=17;
    }
    for(q=shot,i=0;i!=SMAX;++i,++q){
        if(!q->x)continue;
        q->x+=q->tile==LANCE?6:4;
        q->y+=q->rise;
        if(q->x>165 || q->y>125||q->y<3){q->x=0;continue;}
        for(f=mob,j=0;j!=FMAX;++j,++f){
            if(f->hp && gap(f->x,q->x)<10 && gap(f->y,q->y)<8){
                hit(f,q->tile==LANCE?2:1,0);
                q->x=0;
                break;
            }
        }
    }
}
/* Eighth-pixel interpolation keeps the cut locked to the landing
   position at button-up even if the player immediately changes course. */
static u8 point(u8 a,u8 b,u8 fraction){
    return a+(((i16)b-a)*fraction>>3);
}
static u8 crossed(u8 x,u8 y,u8 r){
    if(gap(x,wx)>r)return 0;
    return gap(y,wy-11)<=r || gap(y,wy+11)<=r;
}
static void controls(void){
    u8 i,bx=px,by=py;
    Foe *f;
    if(hurt)--hurt;
    if(flash && !--flash){dirty=1;if(repaired==2)repaired=1;}
    if(notice && !--notice)dirty=1;
    if((key&J_B)&&arm==HOME){
        arm=PARK;ax=px;ay=py;ready=0;wcd=0;dirty=1;
        chirp(1240,0x82,0x14,5);
    }
    if((key&J_UP)&&py>14)py-=2;
    if((key&J_DOWN)&&py<114)py+=2;
    if((key&J_LEFT)&&px>10)px-=2;
    if((key&J_RIGHT)&&px<150)px+=2;
    if(thrust==1&&stage)dirty=1;
    if(thrust)--thrust;
    if(!thrust && stage && (px!=bx||py!=by))dirty=1;
    if(px!=bx||py!=by)thrust=6;
    if(arm==PARK){
        u8 far=(gap(px,ax)>=20 || gap(py,ay)>=20);
        if(far!=ready){
            ready=far;dirty=1;
            if(ready)chirp(1790,0x72,0,5);
        }
        if(!(key&J_B)){
            ex=px;ey=py;arm=CUT;travel=0;dirty=1;
            slice=kills=0; flash=0;
            if(repaired==2)repaired=1;
            if(ready){
                chirp(1945,0xc1,0x1a,9);
                noise(0xc1,0x22);
                for(f=mob,i=0;i!=FMAX;++i,++f)f->cut=0;
            }
        }
    }
    if(arm==CUT){
        ++travel;
        wx=point(ax,ex,travel); wy=point(ay,ey,travel);
        if(ready){
            for(f=mob,i=0;i!=FMAX;++i,++f){
                if(f->hp&&!f->cut&&crossed(f->x,f->y,13))
                    hit(f,stage?9:7,1);
            }
        }
        if(travel==8){ arm=HOME;dirty=1; }
    }
    if(arm==HOME){wx=px;wy=py;}
    if(arm==PARK){wx=ax;wy=ay;}
}
/* Projectiles travel in sixteenths. Aim is fixed at muzzle flash. */
static void fire(u8 x,u8 y,i8 spread){
    u8 i;
    Hot *b=round;
    i16 dx=(i16)px-x;
    i16 dy=(i16)py-y;
    u8 m=gap(px,x),v=gap(py,y),speed=stage?24:20;
    if(v>m)m=v;
    if(m<20)return;
    for(i=0;i!=HMAX;++i,++b)if(!b->x){
        b->x=(u16)x<<4;b->y=(u16)y<<4;
        b->dx=(dx*speed)/m;
        b->dy=(dy*speed)/m;
        if(v<m)b->dy+=spread;
        else b->dx+=spread;
        break;
    }
}
static void incoming(void){
    u8 i,x,y;
    Hot *b=round;
    for(i=0;i!=HMAX;++i,++b){
        if(!b->x)continue;
        b->x+=b->dx;b->y+=b->dy;
        x=b->x>>4;y=b->y>>4;
        if(x>165 || y>126){b->x=0;continue;}
        if(arm==CUT && ready && crossed(x,y,14)){
            b->x=0;spark(x,y,7); award(5);
        }else if(near(x,y,px,py,5)){
            b->x=0;damage();
        }
    }
}

typedef struct {
    u8 at,x,y,kind;
} Visitor;
static const Visitor traffic[][14]={
    {{0,93,64,DART},{0,121,44,DART},{0,149,82,DART},
     {41,163,30,MINE},{56,163,96,DART},{72,163,60,DART},
     {87,163,84,MINE},{98,163,44,DART},{109,163,28,DART},
     {118,163,74,CLAW},{255,0,0,0}},
    {{0,108,38,MINE},{0,136,64,DART},{0,163,90,MINE},
     {18,163,54,CLAW},{37,163,28,DART},{53,163,84,DART},
     {68,163,100,MINE},{79,163,18,MINE},{92,163,66,CLAW},
     {107,163,80,DART},{121,163,54,DART},{255,0,0,0}},
    {{0,100,56,CLAW},{0,118,88,MINE},{0,145,30,MINE},
     {13,163,48,DART},{27,163,96,DART},{41,163,76,CLAW},
     {55,163,31,MINE},{66,163,46,MINE},{76,163,91,DART},
     {88,163,22,CLAW},{99,163,55,MINE},{115,163,94,CLAW},{255,0,0,0}}
};
static void spawn(void){
    const Visitor *v=&traffic[stage][next];
    Foe *f;
    u8 i;
    while(v->at==(tick>>1)){
        for(f=mob,i=0;i!=FMAX;++i,++f)if(!f->hp){
            ++foes;
            f->x=v->x;f->y=f->base=v->y;f->kind=v->kind;
            f->hp=f->kind==DART?2:f->kind==CLAW?6:4;
            f->age=f->cut=f->hurt=0;
            break;
        }
        ++next;++v;
    }
}
static void patrol(void){
    Foe *f=mob;
    u8 i;
    spawn();
    for(i=0;i!=FMAX;i++,f++){
        if(!f->hp)continue;
        if(f->hurt)--f->hurt;
        ++f->age;
        if(f->age>25 || !stage || (tick&1))--f->x;
        if(f->kind==DART)f->y=f->base+(wave((f->age>>1)+f->base)>>2);
        if(f->kind==MINE)f->y=f->base+(wave(f->age>>1)>>1);
        if(f->kind==CLAW && !(tick&1)){
            if(py>f->y)++f->y;
            else if(py<f->y)--f->y;
        }
        if(!f->x){--foes;f->hp=0;continue;}
        if(f->age==40|| (f->age==98&&f->kind!=DART)){
            fire(f->x,f->y,0);
            if(f->kind==MINE&&stage>0){
                fire(f->x,f->y,-14);fire(f->x,f->y,14);
            }
        }
    }
}
static const u8 parts[3][5]={
    { MASK,CLAW,CLAW,0,0 },
    { JAW,RING,RING,RING,RING },
    { DRILL,CAP,CAP,MINE,MINE }
};
static const u8 hull[3][5]={
    { 12,7,7,0,0 },
    { 16,9,9,9,9 },
    { 21,12,12,10,10 }
};
static void guardian(void){
    u8 i,h;
    Foe *f;
    boss=1;tick=0;angle=0;firing=50;bar=0;foes=0;
    memset(mob,0,sizeof(mob));
    for(f=mob,i=0;i!=5;++i,++f){
        f->kind=parts[stage][i];
        h=f->hp=hull[stage][i];
        if(h)++foes;
        bar+=h;
    }
    notice=51;dirty=1;
    chirp(1654,0xb5,0x3c,17);noise(0x94,0x45);
}
static void hunt(void){
    u8 i,x,y,a,entry=tick<46?(46-(u8)tick):0;
    Foe *f;
    angle=tick>>1;
    for(i=0,f=mob;i!=5;++i,++f){
        if(!f->hp)continue;
        if(f->hurt)--f->hurt;
        if(!stage){
            x=100+wave(angle>>1)/2;
            y=64+wave(angle>>1)/2;
            if(i){
                x+=wave(angle+16)/2-13;
                y+=i==1?-33:33;
            }
        }else if(stage==1){
            x=59+wave(angle>>1)/2+i*17;
            y=64+wave((tick>>2)+i*6);
        }else{
            x=97+wave(angle>>1)/2;
            y=64+wave(angle>>1)/2;
            if(i){
                a=(tick>>2)+(i<<4);
                x+=wave(a+16);
                y+=wave(a);
            }
        }
        f->x=x+entry;f->y=y;
    }
    if(!--firing){
        do{if(++hiLife>=5)hiLife=0;}while(!mob[hiLife].hp);
        f=&mob[hiLife];
        fire(f->x,f->y,0);
        if(stage==2 || (stage && hiLife==0)){
            fire(f->x,f->y,11);fire(f->x,f->y,-11);
        }
        firing=stage==0?33:(stage==1?28:25);
        chirp(900,0x51,0x13,3);
    }
}
static void reset_sector(void){
    DISPLAY_OFF;
    memset(round,0,sizeof(round));
    memset(mob,0,sizeof(mob));
    memset(shot,0,sizeof(shot));
    memset(fx,0,sizeof(fx));
    dirty=1;tick=pan=clear=boss=foes=next=flash=thrust=0;
    arm=HOME;px=wx=28;py=wy=64;hurt=27;notice=84;
    gcd=wcd=bump=freeze=repaired=0;
    scene(stage);layer(32,18);
    move_bkg(0,0);move_win(7,128);
    HIDE_WIN;SHOW_SPRITES;DISPLAY_ON;
}
static void step(void){
    u8 i;
    Foe *f;
    if(freeze){--freeze;return;}
    ++tick;
    if(bump)--bump;
    if(!(tick&1))++pan;
    for(i=0;i!=XMAX;++i)if(fx[i].ttl)--fx[i].ttl;
    if(clear){
        if(!(clear&7)){
            spark(48+(clear&31)*3,64+wave(clear*3),14);
            noise(0x91,0x33);
        }
        if(!--clear){
            if(++stage==3)state=WON;
            else{
                if(life<LIFE)++life;
                reset_sector();
            }
        }
        return;
    }
    if(!boss && (tick>=430 || (tick>249 && !foes)))guardian();
    if(boss)hunt();else patrol();
    controls();guns();incoming();
    if(arm==HOME)for(f=mob,i=0;i!=FMAX;++i,++f)
        if(f->hp && near(f->x,f->y,px,py,8))damage();
    if(!life){ state=LOST;return; }
    if(boss&&!foes){
        clear=72;arm=HOME;
        award(500+life*50);
        memset(round,0,sizeof(round));memset(shot,0,sizeof(shot));
        chirp(1360,0xb5,0x24,19);noise(0xd4,0x42);
        bump=11;
    }
}
/* OAM order keeps the player's hull and incoming fire visible. */
static void put(u8 x,u8 y,u8 tile,u8 pal){
    if(os>=40)return;
    set_sprite_tile(os,tile);set_sprite_prop(os,pal);
    move_sprite(os,x+4,y+8);++os;
}
static void pair(u8 x,u8 y,u8 tile,u8 pal){
    put(x-4,y,tile,pal);put(x+4,y,tile+2,pal);
}
static void finish(void){
    while(os<40){ hide_sprite(os); ++os; }
}
static void player(void){
    u8 tile=GEM,color=1;
    if(arm==PARK){
        tile=POD;
        if(ready && (clock&4))color=4;
    }
    if(arm==CUT){tile=RAZOR;color=clock&1?4:7;}
    put(wx,wy-11,tile,color);
    put(wx,wy+11,tile,color|S_FLIPY);
    pair(px,py,SHIP,hurt&&(clock&4)?7:arm==HOME?0:4);
    put(px-10-(clock&1)*2,py,FIRE,thrust?1:4);
}
static void draw(void){
    u8 i,t,p,x,y;
    Foe *f; Hot *b; Shot *q; Fx *z;
    os=0;
    player();
    for(b=round,i=0;i!=HMAX;++i,++b)if(b->x)
        put(b->x>>4,b->y>>4,ORB,3);
    for(f=mob,i=0;i!=FMAX;++i,++f)if(f->hp && f->x<168){
        p=(f->kind==MINE||f->kind==CAP)?5:2;
        if(f->hurt)p=7;
        else if(!boss&&f->age>=34&&f->age<40)p=1;
        if(f->kind==CAP && f->y>64)p|=S_FLIPY;
        pair(f->x,f->y,f->kind,p);
    }
    for(q=shot,i=0;i!=SMAX;++i,++q)if(q->x)
        put(q->x,q->y,q->tile,q->tile==PELLET?1:4);
    for(z=fx,i=0;i!=XMAX;++i,++z)if(z->ttl){
        t=z->ttl;
        if(t>8)pair(z->x,z->y,BURST,t>=12?7:6);
        else put(z->x,z->y,t>4?STAR:SPARK,6);
    }
    if(arm!=HOME && ready){
        for(i=1;i<8;i+=2){
            if(arm==PARK){
                x=point(ax,px,i);y=point(ay,py,i);
                t=DOT;
            }else{
                x=point(ax,wx,i);y=point(ay,wy,i);
                t=TRAIL;
            }
            put(x,y-11,t,4); put(x,y+11,t,4);
        }
    }
    if(boss && !clear){
        /* Breakable sockets remain visible only between live parts. */
        for(i=1;i!=5;++i){
            Foe *root=&mob[stage==1?i-1:0];
            f=&mob[i];
            if(f->hp && root->hp){
                if(stage==1){
                    put(point(f->x,root->x,4),point(f->y,root->y,4),LINK,2);
                }else{
                    put(point(f->x,root->x,3),point(f->y,root->y,3),LINK,5);
                    put(point(f->x,root->x,5),point(f->y,root->y,5),LINK,5);
                }
            }
        }
    }
    finish();
}

static void label(u8 x,u8 y,u8 color,const char *str){
    u16 n=(u16)y*20+x;
    while(*str && x++<20){
        map[n]=*str++;prop[n]=color;++n;
    }
}
static void digits(u16 n,u16 value) {
    u8 j;
    for(j=0;j!=5;++j){
        map[n+4-j]='0'+(value%10);value/=10;
    }
}
static void window(u8 rows,u8 y){
    if(rows!=2)HIDE_WIN;
    set_win_tiles(0,0,20,rows,map);
    VBK_REG=1;set_win_tiles(0,0,20,rows,prop);VBK_REG=0;
    move_win(7,y);
    SHOW_WIN;
}
static const char * const gun[]={"PULSE","LANCE","TRIAD"};
static const char * const zone[]={"CORAL RISE","ION TRENCH","CROWN GATE"};
static const char * const names[]={"IRIS","WYRM","KING"};
static void hud(void){
    u8 i,h;
    if(!dirty)return;
    dirty=0;
    memset(map,' ',40);memset(prop,3,40);
    for(i=0;i<LIFE;++i){
        map[i]=i<life?34:'.';prop[i]=6;
    }
    if(!clear && arm==PARK)label(6,0,ready?4:5,ready?"LIFT B!":"FLY MORE");
    else if(flash && !clear){
        label(6,0,5,repaired==2?"X0 +HULL":"X0 CUT!");
        map[7]+=slice;
    }else{
        label(6,0,4,gun[stage]);
        if(stage && thrust)label(11,0,5,"+");
    }
    digits(15,score);
    label(0,1,5,"1/3");map[20]+=stage;
    if(clear)label(5,1,5,stage==2?"ORBIT CLEAR!":life<LIFE?"CLEAR! +1 HULL":"PERFECT HULL!");
    else if(notice){
        if(boss){
            label(5,1,6,"BOSS");label(11,1,5,names[stage]);
        }else label(5,1,5,stage?"MOVE FOR BOOST":zone[stage]);
    }else if(boss){
        label(4,1,6,names[stage]);
        h=0;for(i=0;i!=5;++i)h+=mob[i].hp;
        h=((u16)h*11+bar-1)/bar;
        for(i=0;i<11;i++){
            map[i+29]=SKY+(i<h?15:14);prop[i+29]=6;
        }
    }else label(5,1,4,zone[stage]);
    window(2,128);
}
static void menu(void){
    u8 i;
    DISPLAY_OFF;
    move_bkg(0,0);
    stage=0;
    scene(0);
    for(i=0;i!=9;i++){
        map[33+i*2]=LOGO+i*4;map[34+i*2]=LOGO+i*4+1;
        map[65+i*2]=LOGO+i*4+2;map[66+i*2]=LOGO+i*4+3;
        prop[33+i*2]=prop[34+i*2]=prop[65+i*2]=prop[66+i*2]=i<5?4:5;
    }
    layer(32,18);
    memset(map,' ',200);memset(prop,3,200);
    label(1,0,5,"BREAK THREE BOSSES");
    label(1,2,4,"D-PAD");label(9,2,3,"FLY");
    label(1,3,4,"HOLD A");label(9,3,3,"FIRE");
    label(1,4,5,"HOLD B");label(9,4,3,"PARK GUNS");
    label(1,5,5,"  FLY THROUGH FOES");
    label(1,6,4,"LIFT B");label(9,6,3,"SLICE BACK");
    label(2,8,5,"> START / LAUNCH");
    window(10,64);
    DISPLAY_ON;
}
static void attract(void){
    u8 i;
    os=0;
    px=33;py=wy=43+(wave(clock>>1)>>3);wx=px;arm=HOME;
    player();
    for(i=0;i!=4;++i)pair(93+i*16,43+(wave((clock>>1)+i*9)>>2),i?RING:JAW,2);
    put(45+(clock&31),py,PULSE,4);finish();
}
static void card(void){
    memset(map,' ',360);memset(prop,3,360);
    HIDE_SPRITES;
    if(state==PAUSE){
        label(4,1,5,"PILOT BRIEF");
        label(1,3,4,"HOLD A  CANNON");
        label(1,4,4,"HOLD B  PARK GUNS");
        label(1,5,3,"PASS THRU HULLS.");
        label(1,6,3,"DODGE PINK SHOTS!");
        label(1,8,5,"FLY UNTIL BLUE.");
        label(1,9,5,"LIFT B TO CUT BOTH");
        label(1,10,5,"HULLS AND SHOTS.");
        label(1,11,5,"DOUBLE KILL HEALS!");
        label(1,13,4,"MOVE TO BOOST NEW");
        label(1,14,4,"GUNS AFTER BOSSES.");
        label(3,16,3,"> START RESUME");
    }else{
        if(state==WON){
            label(3,2,4,"ORBIT SECURED!");
            label(3,4,5,"ALL BOSSES OUT");
        }else{
            label(4,2,6,"HULL BROKEN");
            label(5,4,5,zone[stage]);
        }
        label(3,7,3,"SCORE");digits(7*20+11,score);
        label(3,9,4,"CUTS");digits(9*20+11,cuts);
        label(3,11,5,"BEST");digits(11*20+11,best);
        label(3,15,4,"> START RETRY");
    }
    window(18,0);
}
void main(void){
    u8 prev=0;
    DISPLAY_OFF;cpu_fast();
    NR52_REG=0x80;NR50_REG=0x77;NR51_REG=0xff;
    SPRITES_8x16;SHOW_BKG;SHOW_SPRITES;
    artwork();menu();
    while(1){
        vsync();
        ++clock;
        key=joypad();press=key & ~prev;prev=key;
        if(press&J_SELECT){muted^=1;NR51_REG=muted?0:0xff;}
        song();
        if(state==TITLE)attract();
        if(state==TITLE || state==WON || state==LOST){
            if(!(press&(J_START|J_A)))continue;
            score=0;cuts=stage=beat=0;life=LIFE;state=PLAY;
            chirp(1200,0x84,0x15,10);
            reset_sector();
        }else if(press&J_START){
            if(state==PLAY){state=PAUSE;card();}
            else{state=PLAY;dirty=1;hud();SHOW_SPRITES;}
            continue;
        }
        if(state==PLAY){
            step();
            if(state!=PLAY)card();
            else{
                draw();hud();
                move_bkg(pan+(bump && (clock&1)?2:0),0);
            }
        }
    }
}
