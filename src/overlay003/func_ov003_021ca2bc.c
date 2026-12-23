typedef unsigned short u16;
typedef struct { unsigned int a,b; unsigned char pad8[20]; unsigned int low8:8; unsigned int :24; unsigned char pad20[4]; unsigned int :17; unsigned int mid4:4; unsigned int :11; } state_t;
typedef struct { void *task; int f4,f8,size; u16 count, row; unsigned short mode:4, flag:1, spare:11; unsigned short low:15,high:1; unsigned x:7,y:7,z:3,bank:3,rest:12; char tail[12]; } Obj;
typedef struct { int f0,f4,f8,fc; } Req;
typedef struct { int f0,f4; } Out;
extern void func_02001bc8(unsigned short *,unsigned short,unsigned short);
extern void func_02001d0c(state_t *,int,int);
extern void func_02001d68(int);
extern void func_02005088(state_t *,char *,int,int,int,int);
extern int func_020054a4(const char *,int);
extern void *func_02006c0c(void *,int,int);
extern void Task_Invoke(void *);
extern int func_02011a3c(void *);
extern unsigned int func_02011a7c(int);
extern int func_02018d1c(int);
extern int func_02018d58(int);
extern int func_0201d47c(Obj *);
extern int func_0201e5b8(Obj *);
extern void func_0201ef90(int *,int *,int *,int,int,int,Req *,int,int,Out *);
extern char *func_0202c0c0(int id);
extern int func_02034784(void);
extern int Vram_GetBankBaseE(void);
extern int func_0208df0c(void);
extern int func_0208e1ac(void);
extern int func_0208e1cc(void);
extern int func_0208e200(void);
extern int func_0208e220(void);
extern void func_02094504(int,void *,unsigned int);
extern void func_02094550(int *,int *,unsigned int);
extern int func_020aaddc(const char *);
extern void func_ov003_021ca254(void *,int);
extern void Bg_FillTileRect(int,short *,int,int,int,int);
extern char *func_ov003_021ccd80(int,int);
extern char *func_ov003_021ccdb8(int,int);
extern char *func_ov003_021ccdf0(int,int);
extern void func_ov003_021ccea4(char *,int);
extern int data_020b4728[];
extern state_t data_02102c90;
extern char data_021040ac[];
extern int data_02104c68[];
extern struct { int w0; unsigned chan:3; } data_02104f4c;
typedef struct { char *v[6]; } Labels;
extern Labels data_ov003_021cf0dc;
extern char data_ov003_021cf208[];
extern char data_ov003_021cf224[];
extern char data_ov003_021cf240[];
extern char data_ov003_021cf260[];
extern char data_ov003_021cf27c[];
extern char data_ov003_021cf298[];
extern char data_ov003_021cf2b4[];
extern char data_ov003_021cf2c8[];
extern char data_ov003_021cf2dc[];
extern char data_ov003_021cf2f0[];
extern char data_ov003_021cf308[];
extern char data_ov003_021cf324[];
extern char data_ov003_021cf338[];
extern char data_ov003_021cf354[];
typedef struct { int a,b,c; Out out; } Small;
typedef struct { int a,b,c; int extra[3]; Out out; } Medium;
typedef struct { int a,b,c; int extra[9]; Out out; } Large;
typedef struct { Small small; Medium medium; Large large; } Panel;
typedef struct { Medium left,right; } Buttons;
typedef struct {
    int fields[6],scroll; int a,b,c; int extra[2]; Out out;
    Buttons buttons[2];
    Panel panels[2];
} Layout;
int func_ov003_021ca2bc(Layout *base) {
    char buffers[4][64];
    int image[256];
    Obj obj;
    u16 palette[16];
    Labels labels;
    char text1[32],text2[32];
    char *paths[4];
    int ch1,ch2;
    unsigned planes;
    int side, color;
    char *text;
    int tile;
    labels=data_ov003_021cf0dc;
    func_02094550(data_020b4728,(int *)0x05000000,0x20);
    func_02001bc8(palette,0x3ff,0);
    func_02094550((int *)palette,(int *)0x05000020,0x20);
    func_0201d47c(&obj);
    obj.task=func_02006c0c(data_ov003_021cf208,4,0);
    obj.mode=3; obj.size=0x180; obj.count=0x60;
    func_0201e5b8(&obj);
    Task_Invoke(obj.task);
    {
        side=*(int *)(data_021040ac+0xc3c) ^ 1;
        func_0201d47c(&obj);
        obj.task=func_02006c0c(data_ov003_021cf224,4,0);
        obj.mode=2; obj.size=0x200; obj.flag=1; obj.count=0; obj.z=2; obj.x=13; obj.y=3;
        func_0201e5b8(&obj);
        obj.high=1; obj.z=7; obj.y=8;
        func_0201e5b8(&obj);
        if(data_02104c68[side]==0) {
            obj.high=1; obj.z=7; obj.y=13;
            func_0201e5b8(&obj);
        } else {
            Task_Invoke(obj.task);
            func_0201d47c(&obj);
            obj.task=func_02006c0c(data_ov003_021cf240,4,0);
            obj.mode=2; obj.size=0xe80; obj.flag=1; obj.count=0; obj.z=7; obj.x=13; obj.y=13;
            func_0201e5b8(&obj);
        }
        Task_Invoke(obj.task);
        color=2;
        {
            short *map=(short *)(func_0208e1cc()+0xde); char *text;
            func_02001d0c(&data_02102c90,6,2);
            text=func_0202c0c0(0x6cc);
            func_02005088(&data_02102c90,text,func_0208df0c()+0x1a80,color,3,10);
            Bg_FillTileRect((int)base,map,0xd4,6,2,1);
        }
        {
            short *map=(short *)(func_0208e1cc()+0x21e); char *text;
            func_02001d0c(&data_02102c90,6,2);
            text=func_0202c0c0(0x6cd);
            func_02005088(&data_02102c90,text,func_0208df0c()+0x1c00,color,3,10);
            Bg_FillTileRect((int)base,map,0xe0,6,2,1);
        }
        if(data_02104c68[side]==0) {
            short *map=(short *)(func_0208e1cc()+0x35e); char *text;
            func_02001d0c(&data_02102c90,6,2);
            text=func_0202c0c0(0x6ce);
            func_02005088(&data_02102c90,text,func_0208df0c()+0x1d80,color,3,10);
            Bg_FillTileRect((int)base,map,0xec,6,2,1);
        } else {
            short *map=(short *)(func_0208e1cc()+0x35c); char *text;
            func_02001d0c(&data_02102c90,6,3);
            func_02094504(0,(void *)(func_0208df0c()+0x1f00),0x240);
            if(data_02104f4c.chan==0) color+=8;
            text=func_0202c0c0(0x6d0);
            func_02005088(&data_02102c90,text,func_0208df0c()+0x1f00,color,10,10);
            Bg_FillTileRect((int)base,map,0xf8,6,3,1);
        }
        {
            int width; short *map;
            color=0;
            map=(short *)(func_0208e1cc()+0x15a);
            text=func_ov003_021ccd80((int)base,1);
            func_02001d0c(&data_02102c90,20,2);
            width=func_020054a4((const char *)text,12);
            if(width>142) {
                int length=0; unsigned n;
                for(n=0;n<(unsigned)func_020aaddc((char *)text);++n) {
                    ch1=((unsigned char *)text)[n];
                    if(ch1==32) length+=6; else length+=func_020054a4((const char *)&ch1,12);
                    if(length>=134) {text1[n]='.';text1[n+1]='.';text1[n+2]=0;break;}
                    text1[n]=(char)ch1;
                }
                width=func_020054a4(text1,12);
                if(144-width>=20) color+=20; else color+=142-width;
                func_02005088(&data_02102c90,text1,func_0208df0c()+0x2140,color+6,1,12);
            } else {
                if(144-width>=20) color+=20; else color+=142-width;
                func_02005088(&data_02102c90,text,func_0208df0c()+0x2140,color+6,1,12);
            }
            Bg_FillTileRect((int)base,map,0x10a,20,2,0);
        }
        {
            int x=0; short *map=(short *)(func_0208e1cc()+0x29a); char *text; int width;
            text=func_ov003_021ccdb8((int)base,1);
            func_02001d0c(&data_02102c90,20,2);
            width=func_020054a4((const char *)text,12);
            if(width>144) {text=func_0202c0c0(0);width=func_020054a4((const char *)text,12);}
            if(144-width>=20) x+=20; else x+=142-width;
            func_02005088(&data_02102c90,text,func_0208df0c()+0x2640,x+6,1,12);
            Bg_FillTileRect((int)base,map,0x132,20,2,0);
        }
        if(data_02104c68[side]==0) {
            int x=0; char *text = func_ov003_021ccdf0((int)base,1); short *map=(short *)(func_0208e1cc()+0x3da); int width;
            func_02001d0c(&data_02102c90,20,2);
            width=func_020054a4((const char *)text,12);
            if(width>144) {text=func_0202c0c0(0);width=func_020054a4((const char *)text,12);}
            if(144-width>=20) x+=20; else x+=142-width;
            func_02005088(&data_02102c90,text,func_0208df0c()+0x2b40,x+6,1,12);
            Bg_FillTileRect((int)base,map,0x15a,20,2,0);
        } else {
            int rank; char *text; short *map; int width;
            rank=func_02018d1c(func_02011a7c(func_02011a3c(func_ov003_021ccdb8((int)base,1))));
            if(rank>5) rank=5;
            func_02001d68(0);
            text=labels.v[rank];
            map=(short *)(func_0208e1cc()+0x36a);
            func_02001d0c(&data_02102c90,10,3);
            width=func_020054a4((const char *)text,12);
            func_02005088(&data_02102c90,text,func_0208df0c()+0x3040,(80-width)/2,9,12);
            Bg_FillTileRect((int)base,map,0x182,10,3,0);
            func_02001d68(data_02104f4c.chan);
        }
    }
    func_0201d47c(&obj);
    obj.task=func_02006c0c(data_ov003_021cf260,4,0);
    obj.mode=0; obj.size=0x40; obj.count=0x40; obj.f8=-1;
    func_0201e5b8(&obj);
    Task_Invoke(obj.task);
    {
        short *map=(short *)func_0208e220(); int i;
        for(i=0;i<0x300;i++) *map++=0x200a;
    }
    *(volatile int *)0x04000014=0x140;
    *(volatile int *)0x04000018=0x140;
    func_02094550(data_020b4728,(int *)0x05000400,0x20);
    func_02001bc8(palette,0x3ff,0);
    func_02094550((int *)palette,(int *)0x05000420,0x20);
    func_02001d68(data_02104f4c.chan);
    func_0201d47c(&obj);
    obj.task=func_02006c0c(data_ov003_021cf27c,4,0);
    obj.mode=8; obj.size=0x180; obj.count=0x60;
    func_0201e5b8(&obj);
    Task_Invoke(obj.task);
    {
        side=*(int *)(data_021040ac+0xc3c);
        func_0201d47c(&obj);
        obj.task=func_02006c0c(data_ov003_021cf298,4,0);
        obj.mode=7; obj.size=0x200; obj.flag=1; obj.count=0; obj.z=2; obj.x=13; obj.y=3;
        func_0201e5b8(&obj);
        obj.high=1; obj.z=7; obj.y=8;
        func_0201e5b8(&obj);
        if(data_02104c68[side]==0) {
            obj.high=1; obj.z=7; obj.y=13;
            func_0201e5b8(&obj);
        } else {
            Task_Invoke(obj.task);
            func_0201d47c(&obj);
            obj.task=func_02006c0c(data_ov003_021cf240,4,0);
            obj.mode=7; obj.size=0xe80; obj.flag=1; obj.count=0; obj.z=7; obj.x=13; obj.y=13;
            func_0201e5b8(&obj);
        }
        Task_Invoke(obj.task);
        color=2;
        {
            short *map=(short *)(func_0208e1ac()+0xde); char *text;
            func_02001d0c(&data_02102c90,6,2);
            text=func_0202c0c0(0x6cc);
            func_02005088(&data_02102c90,text,Vram_GetBankBaseE()+0x1a80,color,3,10);
            Bg_FillTileRect((int)base,map,0xd4,6,2,1);
        }
        {
            short *map=(short *)(func_0208e1ac()+0x21e); char *text;
            func_02001d0c(&data_02102c90,6,2);
            text=func_0202c0c0(0x6cd);
            func_02005088(&data_02102c90,text,Vram_GetBankBaseE()+0x1c00,color,3,10);
            Bg_FillTileRect((int)base,map,0xe0,6,2,1);
        }
        if(data_02104c68[side]==0) {
            short *map=(short *)(func_0208e1ac()+0x35e); char *text;
            func_02001d0c(&data_02102c90,6,2);
            text=func_0202c0c0(0x6ce);
            func_02005088(&data_02102c90,text,Vram_GetBankBaseE()+0x1d80,color,3,10);
            Bg_FillTileRect((int)base,map,0xec,6,2,1);
        } else {
            short *map=(short *)(func_0208e1ac()+0x35c); char *text;
            func_02001d0c(&data_02102c90,6,3);
            func_02094504(0,(void *)(Vram_GetBankBaseE()+0x1f00),0x240);
            if(data_02104f4c.chan==0) color+=8;
            text=func_0202c0c0(0x6d0);
            func_02005088(&data_02102c90,text,Vram_GetBankBaseE()+0x1f00,color,10,10);
            Bg_FillTileRect((int)base,map,0xf8,6,3,1);
        }
        {
            int width; short *map;
            map=(short *)(func_0208e1ac()+0x15a);
            text=func_ov003_021ccd80((int)base,0);
            func_02001d0c(&data_02102c90,20,2);
            width=func_020054a4((const char *)text,12);
            if(width>142) {
                int length=0; unsigned n;
                for(n=0;n<(unsigned)func_020aaddc((char *)text);++n) {
                    ch2=((unsigned char *)text)[n];
                    if(ch2==32) length+=6; else length+=func_020054a4((const char *)&ch2,12);
                    if(length>=134) {text2[n]='.';text2[n+1]='.';text2[n+2]=0;break;}
                    text2[n]=(char)ch2;
                }
                width=func_020054a4(text2,12);
                if(144-width>=20) color+=20; else color+=142-width;
                func_02005088(&data_02102c90,text2,Vram_GetBankBaseE()+0x2140,color+6,1,12);
            } else {
                if(144-width>=20) color+=20; else color+=142-width;
                func_02005088(&data_02102c90,text,Vram_GetBankBaseE()+0x2140,color+6,1,12);
            }
            Bg_FillTileRect((int)base,map,0x10a,20,2,0);
        }
        {
            int x=0; short *map=(short *)(func_0208e1ac()+0x29a); char *text; int width;
            text=func_ov003_021ccdb8((int)base,0);
            func_02001d0c(&data_02102c90,20,2);
            width=func_020054a4((const char *)text,12);
            if(width>144) {text=func_0202c0c0(0);width=func_020054a4((const char *)text,12);}
            if(144-width>=20) x+=20; else x+=142-width;
            func_02005088(&data_02102c90,text,Vram_GetBankBaseE()+0x2640,x+6,1,12);
            Bg_FillTileRect((int)base,map,0x132,20,2,0);
        }
        if(data_02104c68[side]==0) {
            int x=0; char *text = func_ov003_021ccdf0((int)base,0); short *map=(short *)(func_0208e1ac()+0x3da); int width;
            func_02001d0c(&data_02102c90,20,2);
            width=func_020054a4((const char *)text,12);
            if(width>144) {text=func_0202c0c0(0);width=func_020054a4((const char *)text,12);}
            if(144-width>=20) x+=20; else x+=142-width;
            func_02005088(&data_02102c90,text,Vram_GetBankBaseE()+0x2b40,x+6,1,12);
            Bg_FillTileRect((int)base,map,0x15a,20,2,0);
        } else {
            int rank; char *text; short *map; int width;
            rank=func_02018d58(data_02104c68[side]);
            if(rank>5) rank=5;
            func_02001d68(0);
            text=labels.v[rank];
            map=(short *)(func_0208e1ac()+0x36a);
            func_02001d0c(&data_02102c90,10,3);
            width=func_020054a4((const char *)text,12);
            func_02005088(&data_02102c90,text,Vram_GetBankBaseE()+0x3040,(80-width)/2,9,12);
            Bg_FillTileRect((int)base,map,0x182,10,3,0);
            func_02001d68(data_02104f4c.chan);
        }
    }
    func_0201d47c(&obj);
    obj.task=func_02006c0c(data_ov003_021cf260,4,0);
    obj.mode=5; obj.size=0x40; obj.count=0x40; obj.f8=-1;
    func_0201e5b8(&obj);
    Task_Invoke(obj.task);
    {
        short *map=(short *)func_0208e200(); int i;
        for(i=0;i<0x300;i++) *map++=0x200a;
    }
    *(volatile int *)0x04001014=0x140;
    *(volatile int *)0x04001018=0x140;
    paths[0]=buffers[0]; paths[1]=buffers[1]; paths[2]=buffers[2]; paths[3]=buffers[3];
    {
        char *text; int i; unsigned j,k;
        func_02094504(0,image,0x400);
        func_02001d0c(&data_02102c90,16,2);
        text=func_0202c0c0(0xcd);
        func_02005088(&data_02102c90,text,(int)image,2,2,12);
        tile=32;
        for(i=0,j=0,k=0;i<8;j+=512,k++,i+=2) {
            int source=((int)k*256)/2;
            func_02094550((int *)((char *)image+source),(int *)((char *)0x06400000+tile*32+(int)j/2),0x80);
            func_02094550((int *)((char *)&image[128]+source),(int *)((char *)0x06400000+tile*32+((i+1)*256)/2),0x80);
            func_02094550((int *)((char *)image+source),(int *)((char *)0x06600000+tile*32+(int)j/2),0x80);
            func_02094550((int *)((char *)&image[128]+source),(int *)((char *)0x06600000+tile*32+((i+1)*256)/2),0x80);
        }
    }
    {
        char *text; int i; unsigned j,k;
        func_02094504(0,image,0x400);
        func_02001d0c(&data_02102c90,16,2);
        text=func_0202c0c0(0xce);
        func_02005088(&data_02102c90,text,(int)image,2,2,12);
        tile=64;
        for(i=0,j=0,k=0;i<8;j+=512,k++,i+=2) {
            int source=((int)k*256)/2;
            func_02094550((int *)((char *)image+source),(int *)((char *)0x06400000+tile*32+(int)j/2),0x80);
            func_02094550((int *)((char *)&image[128]+source),(int *)((char *)0x06400000+tile*32+((i+1)*256)/2),0x80);
            func_02094550((int *)((char *)image+source),(int *)((char *)0x06600000+tile*32+(int)j/2),0x80);
            func_02094550((int *)((char *)&image[128]+source),(int *)((char *)0x06600000+tile*32+((i+1)*256)/2),0x80);
        }
    }
    func_02094550(data_020b4728,(int *)0x05000340,0x20);
    func_02094550(data_020b4728,(int *)0x05000740,0x20);
    func_02001bc8(palette,0x3ff,0);
    func_02094550((int *)palette,(int *)0x05000360,0x20);
    func_02094550((int *)palette,(int *)0x05000760,0x20);
    {
        int i;
        for(i=0;i<2;i++) {
            int select=i>0?1:2;
            func_ov003_021ccea4((char *)base,i);
            func_ov003_021ca254(paths,(int)data_ov003_021cf2b4);
            func_0201ef90(&base->panels[i].large.a,&base->panels[i].large.b,&base->panels[i].large.c,0x3400,0xa0,select,(Req *)paths,0,0x20,&base->panels[i].large.out);
            func_ov003_021ca254(paths,(int)data_ov003_021cf2c8);
            func_0201ef90(&base->panels[i].medium.a,&base->panels[i].medium.b,&base->panels[i].medium.c,0x2000,0x40,select,(Req *)paths,0,0x40,&base->panels[i].medium.out);
            func_ov003_021ca254(paths,(int)data_ov003_021cf2dc);
            func_0201ef90(&base->panels[i].small.a,&base->panels[i].small.b,&base->panels[i].small.c,0x2800,0x80,select,(Req *)paths,0,0x20,&base->panels[i].small.out);
            func_ov003_021ca254(paths,(int)data_ov003_021cf2f0);
            func_0201ef90(&base->buttons[i].left.a,&base->buttons[i].left.b,&base->buttons[i].left.c,0x4c00,0xc0,select,(Req *)paths,0,0x40,&base->buttons[i].left.out);
            func_ov003_021ca254(paths,(int)data_ov003_021cf308);
            func_0201ef90(&base->buttons[i].right.a,&base->buttons[i].right.b,&base->buttons[i].right.c,0x5600,0x100,select,(Req *)paths,0,0x40,&base->buttons[i].right.out);
        }
    }
    func_ov003_021ca254(paths,(int)data_ov003_021cf324);
    func_0201ef90(&base->a,&base->b,&base->c,0xc00,0,2,(Req *)paths,0,0x40,&base->out);
    func_0201d47c(&obj);
    obj.task=func_02006c0c(func_02034784()==2?data_ov003_021cf338:data_ov003_021cf354,4,0);
    obj.mode=4; obj.f8=0; obj.flag=1; obj.size=0; obj.count=0;
    func_0201e5b8(&obj);
    obj.mode=9;
    func_0201e5b8(&obj);
    Task_Invoke(obj.task);
    base->scroll=-176;
    *(volatile unsigned *)0x04000000=(*(volatile unsigned *)0x04000000 & ~0x1f00)|0x1f00;
    *(volatile unsigned *)0x04001000=(*(volatile unsigned *)0x04001000 & ~0x1f00)|0x1f00;
    planes=(*(volatile unsigned *)0x04000000 & 0x1f00)>>8;
    *(volatile u16 *)0x04000048=(*(volatile u16 *)0x04000048 & ~0x3f)|planes;
    planes=(*(volatile unsigned *)0x04001000 & 0x1f00)>>8;
    *(volatile u16 *)0x0400004a=(*(volatile u16 *)0x0400004a & ~0x3f)|(planes&~0x10)|0x20;
    planes=(*(volatile unsigned *)0x04000000 & 0x1f00)>>8;
    *(volatile u16 *)0x04001048=(*(volatile u16 *)0x04001048 & ~0x3f)|planes;
    planes=(*(volatile unsigned *)0x04001000 & 0x1f00)>>8;
    *(volatile u16 *)0x0400104a=(*(volatile u16 *)0x0400104a & ~0x3f)|(planes&~0x10)|0x20;
    *(volatile u16 *)0x04000040=0x80;
    *(volatile u16 *)0x04000044=0xc0;
    *(volatile u16 *)0x04001040=0x80;
    *(volatile u16 *)0x04001044=0xc0;
    *(volatile unsigned *)0x04000000=(*(volatile unsigned *)0x04000000 & ~0xe000)|0x2000;
    *(volatile unsigned *)0x04001000=(*(volatile unsigned *)0x04001000 & ~0xe000)|0x2000;
    return 1;
}
