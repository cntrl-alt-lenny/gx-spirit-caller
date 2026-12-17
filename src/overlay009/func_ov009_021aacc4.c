typedef struct { unsigned int a,b; unsigned char pad8[20]; unsigned int low8:8; unsigned int:24; unsigned char pad20[4]; unsigned int:17; unsigned int mid4:4; unsigned int:11; } state_t;
typedef struct { int result,unknown,kind,phase,value,flag,choice,height,y; } State;
extern state_t data_02102c90[];
extern char data_ov009_021adbcc[],data_ov009_021adc00[];
extern int data_ov009_021adc54[];
extern void func_02001d0c(state_t *p,int a,int b);
extern void func_02005088(void *a0,const char *a1,int a2,int a3,int a4,int a5);
extern int func_020054a4(int text,int size);
extern int func_0202b100(int id);
extern int func_0202c0c0(int id);
extern void *Vram_GetBankBaseCD(void);
extern void *func_0208e1ac(void);
extern void *func_0208e200(void);
extern int OS_SPrintf(char *buffer,const char *format,...);
extern void func_02094504(int a,void *b,int c);
extern int func_020a978c(char *buffer,const char *format,...);
extern int func_ov009_021ab838(void *p);
#define BG0 (*(volatile unsigned int *)0x04001010)
#define BG1 (*(volatile unsigned int *)0x04001014)
#define DISP (*(volatile unsigned int *)0x04001000)

int func_ov009_021aacc4(State *p,int mode,int value) {
    struct { char chars[256]; } text;
    int vram;
    int rows,tile,enable;
    unsigned short *map;

    func_02094504(0,data_ov009_021adbcc,40);
    func_02094504(0,func_0208e200(),1024);
    func_02094504(0,func_0208e1ac(),1024);
    p->result=0;
    p->choice=0;
    p->value=value;
    switch(mode) {
    case 0:
        p->kind=0;
        switch(p->value) {
        case 10:
            OS_SPrintf(text.chars,(const char *)func_0202c0c0(p->value+0x1b8),data_ov009_021adc54[0]);
            break;
        case 11:
            OS_SPrintf(text.chars,(const char *)func_0202c0c0(p->value+0x1b8));
            break;
        case 12: {
            const char *format=(const char *)func_0202c0c0(p->value+0x1b8);
            func_020a978c(text.chars,format,func_0202b100(func_ov009_021ab838(data_ov009_021adc00)));
            break;
        }
        }
        break;
    case 1:
        p->kind=1;
        OS_SPrintf(text.chars,(const char *)func_0202c0c0(p->value+0x1b8),data_ov009_021adc54[0]);
        break;
    case 2:
        p->kind=2;
        OS_SPrintf(text.chars,(const char *)func_0202c0c0(p->value+0x1b8));
        break;
    }
    vram=(int)Vram_GetBankBaseCD();
    func_02094504(0,(void *)(vram+0x2d00),0x1c00);
    func_02001d0c(data_02102c90,28,8);
    func_02005088(data_02102c90,text.chars,(int)(vram+0x2d00),2,2,12);
    p->height=*(int *)((char *)data_02102c90+12)+12;
    switch(p->kind) {
    case 0: {
        int width;
        p->height+=8;
        p->y=p->height;
        OS_SPrintf(text.chars,(const char *)func_0202c0c0(31));
        width=func_020054a4(func_0202c0c0(31),12);
        width=(224-width)/2;
        func_02005088(data_02102c90,text.chars,(int)(vram+0x2d00),width+2,p->height,12);
        p->height+=12;
        break;
    }
    case 1: {
        int width;
        p->height+=8;
        p->y=p->height;
        OS_SPrintf(text.chars,(const char *)func_0202c0c0(29));
        width=func_020054a4(func_0202c0c0(29),12);
        width=(112-width)/2;
        func_02005088(data_02102c90,text.chars,(int)(vram+0x2d00),width,p->height,12);
        OS_SPrintf(text.chars,(const char *)func_0202c0c0(30));
        width=func_020054a4(func_0202c0c0(30),12);
        width=(112-width)/2;
        func_02005088(data_02102c90,text.chars,(int)(vram+0x2d00),width+112,p->height,12);
        p->height+=12;
        break;
    }
    }
    { int next,y,x;
    map=(unsigned short *)((char *)func_0208e200()+0x44);
    next=0x168;
    rows=p->height/8;
    if(p->height%8) rows++;
    for(y=0;y<rows;y++) {
        for(x=0;x<28;x++) { map[x]=next|0x7000; next=(unsigned short)(next+1); }
        map+=32;
    }
    }
    { int y,x; unsigned short *border;
    border=(unsigned short *)((char *)func_0208e1ac()+2);
    for(y=0;y<rows+2;y++) {
        for(x=0;x<30;x++) {
            switch(x) {
            case 0:
                if(y==0) tile=0x15e;
                else if(y<rows+1) tile=0x161;
                else tile=0x164;
            break;
            case 29:
                if(y==0) tile=0x160;
                else if(y<rows+1) tile=0x163;
                else tile=0x166;
            break; default:
                if(y==0) tile=0x15f;
                else if(y<rows+1) tile=0x162;
                else tile=0x165;
            }
            border[x]=tile|0x8000;
        }
        border+=32;
    }
    }
    p->height+=16;
    BG0=(p->height<<16)&0x01ff0000;
    BG1=(p->height<<16)&0x01ff0000;
    enable=(DISP&0x1f00)>>8;
    DISP=(DISP&~0x1f00)|((enable|3)<<8);
    return 1;
}
