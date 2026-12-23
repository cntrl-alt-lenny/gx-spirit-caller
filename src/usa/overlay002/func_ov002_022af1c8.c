#include <nnsys/g2d.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { int x,y; } Point;
typedef struct { u16 a:1,b:5,c:8,d:2; } Bits;
typedef struct { u32 attr; union { u16 tile; struct { u16 name:10, priority:2, palette:4; } style; }; u16 pad; } Oam;
struct Cache { char pad[4]; int key[3]; unsigned int recency[3]; int entries[3]; int f28,index,f30,f34,f38,count,f40,f44; };
extern int data_02104e6c[];
#define NEXT ((int)((u32)(data_02104e6c[1]<<27)>>30))
extern char data_ov002_022d1330[],data_ov002_022d0eb8[];
extern struct { char pad[0x90]; Bits bits; } data_ov002_022d1830;
extern struct { char pad[0xc8]; int fc8, fcc,fd0; } data_ov002_022d0e4c;
extern char data_02103fcc[];
extern unsigned int func_02006178(void);
extern int func_0202cda4(void);
extern void func_0208b008(int unused0,int unused1,int unused2);
extern void func_ov002_022a6cc8(Point *,char *,int,int,int);
extern int func_ov002_022ae148(int);
extern int func_ov002_022ae238(struct Cache *,int);
struct Self { char pad[0x1c]; int entries[4]; int index; int f30; int f34; };
extern void func_ov002_022af0b4(struct Self *self);
static inline void pos(Oam *o,int x,int y) { o->attr=(o->attr&0xfe00ff00)|(y&255)|((x&511)<<16); }
static inline void tile(Oam *o,int t) { o->tile=(o->tile&~0x3ff)|t; }
void func_ov002_022af1c8(struct Cache *s) {
    int i;
    int field;
    int xoff,yoff;
    Bits bits;
    Oam o;
    Point p, out;
    int m[4];
    for(i=0;i<3;i++) s->recency[i]++;
    field=NEXT;
    xoff=field%2 ? 231:0;
    if (*(u16 *)s) {
        bits=data_ov002_022d1830.bits;
        func_ov002_022a6cc8(&out,data_ov002_022d1330,bits.a,bits.b,bits.c);
        p=out;
        o.attr=0x40000000;
        o.tile=0x6000;
        if(data_ov002_022d0e4c.fd0!=1) {
            int j;
            for(j=0;j<s->count;j++) {
                pos(&o,p.x-s->count*12/2+j*12,p.y-26);
                tile(&o,(((s->entries[j]<<7)+0x3b00))/128);
                NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8,&o,1);
            }
        } else {
            int scale,affine,width,y,adjust;
            scale=0x9000 / (9-s->f28);
            func_0208b008((int)m,scale,scale);
            affine=NNS_G2dEntryOamManagerAffine(data_ov002_022d0eb8,m);
            width=0x19000 / scale;
            adjust=-(33-width)/2;
            y=p.y-14-width-(32-width)/2;
            if(s->f30==1) func_ov002_022af0b4((struct Self *)s);
            o.attr=(o.attr&0x3fff3fff)|0x80000000;
            if((!func_02006178() || s->f40!=0) && s->index>=0 && s->f28==0) {
                int x=p.x-s->count*25/2+s->index*25+adjust;
                int frame;
                o.attr = (o.attr & 0xfe00ff00) | (y & 255) | ((u32)x << 23 >> 7);
                if (*(int *)(data_02103fcc + 0x38) & 16) frame=0;
                else frame=1;
                o.tile = (o.tile & ~0x3ff) | ((0x5880 + (frame << 9)) / 128);
                o.attr&=~0xc00;
                o.style.palette=1;
                NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8,&o,1);
                if(y-12>=0 && s->f30==0) {
                    int x=p.x-s->count*25/2+s->index*25+12;
                    if(x-s->f34/2<0) x=s->f34/2;
                    if(x+s->f34/2>=256) x=256-s->f34/2;
                    o.attr=(o.attr&0x3fff3fff)|0x80004000;
                    o.attr&=~0x2000;
                    o.attr&=~0xc00;
                    o.style.palette=7;
                    for(i=0;i<3;i++) {
                        pos(&o,x-s->f34/2+i*32,y-12);
                        tile(&o,(0x5c80+(i<<8))/128);
                        NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8,&o,1);
                    }
                }
            }
            o.attr=(o.attr&0x3fff3fff)|0x80000000;
            o.attr|=0x2000;
            o.attr&=~0xc00;
            o.style.palette=2;
            o.attr=(o.attr&0xc1fffcff)|0x100|(affine<<25);
            for(i=0;i<s->count;i++) {
                int blink=0;
                if(s->index==i && (s->f40 || s->f44)) blink=1-(s->f44/2)%2;
                pos(&o,p.x-width*s->count/2+i*width+adjust,y);
                tile(&o,((func_ov002_022ae238(s,s->entries[i])+(blink<<10)))/128);
                NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8,&o,1);
            }
            o.attr&=0xc1fffcff;
            if(s->f28) s->f28--;
            if(s->f30) s->f30--;
        }
        {
            int selected;
            o.attr=(o.attr&0x3fff3fff)|0x80000000;
            o.attr|=0x2000;
            o.attr&=~0xc00;
            o.style.palette=2;
            o.style.priority=1;
            yoff=171-((NEXT/2)<<4);
            pos(&o,xoff,yoff);
            selected = s->f38==0 && s->f40!=0;
            selected |= data_ov002_022d0e4c.fc8;
            tile(&o,(selected*1024+0x5f80)/128);
            NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8,&o,1);
            if(func_ov002_022ae148(0)) {
                pos(&o,xoff,yoff-21);
                tile(&o,(((s->f38==4 && s->f40!=0)*1024+0x7f80))/128);
                NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8,&o,1);
            }
            if(!func_0202cda4()) return;
            pos(&o,231,16-((NEXT/2)<<4));
            tile(&o,(((s->f38==1 && s->f40!=0)*1024+0x6780))/128);
            NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8,&o,1);
        }
    } else {
        yoff=171-((field/2)<<4);
        o.attr=0x80002000;
        o.tile=0x2400;
        pos(&o,xoff,yoff);
        tile(&o,(((s->f38==2)*1024+0x6f80))/128);
        NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8,&o,1);
        pos(&o,xoff,yoff-21);
        tile(&o,(((s->f38==3)*1024+0x7780))/128);
        NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8,&o,1);
    }
}
