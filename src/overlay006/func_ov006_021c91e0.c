/* Draw the name of the chosen item into the tiles: pick its text (from the list, or made up with
 * a format), measure it, clear the rows it needs, draw a frame of 8x8 tiles and write the
 * text twice, shadow first. The do loops with a running offset are kept because the same loops
 * written with for do not match. */
typedef struct { char pad[0x24]; unsigned int f24; } Arg_02005240;
typedef union { unsigned int word; struct { unsigned int lo:17, f_a:4, f_b:4, hi:7; } b; } bitfield_24_t;
typedef struct { char pad[0x24]; bitfield_24_t f_24; } obj_t;
typedef struct { short a, kind; unsigned char b,c,w,h; int d,e; short *items; } Entry;
typedef struct { int f0; int draw[13]; int pad38[3]; int tile; int pad48; int sel, flag; int pad54[2]; int extra, alt; unsigned int mask[4]; int type, x, y, col, rows; int pad88[2]; int scrollx, scrolly, margin; int pad9c[4]; short ids[35]; } State;
typedef struct { int pad; unsigned int mode:3; unsigned int rest:29; } Mode;
extern Mode data_02104f4c;
extern Entry data_ov006_021ce650[], data_ov006_021ce8a8[];
extern char data_ov006_021cebfc[], data_ov006_021cec00[], data_ov006_0224f448[];
extern int data_ov006_0225e138[];
extern int func_0208de4c(void);
extern char *func_0202c0c0(int);
extern int func_020a978c(char *, const char *, ...);
extern int func_02007104(const char *, const char *);
extern int func_020aaddc(const char *);
extern void func_02094504(int, int, int);
extern void func_02001cd0(obj_t *, unsigned int, unsigned int);
extern void func_02005240(Arg_02005240 *, int, int, int, int, int);
extern int func_0202b100(int);
extern unsigned short func_ov006_021b6d1c(char *, int, int, int);
extern int func_ov006_021cb0d8(int *, int *, int);
extern int func_ov006_021cb158(int *, int, int, int, int);
int func_ov006_021c91e0(State *p) {
    char buf[64];
    int ox, oy;
    int dest, width, ny, left, rowoff2, rowoff, right;
    int height, nx, rx, ry;
    char *text;
    char *base = data_ov006_0224f448;
    int *renderer = data_ov006_0225e138;
    Entry *e;
    int index;
    int i,j;
    dest = func_0208de4c() + (p->tile << 5);
    if (!data_02104f4c.mode) e = &data_ov006_021ce650[p->type];
    else e = &data_ov006_021ce8a8[p->type];
    if (e->kind == 2) ox = 0; else ox = (p->x * 20 - p->scrollx + 7) / 8;
    if (e->kind == 0) oy = 0; else oy = (p->y * 20 - p->scrolly + 7) / 8;
    index = p->col + p->x * p->rows;
    text = 0;
    if (e->items) {
        int id;
        if (index >= e->w * e->h) {
            if (p->extra) {
                if (index == e->w * e->h) id = 0x3f1;
                else id = (p->alt ? 9 : 8) + 0x3ea;
            } else id = (p->alt ? 9 : 8) + 0x3ea;
        } else id = e->items[index];
        if (id >= 0) { func_020a978c(buf, data_ov006_021cebfc, func_0202c0c0(id)); text = buf; }
    } else {
        if ((unsigned int)(p->type - 21) <= 8 && p->ids[index] >= 0) {
            char *fmt = func_0202c0c0(0x3f0);
            func_020a978c(buf, fmt, func_0202b100(func_ov006_021b6d1c(base,p->sel,p->ids[index],p->flag)));
            text = buf;
        }
    }
    if (p->mask[index / 32] & (1 << (index % 32))) text = 0;
    if (text) {
        int lines = 1;
        text[40] = 0;
        if (func_02007104(text,data_ov006_021cec00) >= 0) {
            char *s = text;
            int n = 0, max = 0;
            for (;;) {
                int ch = *s;
                if (!ch) break;
                if (ch == 10) { n = 0; lines++; }
                else { n++; if (n > max) max = n; }
                s++;
            }
            width = max * 6 + 11;
        } else width = func_020aaddc(text) * 6 + 11;
        height = (lines - 1) * 12 + 20;
        nx = (width + 7) / 8;
        rx = width % 8;
        ny = (height + 7) / 8;
        ry = height % 8;
    }
    switch (e->kind) {
    case 0: case 1: func_02094504(0,dest + (oy << 10),0xc00); break;
    case 2: case 3: {
        i = 0;
        if (oy + 1 > 0) {
            int offset = 0;
            do {
                func_02094504(0, dest + offset, 0x400);
                offset += 0x400;
                i++;
            } while (i < oy + 1);
        }
        break; }
    }
    if (text) {
        func_ov006_021cb0d8(renderer,p->draw,dest);
        switch (e->kind) {
        case 0: case 1:
            left = p->x * 20 / 2 - (p->scrollx + p->margin + width / 2);
            if(left < 3) left=3;
            else if(left+width > 253) left=253-width;
            for(i=0;i<ny;i++) {
                for(j=0;j<nx;j++) {
                    int tile;
                    if(i==0) { if(j==0) tile=0; else if(j==nx-1) tile=2; else tile=1; }
                    else if(i==ny-1) { if(j==0) tile=6; else if(j==nx-1) tile=8; else tile=7; }
                    else { if(j==0) tile=3; else if(j==nx-1) tile=5; else tile=4; }
                    func_ov006_021cb158(renderer,4,tile,(left+j*8)+(j==nx-1 ? (rx>0 ? rx-8 : 0) : 0),((oy+i)<<3)+(i==ny-1 ? (ry>0 ? ry-8 : 0) : 0));
                }
            }
            func_02001cd0((obj_t*)p->draw,1,1);
            func_02005240((Arg_02005240*)p->draw,(int)text,dest,left+6,(oy<<3)+5,12);
            func_02001cd0((obj_t*)p->draw,15,1);
            func_02005240((Arg_02005240*)p->draw,(int)text,dest,left+5,(oy<<3)+4,12);
            break;
        case 2:
            i=0;
            if (ny>0) {
            right = 256-(width+1);
            rowoff=0;
            do {
                for(j=0;j<nx;j++) {
                    int tile;
                    if(i==0) { if(j==0) tile=0; else if(j==nx-1) tile=2; else tile=1; }
                    else if(i==ny-1) { if(j==0) tile=6; else if(j==nx-1) tile=8; else tile=7; }
                    else { if(j==0) tile=3; else if(j==nx-1) tile=5; else tile=4; }
                    func_ov006_021cb158(renderer,4,tile,(right+j*8)+(j==nx-1 ? (rx>0 ? rx-8 : 0) : 0),(p->rows*20+rowoff)+(i==ny-1 ? (ry>0 ? ry-8 : 0) : 0));
                }
                i++; rowoff+=8;
            } while(i<ny);
            }
            func_02001cd0((obj_t*)p->draw,1,1);
            func_02005240((Arg_02005240*)p->draw,(int)text,dest,262-(width+1),p->rows*20+5,12);
            func_02001cd0((obj_t*)p->draw,15,1);
            func_02005240((Arg_02005240*)p->draw,(int)text,dest,261-(width+1),p->rows*20+4,12);
            break;
        case 3:
            i=0;
            if(ny>0) {
            rowoff2=0;
            do {
                for(j=0;j<nx;j++) {
                    int tile;
                    if(i==0) { if(j==0) tile=0; else if(j==nx-1) tile=2; else tile=1; }
                    else if(i==ny-1) { if(j==0) tile=6; else if(j==nx-1) tile=8; else tile=7; }
                    else { if(j==0) tile=3; else if(j==nx-1) tile=5; else tile=4; }
                    func_ov006_021cb158(renderer,4,tile,((ox+j)<<3)+(j==nx-1 ? (rx>0 ? rx-8 : 0) : 0),(p->rows*20+rowoff2)+(i==ny-1 ? (ry>0 ? ry-8 : 0) : 0));
                }
                i++; rowoff2+=8;
            } while(i<ny);
            }
            func_02001cd0((obj_t*)p->draw,1,1);
            func_02005240((Arg_02005240*)p->draw,(int)text,dest,(ox<<3)+6,p->rows*20+5,12);
            func_02001cd0((obj_t*)p->draw,15,1);
            func_02005240((Arg_02005240*)p->draw,(int)text,dest,(ox<<3)+5,p->rows*20+4,12);
            break;
        }
    }
    return 1;
}
