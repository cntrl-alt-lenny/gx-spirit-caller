typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct { u32 id:13; u32 low:1; u32 pad:8; u32 high:8; u32 rest:2; } Card;
typedef struct { Card card; char pad[16]; } Row;
typedef struct { u32 unk[3]; u32 nb,nd,ne,nc,nf; char pad[16]; Row rows[11]; char pad2[20]; Card b[80],d[80],c[30],e[110],f[166]; } Player;
extern Player data_ov002_022cf16c[];
extern Row data_ov002_022cd4b8[];
extern int data_ov002_022cd3f4[];
static inline u32 location(u8 player, u8 zone, u16 j)
{
    u16 pos = player | (zone << 8);
    return pos | ((u32)j << 16);
}

u32 func_ov002_021b947c(u32 key) {
    Card *card;
    int p, j;
    u32 a,b;
    for (p=0; p<2; p++) {
        for (j=0; j<=10; j++) {
            card=&data_ov002_022cf16c[p&1].rows[j].card;
            if (card->id && key == card->high*2+card->low) {
                return location(p, j, 0);
            }
        }
    }
    for (p=0; p<2; p++) {
        for (j=0; j<data_ov002_022cf16c[p&1].ne; j++) {
            card=&data_ov002_022cf16c[p&1].e[j];
            if (key==card->high*2+card->low) {
                return location(p, 0xe, j);
            }
        }
        for (j=0; j<data_ov002_022cf16c[p&1].nf; j++) {
            card=&data_ov002_022cf16c[p&1].f[j];
            if (key==card->high*2+card->low) {
                return location(p, 0xf, j);
            }
        }
        for (j=0; j<data_ov002_022cf16c[p&1].nd; j++) {
            card=&data_ov002_022cf16c[p&1].d[j];
            if (key==card->high*2+card->low) {
                return location(p, 0xd, j);
            }
        }
        for (j=0; j<data_ov002_022cf16c[p&1].nc; j++) {
            card=&data_ov002_022cf16c[p&1].c[j];
            if (key==card->high*2+card->low) {
                return location(p, 0xc, j);
            }
        }
    }
    for (p=0; p<2; p++) {
        for (j=0; j<data_ov002_022cf16c[p&1].nb; j++) {
            card=&data_ov002_022cf16c[p&1].b[j];
            if (key==card->high*2+card->low) {
                return location(p, 0xb, j);
            }
        }
    }
    for (p=0; p<2; p++) {
        card=&data_ov002_022cd4b8[p].card;
        if (key==card->high*2+card->low) {
            a=p==0?data_ov002_022cd3f4[0]:data_ov002_022cd3f4[1];
            b=p==0?data_ov002_022cd3f4[7]:data_ov002_022cd3f4[8];
            return location(a, b, 0xffff);
        }
    }
    return 0x1000;
}
