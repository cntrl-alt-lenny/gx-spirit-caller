typedef struct { unsigned int a,b; int unk8; int height; unsigned char pad10[0xc]; struct { unsigned int low8:8; unsigned int:24; }; unsigned char pad20[4]; struct { unsigned int:17; unsigned int mid4:4; unsigned int:11; }; } state_t;
typedef struct { void *file; int unk4; int unk8; int dest; unsigned short size; unsigned short unk12; unsigned short kind:4; unsigned short flip:1; unsigned short rest:11; char pad16[6]; unsigned int a:8; unsigned int b:8; unsigned int:16; int unk20,unk24; } Obj;
typedef struct { int mode,unk4,unk8,y,start,unk14,flags; } State;
extern state_t data_02102c90;
extern signed char data_ov004_0220a14c[],data_ov004_0220a16c[];
extern void func_02001d0c(state_t *,int,int);
extern void func_02005088(void *,char *,int,int,int,int);
extern int func_020054a4(char *,int);
extern void *func_02006c0c(signed char *,int,int);
extern void Task_Invoke(void *);
extern int func_0201d47c(Obj *);
extern int func_0201e5b8(Obj *);
extern char *func_0202c0c0(int id);
extern int Vram_GetBankBaseCD(void);
extern int func_0208e1ac(void);
extern int func_0208e200(void);
extern signed long OS_SPrintf(signed char *,const signed char *,...);
extern void func_02094504(int,void *,unsigned int);
int func_ov004_021d8798(State *s,char *text,int flags) {
    signed char name1[32];
    signed char name2[32];
    Obj obj;
    int base;
    int mode;
    int rows;
    int y,x,y2,x2;
    unsigned short *map;
    unsigned short tile;
    func_02094504(0,(void *)func_0208e200(),0x1000);
    func_02094504(0,(void *)func_0208e1ac(),0x1000);
    func_02094504(0,(void *)Vram_GetBankBaseCD(),0x20);
    base=Vram_GetBankBaseCD()+0x4160;
    func_02094504(0,(void *)(base),0x3f00);
    func_02001d0c(&data_02102c90,28,18);
    func_02005088(&data_02102c90,text,base,2,2,12);
    s->unk8=0;
    s->unk14=0;
    if ((s->flags&0x10)!=(flags&0x10)) {
        int variant=1;
        if (flags&0x10) variant++;
        OS_SPrintf(name1,data_ov004_0220a14c,variant);
        OS_SPrintf(name2,data_ov004_0220a16c,variant);
        func_0201d47c(&obj);
        obj.file=func_02006c0c(name1,4,0);
        obj.kind=6;
        obj.dest=0x4020;
        obj.size=0x40;
        obj.unk8=-1;
        obj.flip=0;
        func_0201e5b8(&obj);
        Task_Invoke(obj.file);
        func_0201d47c(&obj);
        obj.file=func_02006c0c(name2,4,0);
        obj.kind=9;
        obj.dest=0;
        obj.size=0;
        obj.flip=0;
        func_0201e5b8(&obj);
        Task_Invoke(obj.file);
    }
    s->flags=flags;
    mode=flags&15;
    s->y=data_02102c90.height+20;
    s->start=s->y;
    if (mode==2) {
        char *label = func_0202c0c0(31);
        func_02005088(&data_02102c90,label,base,112-func_020054a4(func_0202c0c0(31),12)/2,s->y,12);
        s->y+=12;
    } else if (mode==3) {
        char *label = func_0202c0c0(32);
        func_02005088(&data_02102c90,label,base,112-func_020054a4(func_0202c0c0(32),12)/2,s->y,12);
        s->y+=12;
    } else if (mode==4) {
        char *label = func_0202c0c0(29);
        func_02005088(&data_02102c90,label,base,(112-func_020054a4(func_0202c0c0(29),12))/2,s->y,12);
        label=func_0202c0c0(30);
        func_02005088(&data_02102c90,label,base,112+(112-func_020054a4(func_0202c0c0(30),12))/2,s->y,12);
        s->y+=12;
    } else s->y-=8;
    map=(unsigned short *)(func_0208e200()+0x44);
    tile=0x20b;
    rows=s->y/8;
    if (s->y%8) rows++;
    for(y=0;y<rows;y++) {
        for(x=0;x<28;x++) { map[x]=tile|0x3000; tile++; }
        map+=32;
    }
    map=(unsigned short *)(func_0208e1ac()+2);
    for(y2=0;y2<rows+2;y2++) {
        for(x2=0;x2<30;x2++) {
            unsigned short value;
            switch(x2) {
            case 0:
                if(y2==0) value=0x201;
                else if(y2<rows+1) value=0x204;
                else value=0x207;
                break;
            case 29:
                if(y2==0) value=0x203;
                else if(y2<rows+1) value=0x206;
                else value=0x209;
                break;
            default:
                if(y2==0) value=0x202;
                else if(y2<rows+1) value=0x205;
                else value=0x208;
                break;
            }
            map[x2]=value|0x2000;
        }
        map+=32;
    }
    s->y+=24;
    if((s->flags&15)==1) {
        int top=s->y+(192-s->y)/2-8;
        *(volatile unsigned int *)0x04001010=((s->y-top)<<16)&0x01ff0000;
        *(volatile unsigned int *)0x04001014=((s->y-top)<<16)&0x01ff0000;
        s->mode=2;
    } else {
        *(volatile unsigned int *)0x04001010=(s->y<<16)&0x01ff0000;
        *(volatile unsigned int *)0x04001014=(s->y<<16)&0x01ff0000;
        s->mode=1;
    }
    {
        unsigned int planes=(*(volatile unsigned int *)0x04001000&0x1f00)>>8;
        *(volatile unsigned int *)0x04001000=(*(volatile unsigned int *)0x04001000&~0x1f00)|((planes|3)<<8);
    }
    return 1;
}
