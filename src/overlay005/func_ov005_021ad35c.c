typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { int f0,f4; short next,f0a; } Node;
struct Ov005Rect { u16 x,y; unsigned char w,h; u16 f6,f8; };
typedef struct Ov005Rect Rect;
typedef struct { u32 bits; u16 attr; } Obj;
typedef struct { char pad[0x2c]; char *sprites; } Assets;
typedef struct {
    int f0,disabled;
    u32 mode;
    int f0c,col,row,selected,index,f20,scroll;
    u16 length;
    char pad2a[2];
    int y;
    int f30,f34;
    Assets *assets;
    char pad3c[0x390];
    int kind;
} State;
typedef struct { int f0; unsigned int language:3; unsigned int rest:29; } Settings;
typedef struct { char pad[0x18]; int event; } Slider;
typedef struct { u16 values[4]; } Colors;
extern Settings data_02104f4c;
extern struct { char pad[0x38]; int keys; } data_021040ac;
extern Slider data_ov005_021b1d4c;
extern const Colors data_ov005_021b1568;
extern Rect data_ov005_021b1a44[],data_ov005_021b1a76,data_ov005_021b1ab2;
extern Node *func_02005dac(int which,int slot_i);
extern void *func_020061ac(void);
extern int func_02034784(void);
extern int func_02034810(void);
extern void func_020944a4(const void *src,void *dst,int size);
extern int func_ov005_021aee84(int a0,struct Ov005Rect *r);
extern int func_ov005_021af704(unsigned char *p,int count);
/* This caller supplies a fifth argument beyond the current four-argument definition. */
extern int func_ov005_021b0a10(int unused,u16 *dst,const u16 *src,int count,...);
extern Node *func_0201e964(int which,void *src,void *offset,int index,int mode,int matrix,int slot,int priority,int tile,int palette,int objmode,int mosaic);

#define COPY() func_020944a4(&obj,func_02005dac(2,0),6)
#define PACK(x,y,flags) ((((x)&0x1ff)<<16) | (((y)&0xff) | (flags)))

#define drawCell(p,cell,pos,slot,priority) \
    func_0201e964(2,(p)->assets->sprites+(cell)*8,pos,0,0,0,slot,priority,0xee80,0,0,0)

