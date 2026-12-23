typedef struct { unsigned int a,b; unsigned char pad8[20]; unsigned int low8:8; unsigned int:24; unsigned char pad20[4]; unsigned int:17; unsigned int mid4:4; unsigned int:11; } state_t;
typedef struct { unsigned int file; int unk4; int unk8; unsigned int addr; short size; unsigned short unk12; union { unsigned short bits; struct { unsigned short mode:4, flag:1, rest:11; }; }; char pad16[6]; unsigned int a:8,b:8; int tail[2]; } Obj;
typedef struct { int mode,state,active,hit,unk10,height,y,step; } State;
extern state_t data_02102bb0[];
extern char data_ov016_021baad8[],data_ov016_021b9164[],data_ov016_021b9184[];
extern int data_020b4634[];
extern void func_02001cec(state_t *p,int a,int b);
extern void func_0200506c(void *a0,char *a1,int a2,int a3,int a4,int a5);
extern int func_02005488(char *text,int size);
extern void func_02005ec4(void);
extern void *func_02006bf0(char *name,int heap,int flags);
extern void Task_Invoke(void *p);
extern int func_0201d428(Obj *o);
extern int func_0201e564(Obj *o);
extern char *func_0202c06c(int id);
extern void *Vram_GetBankBaseCD(void);
extern void *func_0208e0c4(void);
extern void *func_0208e118(void);
extern int OS_SPrintf(char *buffer,const char *format,...);
extern void func_02094410(int a,void *b,int c);
extern void func_0209445c(int *src,int *dst,unsigned int count);
#define BG0 (*(volatile unsigned int *)0x04001010)
#define BG1 (*(volatile unsigned int *)0x04001014)
#define DISP (*(volatile unsigned int *)0x04001000)
int func_ov016_021b53f0(State *p,int flags,char *text) {
    Obj obj;
    char name1[32],name2[32];
    int vram;
    int version,rows,tile,enable;
    unsigned short *map;

    func_02094410(0,data_ov016_021baad8,32);
    func_02094410(0,func_0208e118(),1024);
    func_02094410(0,func_0208e0c4(),1024);
    p->mode=flags&15;
    p->active=1;
    vram=(int)Vram_GetBankBaseCD();
    func_02094410(0,(void *)(vram+0x1f00),0x3800);
    func_02001cec(data_02102bb0,28,16);
    func_0200506c(data_02102bb0,text,(int)(vram+0x1f00),2,2,12);
    version=1;
    if(flags&16) version++;
    OS_SPrintf(name1,data_ov016_021b9164,version);
    OS_SPrintf(name2,data_ov016_021b9184,version);
    func_0201d428(&obj);
    obj.file=(unsigned int)func_02006bf0(name1,4,0);
    obj.mode=6; obj.addr=0x1dc0;
    obj.flag=0; obj.size=64; obj.unk8=-1;
    func_0201e564(&obj);
    Task_Invoke((void *)obj.file);
    func_0201d428(&obj);
    obj.file=(unsigned int)func_02006bf0(name2,4,0);
    obj.mode=9; obj.addr=0x13200;
    obj.flag=0; obj.size=0;
    func_0201e564(&obj);
    Task_Invoke((void *)obj.file);
    func_0209445c(data_020b4634,(int *)0x05000400,32);
    p->height=*(int *)((char *)data_02102bb0+12)+12;
    switch(p->mode) {
    case 1: {
        int width;
        char *button;
        p->height+=8;
        p->y=p->height;
        button=func_0202c06c(31);
        width=func_02005488(func_0202c06c(31),12);
        width=(224-width)/2;
        func_0200506c(data_02102bb0,button,(int)(vram+0x1f00),width+2,p->height,12);
        p->height+=12;
        break;
    }
    case 2: {
        int width;
        char *button;
        p->height+=8;
        p->y=p->height;
        button=func_0202c06c(29);
        width=func_02005488(func_0202c06c(29),12);
        width=(112-width)/2;
        func_0200506c(data_02102bb0,button,(int)(vram+0x1f00),width,p->height,12);
        button=func_0202c06c(30);
        width=func_02005488(func_0202c06c(30),12);
        width=(112-width)/2;
        func_0200506c(data_02102bb0,button,(int)(vram+0x1f00),width+112,p->height,12);
        p->height+=12;
        break;
    }
    }
    { int next,y,x;
    map=(unsigned short *)((char *)func_0208e118()+0x44);
    next=248;
    rows=p->height/8;
    if(p->height%8) rows++;
    for(y=0;y<rows;y++) {
        for(x=0;x<28;x++) { map[x]=next; next=(unsigned short)(next+1); }
        map+=32;
    }
    }
    { int y,x; unsigned short *border;
    border=(unsigned short *)((char *)func_0208e0c4()+2);
    for(y=0;y<rows+2;y++) {
        for(x=0;x<30;x++) {
            switch(x) {
            case 0:
                if(y==0) tile=238;
                else if(y<rows+1) tile=241;
                else tile=244;
            break;
            case 29:
                if(y==0) tile=240;
                else if(y<rows+1) tile=243;
                else tile=246;
            break; default:
                if(y==0) tile=239;
                else if(y<rows+1) tile=242;
                else tile=245;
            }
            border[x]=tile|0x2000;
        }
        border+=32;
    }
    }
    p->height+=16;
    BG0=(p->height<<16)&0x01ff0000;
    BG1=(p->height<<16)&0x01ff0000;
    enable=(DISP&0x1f00)>>8;
    DISP=(DISP&~0x1f00)|((enable|3)<<8);
    func_02005ec4();
    return 1;
}