int func_ov005_021ad35c(State *p) {
    Slider *slider=&data_ov005_021b1d4c;
    Obj obj;
    int pos[2];
    Colors colors;
    Rect rect;
    Rect *r;
    int n,hover2,hover3;
    int i,j,k,x,y,h,palette,width,count;
    int tab;
    colors=data_ov005_021b1568;
    hover3=0;hover2=0;
    rect.x=0;rect.y=0;rect.w=17;rect.h=15;rect.f6=2;rect.f8=2;
    if(func_02034784()) {
        int tile=func_02034810();
        obj.bits=0x40f02000;
        obj.attr=(tile<<1)|0x800;
        func_020944a4(&obj,func_02005dac(1,0),6);
    }
    func_ov005_021b0a10((int)p,(u16 *)0x050006b8,colors.values,4,0x600100);
    if(p->disabled==0 && func_020061ac()==0) {
        if(p->selected==0) {
            obj.bits=PACK(p->col*21+11,p->row*19+21,0x80000000);
            obj.attr=0x5402;
            COPY();
        } else {
            r=&data_ov005_021b1a44[p->index+6];
            if(p->index<3) {
                x=r->x-5;
                y=r->y-5;
                obj.bits=PACK(x,y,0xc0004000);
                obj.attr=0x5406;
                COPY();
            } else {
                for(i=0;i<2;i++) {
                    x=r->x-5+i*64;
                    obj.bits=PACK(x,r->y-5,0xc0004000);
                    obj.attr=(14+i*8)|0x5400;
                    COPY();
                }
            }
            COPY();
        }
    } else {
        int zone;
        for(zone=0;zone<4;zone++) {
            Rect *b=&data_ov005_021b1a44[zone+6];
            if(p->disabled==0 && func_ov005_021aee84((int)p,b)) {
                if(zone==2) hover2=1;
                else if(zone==3) hover3=1;
                p->index=zone;
                n=zone+1;
                if(zone==1) pos[0]=(b->x-2)<<12;
                else pos[0]=b->x<<12;
                pos[1]=b->y<<12;
                drawCell(p,n,pos,b->f8,b->f6);
                break;
            }
        }
    }
    obj.bits=0x8067408f;
    obj.attr=0x439|((hover2+3)<<12);
    COPY();
    obj.bits=0x80a6408f;
    obj.attr=0x437|((hover3+3)<<12);
    COPY();
    for(y=26,h=26,i=0;i<6;i++,y+=19,h+=19) {
        palette=2;
        if(data_02104f4c.language==0 && p->kind==0 && p->scroll+i<5) palette=1;
        for(j=0;j<10;j++) {
            rect.x=16+j*21;
            rect.y=y;
            if(p->disabled==0 && func_ov005_021aee84((int)p,&rect)) {
                p->col=j;
                p->row=i;
                n=0;
                pos[0]=rect.x<<12;
                pos[1]=rect.y<<12;
                drawCell(p,n,pos,rect.f8,rect.f8);
            }
            k=(p->scroll+i)*10+j+61;
            obj.bits=PACK(17+j*21,h,0x40000000);
            obj.attr=(k|0x800)|(palette<<12);
            COPY();
        }
    }
    tab=0;
    if(data_02104f4c.language==0) {
        for(;tab<3;tab++) {
            Rect *b=&data_ov005_021b1a44[tab];
            int bx=b->x-1;
            int by=b->y-1;
            int slot=b->f8;
            switch(tab) {
            case 0:
                n=7;
                if(p->kind==tab || p->kind==3) { n++; bx--; by-=2; slot--; }
                break;
            case 1:
                n=5;
                if(p->kind==tab) { n++; by-=2; slot--; }
                break;
            case 2:
                n=9;
                if(p->kind==tab) { n++; bx++; by-=2; slot--; }
                break;
            }
            pos[0]=bx<<12;
            pos[1]=by<<12;
            drawCell(p,n,pos,slot,b->f6);
        }
        if(p->kind==3) {
            int hover=0;
            r=&data_ov005_021b1ab2;
            n=23;
            if(p->disabled==0 && func_ov005_021aee84((int)p,r)) { n++; hover=1; }
            pos[0]=r->x<<12;
            pos[1]=r->y<<12;
            drawCell(p,n,pos,r->f8,r->f6);
            obj.bits=0x80df408f;
            obj.attr=0x43b|((hover+3)<<12);
            COPY();
        }
    } else {
        for(;tab<3;tab++) {
            Rect *b=&data_ov005_021b1a44[tab];
            int bx=b->x-1;
            int by=b->y-1;
            int slot=b->f8;
            switch(tab) {
            case 0:
                n=11;
                if(p->kind==tab) { n++; bx--; by-=2; slot--; }
                break;
            case 1:
                n=13;
                if(p->kind==tab) { n++; by-=2; slot--; }
                break;
            case 2:
                n=9;
                if(p->kind==tab) { n++; bx++; by-=2; slot--; }
                break;
            }
            pos[0]=bx<<12;
            pos[1]=by<<12;
            drawCell(p,n,pos,slot,b->f6);
        }
    }
    if(p->disabled==0 && ((data_021040ac.keys>>2)&1)) {
        int narrow=(p->mode==0 || p->mode==3 || p->mode==4);
        width=narrow?120:144;
        if(data_02104f4c.language==0) {
            count=(p->length >= ((p->mode==0 || p->mode==3 || p->mode==4)?10:12)) ? ((p->mode==0 || p->mode==3 || p->mode==4)?10:12)-1 : p->length;
            obj.bits=PACK(count*12+(256-width)/2-1,8,0x4000);
            obj.attr=0x581e;
            COPY();
        } else {
            count=(p->length >= ((p->mode==0 || p->mode==3 || p->mode==4)?10:12)*2) ? ((p->mode==0 || p->mode==3 || p->mode==4)?10:12)*2-1 : p->length;
            x=func_ov005_021af704((unsigned char *)p,count);
            obj.bits=PACK(x+(256-width)/2,8,0);
            obj.attr=0x581e;
            COPY();
        }
    }
    {
        int arrow,base;
        for(arrow=0,base=15;arrow<2;arrow++,base+=2) {
            Rect *b=&data_ov005_021b1a44[arrow+3];
            int cell=base;
            if(p->f20>6) {
                switch(arrow) {
                case 0: if(slider->event==2) cell++; break;
                case 1: if(slider->event==3) cell++; break;
                }
            }
            pos[0]=b->x<<12;
            pos[1]=b->y<<12;
            drawCell(p,cell,pos,b->f8,b->f6);
        }
    }
    if(p->f20>6) {
        int cell=19;
        pos[0]=0xe2000;
        pos[1]=p->y<<12;
        if(slider->event==1) cell++;
        drawCell(p,cell,pos,1,2);
    }
    if((int)p->mode<3) {
        r=&data_ov005_021b1a76;
        n=21;
        if(p->disabled==0 && func_ov005_021aee84((int)p,r)) n++;
        pos[0]=r->x<<12;
        pos[1]=r->y<<12;
        drawCell(p,n,pos,r->f8,r->f6);
    }
    return 1;
}
