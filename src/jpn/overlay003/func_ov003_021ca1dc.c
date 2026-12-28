#include <nitro/mi.h>
#include <nitro/g2.h>

typedef unsigned short u16;
typedef struct { unsigned int a,b; unsigned char pad8[20]; unsigned int low8:8; unsigned int :24; unsigned char pad20[4]; unsigned int :17; unsigned int mid4:4; unsigned int :11; } state_t;
typedef struct { void *task; int f4,f8,size; u16 count, row; unsigned short mode:4, flag:1, spare:11; unsigned short low:15,high:1; unsigned x:7,y:7,z:3,bank:3,rest:12; char tail[12]; } Obj;
typedef struct { int f0,f4,f8,fc; } Req;
typedef struct { int f0,f4; } Out;
extern void Palette_MakeGradient(unsigned short *,unsigned short,unsigned short);
extern void Text_InitArea(state_t *,int,int);
extern void Text_SetLanguage(int);
extern void Text_DrawWithOutline(state_t *,char *,int,int,int,int);
extern int Text_GetWidth(const char *,int);
extern void *File_Load(void *,int,int);
extern void Task_Invoke(void *);
extern int Deck_FindByName(void *);
extern unsigned int Deck_GetLevel(int);
extern int Deck_LevelToStars(int);
extern int Duelist_GetStars(int);
extern int GraphicsLoad_Init(Obj *);
extern int GraphicsLoad_Run(Obj *);
extern void SpriteSet_Load(int *,int *,int *,int,int,int,Req *,int,int,Out *);
extern char *GameText_Get(int id);
extern int Link_GetKind(void);
extern int func_020aace8(const char *);
extern void Ov003_WriteSpritePaths(void *,int);
extern void Ov003_WriteMap(int,short *,int,int,int,int);
extern char *Ov003_GetPlayerName(int,int);
extern char *Ov003_GetDeckName(int,int);
extern char *Ov003_GetPlayerTitle(int,int);
extern void Ov003_LoadFigure(char *,int);
extern int gTextPalette[];
extern state_t gTextState;
extern char gSharedState[];
extern int gSharedState_DuelistIds[];
extern struct { int w0; unsigned chan:3; } gSave;
typedef struct { char *v[6]; } Labels;
extern Labels data_ov003_021cefa0;
extern char data_ov003_021cf0c8[];
extern char data_ov003_021cf0e4[];
extern char data_ov003_021cf100[];
extern char data_ov003_021cf120[];
extern char data_ov003_021cf13c[];
extern char data_ov003_021cf158[];
extern char data_ov003_021cf174[];
extern char data_ov003_021cf188[];
extern char data_ov003_021cf19c[];
extern char data_ov003_021cf1b0[];
extern char data_ov003_021cf1c8[];
extern char data_ov003_021cf1e4[];
extern char data_ov003_021cf1f8[];
extern char data_ov003_021cf214[];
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
int Ov003_LoadGraphics(Layout *base) {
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
    labels=data_ov003_021cefa0;
    MIi_CpuCopyFast(gTextPalette,(int *)0x05000000,0x20);
    Palette_MakeGradient(palette,0x3ff,0);
    MIi_CpuCopyFast((int *)palette,(int *)0x05000020,0x20);
    GraphicsLoad_Init(&obj);
    obj.task=File_Load(data_ov003_021cf0c8,4,0);
    obj.mode=3; obj.size=0x180; obj.count=0x60;
    GraphicsLoad_Run(&obj);
    Task_Invoke(obj.task);
    {
        side=*(int *)(gSharedState+0xc3c) ^ 1;
        GraphicsLoad_Init(&obj);
        obj.task=File_Load(data_ov003_021cf0e4,4,0);
        obj.mode=2; obj.size=0x200; obj.flag=1; obj.count=0; obj.z=2; obj.x=13; obj.y=3;
        GraphicsLoad_Run(&obj);
        obj.high=1; obj.z=7; obj.y=8;
        GraphicsLoad_Run(&obj);
        if(gSharedState_DuelistIds[side]==0) {
            obj.high=1; obj.z=7; obj.y=13;
            GraphicsLoad_Run(&obj);
        } else {
            Task_Invoke(obj.task);
            GraphicsLoad_Init(&obj);
            obj.task=File_Load(data_ov003_021cf100,4,0);
            obj.mode=2; obj.size=0xe80; obj.flag=1; obj.count=0; obj.z=7; obj.x=13; obj.y=13;
            GraphicsLoad_Run(&obj);
        }
        Task_Invoke(obj.task);
        color=2;
        {
            short *map=(short *)((char *)G2_GetBG1ScrPtr()+0xde); char *text;
            Text_InitArea(&gTextState,6,2);
            text=GameText_Get(0x6cc);
            Text_DrawWithOutline(&gTextState,text,G2_GetBG1CharPtr()+0x1a80,color,3,10);
            Ov003_WriteMap((int)base,map,0xd4,6,2,1);
        }
        {
            short *map=(short *)((char *)G2_GetBG1ScrPtr()+0x21e); char *text;
            Text_InitArea(&gTextState,6,2);
            text=GameText_Get(0x6cd);
            Text_DrawWithOutline(&gTextState,text,G2_GetBG1CharPtr()+0x1c00,color,3,10);
            Ov003_WriteMap((int)base,map,0xe0,6,2,1);
        }
        if(gSharedState_DuelistIds[side]==0) {
            short *map=(short *)((char *)G2_GetBG1ScrPtr()+0x35e); char *text;
            Text_InitArea(&gTextState,6,2);
            text=GameText_Get(0x6ce);
            Text_DrawWithOutline(&gTextState,text,G2_GetBG1CharPtr()+0x1d80,color,3,10);
            Ov003_WriteMap((int)base,map,0xec,6,2,1);
        } else {
            short *map=(short *)((char *)G2_GetBG1ScrPtr()+0x35c); char *text;
            Text_InitArea(&gTextState,6,3);
            MIi_CpuClearFast(0,(void *)(G2_GetBG1CharPtr()+0x1f00),0x240);
            if(gSave.chan==0) color+=8;
            text=GameText_Get(0x6d0);
            Text_DrawWithOutline(&gTextState,text,G2_GetBG1CharPtr()+0x1f00,color,10,10);
            Ov003_WriteMap((int)base,map,0xf8,6,3,1);
        }
        {
            int width; short *map;
            color=0;
            map=(short *)((char *)G2_GetBG1ScrPtr()+0x15a);
            text=Ov003_GetPlayerName((int)base,1);
            Text_InitArea(&gTextState,20,2);
            width=Text_GetWidth((const char *)text,12);
            if(width>142) {
                int length=0; unsigned n;
                for(n=0;n<(unsigned)func_020aace8((char *)text);++n) {
                    ch1=((unsigned char *)text)[n];
                    if(ch1==32) length+=6; else length+=Text_GetWidth((const char *)&ch1,12);
                    if(length>=134) {text1[n]='.';text1[n+1]='.';text1[n+2]=0;break;}
                    text1[n]=(char)ch1;
                }
                width=Text_GetWidth(text1,12);
                if(144-width>=20) color+=20; else color+=142-width;
                Text_DrawWithOutline(&gTextState,text1,G2_GetBG1CharPtr()+0x2140,color+6,1,12);
            } else {
                if(144-width>=20) color+=20; else color+=142-width;
                Text_DrawWithOutline(&gTextState,text,G2_GetBG1CharPtr()+0x2140,color+6,1,12);
            }
            Ov003_WriteMap((int)base,map,0x10a,20,2,0);
        }
        {
            int x=0; short *map=(short *)((char *)G2_GetBG1ScrPtr()+0x29a); char *text; int width;
            text=Ov003_GetDeckName((int)base,1);
            Text_InitArea(&gTextState,20,2);
            width=Text_GetWidth((const char *)text,12);
            if(144-width>=20) x+=20; else x+=142-width;
            Text_DrawWithOutline(&gTextState,text,G2_GetBG1CharPtr()+0x2640,x+6,1,12);
            Ov003_WriteMap((int)base,map,0x132,20,2,0);
        }
        if(gSharedState_DuelistIds[side]==0) {
            int x=0; char *text = Ov003_GetPlayerTitle((int)base,1); short *map=(short *)((char *)G2_GetBG1ScrPtr()+0x3da); int width;
            Text_InitArea(&gTextState,20,2);
            width=Text_GetWidth((const char *)text,12);
            if(144-width>=20) x+=20; else x+=142-width;
            Text_DrawWithOutline(&gTextState,text,G2_GetBG1CharPtr()+0x2b40,x+6,1,12);
            Ov003_WriteMap((int)base,map,0x15a,20,2,0);
        } else {
            int rank; char *text; short *map; int width;
            rank=Deck_LevelToStars(Deck_GetLevel(Deck_FindByName(Ov003_GetDeckName((int)base,1))));
            if(rank>5) rank=5;
            Text_SetLanguage(0);
            text=labels.v[rank];
            map=(short *)((char *)G2_GetBG1ScrPtr()+0x36a);
            Text_InitArea(&gTextState,10,3);
            width=Text_GetWidth((const char *)text,12);
            Text_DrawWithOutline(&gTextState,text,G2_GetBG1CharPtr()+0x3040,(80-width)/2,9,12);
            Ov003_WriteMap((int)base,map,0x182,10,3,0);
            Text_SetLanguage(gSave.chan);
        }
    }
    GraphicsLoad_Init(&obj);
    obj.task=File_Load(data_ov003_021cf120,4,0);
    obj.mode=0; obj.size=0x40; obj.count=0x40; obj.f8=-1;
    GraphicsLoad_Run(&obj);
    Task_Invoke(obj.task);
    {
        short *map=(short *)G2_GetBG0ScrPtr(); int i;
        for(i=0;i<0x300;i++) *map++=0x200a;
    }
    *(volatile int *)0x04000014=0x140;
    *(volatile int *)0x04000018=0x140;
    MIi_CpuCopyFast(gTextPalette,(int *)0x05000400,0x20);
    Palette_MakeGradient(palette,0x3ff,0);
    MIi_CpuCopyFast((int *)palette,(int *)0x05000420,0x20);
    Text_SetLanguage(gSave.chan);
    GraphicsLoad_Init(&obj);
    obj.task=File_Load(data_ov003_021cf13c,4,0);
    obj.mode=8; obj.size=0x180; obj.count=0x60;
    GraphicsLoad_Run(&obj);
    Task_Invoke(obj.task);
    {
        side=*(int *)(gSharedState+0xc3c);
        GraphicsLoad_Init(&obj);
        obj.task=File_Load(data_ov003_021cf158,4,0);
        obj.mode=7; obj.size=0x200; obj.flag=1; obj.count=0; obj.z=2; obj.x=13; obj.y=3;
        GraphicsLoad_Run(&obj);
        obj.high=1; obj.z=7; obj.y=8;
        GraphicsLoad_Run(&obj);
        if(gSharedState_DuelistIds[side]==0) {
            obj.high=1; obj.z=7; obj.y=13;
            GraphicsLoad_Run(&obj);
        } else {
            Task_Invoke(obj.task);
            GraphicsLoad_Init(&obj);
            obj.task=File_Load(data_ov003_021cf100,4,0);
            obj.mode=7; obj.size=0xe80; obj.flag=1; obj.count=0; obj.z=7; obj.x=13; obj.y=13;
            GraphicsLoad_Run(&obj);
        }
        Task_Invoke(obj.task);
        color=2;
        {
            short *map=(short *)((char *)G2S_GetBG1ScrPtr()+0xde); char *text;
            Text_InitArea(&gTextState,6,2);
            text=GameText_Get(0x6cc);
            Text_DrawWithOutline(&gTextState,text,Vram_GetBankBaseE()+0x1a80,color,3,10);
            Ov003_WriteMap((int)base,map,0xd4,6,2,1);
        }
        {
            short *map=(short *)((char *)G2S_GetBG1ScrPtr()+0x21e); char *text;
            Text_InitArea(&gTextState,6,2);
            text=GameText_Get(0x6cd);
            Text_DrawWithOutline(&gTextState,text,Vram_GetBankBaseE()+0x1c00,color,3,10);
            Ov003_WriteMap((int)base,map,0xe0,6,2,1);
        }
        if(gSharedState_DuelistIds[side]==0) {
            short *map=(short *)((char *)G2S_GetBG1ScrPtr()+0x35e); char *text;
            Text_InitArea(&gTextState,6,2);
            text=GameText_Get(0x6ce);
            Text_DrawWithOutline(&gTextState,text,Vram_GetBankBaseE()+0x1d80,color,3,10);
            Ov003_WriteMap((int)base,map,0xec,6,2,1);
        } else {
            short *map=(short *)((char *)G2S_GetBG1ScrPtr()+0x35c); char *text;
            Text_InitArea(&gTextState,6,3);
            MIi_CpuClearFast(0,(void *)(Vram_GetBankBaseE()+0x1f00),0x240);
            if(gSave.chan==0) color+=8;
            text=GameText_Get(0x6d0);
            Text_DrawWithOutline(&gTextState,text,Vram_GetBankBaseE()+0x1f00,color,10,10);
            Ov003_WriteMap((int)base,map,0xf8,6,3,1);
        }
        {
            int width; short *map;
            map=(short *)((char *)G2S_GetBG1ScrPtr()+0x15a);
            text=Ov003_GetPlayerName((int)base,0);
            Text_InitArea(&gTextState,20,2);
            width=Text_GetWidth((const char *)text,12);
            if(width>142) {
                int length=0; unsigned n;
                for(n=0;n<(unsigned)func_020aace8((char *)text);++n) {
                    ch2=((unsigned char *)text)[n];
                    if(ch2==32) length+=6; else length+=Text_GetWidth((const char *)&ch2,12);
                    if(length>=134) {text2[n]='.';text2[n+1]='.';text2[n+2]=0;break;}
                    text2[n]=(char)ch2;
                }
                width=Text_GetWidth(text2,12);
                if(144-width>=20) color+=20; else color+=142-width;
                Text_DrawWithOutline(&gTextState,text2,Vram_GetBankBaseE()+0x2140,color+6,1,12);
            } else {
                if(144-width>=20) color+=20; else color+=142-width;
                Text_DrawWithOutline(&gTextState,text,Vram_GetBankBaseE()+0x2140,color+6,1,12);
            }
            Ov003_WriteMap((int)base,map,0x10a,20,2,0);
        }
        {
            int x=0; short *map=(short *)((char *)G2S_GetBG1ScrPtr()+0x29a); char *text; int width;
            text=Ov003_GetDeckName((int)base,0);
            Text_InitArea(&gTextState,20,2);
            width=Text_GetWidth((const char *)text,12);
            if(144-width>=20) x+=20; else x+=142-width;
            Text_DrawWithOutline(&gTextState,text,Vram_GetBankBaseE()+0x2640,x+6,1,12);
            Ov003_WriteMap((int)base,map,0x132,20,2,0);
        }
        if(gSharedState_DuelistIds[side]==0) {
            int x=0; char *text = Ov003_GetPlayerTitle((int)base,0); short *map=(short *)((char *)G2S_GetBG1ScrPtr()+0x3da); int width;
            Text_InitArea(&gTextState,20,2);
            width=Text_GetWidth((const char *)text,12);
            if(144-width>=20) x+=20; else x+=142-width;
            Text_DrawWithOutline(&gTextState,text,Vram_GetBankBaseE()+0x2b40,x+6,1,12);
            Ov003_WriteMap((int)base,map,0x15a,20,2,0);
        } else {
            int rank; char *text; short *map; int width;
            rank=Duelist_GetStars(gSharedState_DuelistIds[side]);
            if(rank>5) rank=5;
            Text_SetLanguage(0);
            text=labels.v[rank];
            map=(short *)((char *)G2S_GetBG1ScrPtr()+0x36a);
            Text_InitArea(&gTextState,10,3);
            width=Text_GetWidth((const char *)text,12);
            Text_DrawWithOutline(&gTextState,text,Vram_GetBankBaseE()+0x3040,(80-width)/2,9,12);
            Ov003_WriteMap((int)base,map,0x182,10,3,0);
            Text_SetLanguage(gSave.chan);
        }
    }
    GraphicsLoad_Init(&obj);
    obj.task=File_Load(data_ov003_021cf120,4,0);
    obj.mode=5; obj.size=0x40; obj.count=0x40; obj.f8=-1;
    GraphicsLoad_Run(&obj);
    Task_Invoke(obj.task);
    {
        short *map=(short *)G2S_GetBG0ScrPtr(); int i;
        for(i=0;i<0x300;i++) *map++=0x200a;
    }
    *(volatile int *)0x04001014=0x140;
    *(volatile int *)0x04001018=0x140;
    paths[0]=buffers[0]; paths[1]=buffers[1]; paths[2]=buffers[2]; paths[3]=buffers[3];
    {
        char *text; int i; unsigned j,k;
        MIi_CpuClearFast(0,image,0x400);
        Text_InitArea(&gTextState,16,2);
        text=GameText_Get(0xcd);
        Text_DrawWithOutline(&gTextState,text,(int)image,2,2,12);
        tile=32;
        for(i=0,j=0,k=0;i<8;j+=512,k++,i+=2) {
            int source=((int)k*256)/2;
            MIi_CpuCopyFast((int *)((char *)image+source),(int *)((char *)0x06400000+tile*32+(int)j/2),0x80);
            MIi_CpuCopyFast((int *)((char *)&image[128]+source),(int *)((char *)0x06400000+tile*32+((i+1)*256)/2),0x80);
            MIi_CpuCopyFast((int *)((char *)image+source),(int *)((char *)0x06600000+tile*32+(int)j/2),0x80);
            MIi_CpuCopyFast((int *)((char *)&image[128]+source),(int *)((char *)0x06600000+tile*32+((i+1)*256)/2),0x80);
        }
    }
    {
        char *text; int i; unsigned j,k;
        MIi_CpuClearFast(0,image,0x400);
        Text_InitArea(&gTextState,16,2);
        text=GameText_Get(0xce);
        Text_DrawWithOutline(&gTextState,text,(int)image,2,2,12);
        tile=64;
        for(i=0,j=0,k=0;i<8;j+=512,k++,i+=2) {
            int source=((int)k*256)/2;
            MIi_CpuCopyFast((int *)((char *)image+source),(int *)((char *)0x06400000+tile*32+(int)j/2),0x80);
            MIi_CpuCopyFast((int *)((char *)&image[128]+source),(int *)((char *)0x06400000+tile*32+((i+1)*256)/2),0x80);
            MIi_CpuCopyFast((int *)((char *)image+source),(int *)((char *)0x06600000+tile*32+(int)j/2),0x80);
            MIi_CpuCopyFast((int *)((char *)&image[128]+source),(int *)((char *)0x06600000+tile*32+((i+1)*256)/2),0x80);
        }
    }
    MIi_CpuCopyFast(gTextPalette,(int *)0x05000340,0x20);
    MIi_CpuCopyFast(gTextPalette,(int *)0x05000740,0x20);
    Palette_MakeGradient(palette,0x3ff,0);
    MIi_CpuCopyFast((int *)palette,(int *)0x05000360,0x20);
    MIi_CpuCopyFast((int *)palette,(int *)0x05000760,0x20);
    {
        int i;
        for(i=0;i<2;i++) {
            int select=i>0?1:2;
            Ov003_LoadFigure((char *)base,i);
            Ov003_WriteSpritePaths(paths,(int)data_ov003_021cf174);
            SpriteSet_Load(&base->panels[i].large.a,&base->panels[i].large.b,&base->panels[i].large.c,0x3400,0xa0,select,(Req *)paths,0,0x20,&base->panels[i].large.out);
            Ov003_WriteSpritePaths(paths,(int)data_ov003_021cf188);
            SpriteSet_Load(&base->panels[i].medium.a,&base->panels[i].medium.b,&base->panels[i].medium.c,0x2000,0x40,select,(Req *)paths,0,0x40,&base->panels[i].medium.out);
            Ov003_WriteSpritePaths(paths,(int)data_ov003_021cf19c);
            SpriteSet_Load(&base->panels[i].small.a,&base->panels[i].small.b,&base->panels[i].small.c,0x2800,0x80,select,(Req *)paths,0,0x20,&base->panels[i].small.out);
            Ov003_WriteSpritePaths(paths,(int)data_ov003_021cf1b0);
            SpriteSet_Load(&base->buttons[i].left.a,&base->buttons[i].left.b,&base->buttons[i].left.c,0x4c00,0xc0,select,(Req *)paths,0,0x40,&base->buttons[i].left.out);
            Ov003_WriteSpritePaths(paths,(int)data_ov003_021cf1c8);
            SpriteSet_Load(&base->buttons[i].right.a,&base->buttons[i].right.b,&base->buttons[i].right.c,0x5600,0x100,select,(Req *)paths,0,0x40,&base->buttons[i].right.out);
        }
    }
    Ov003_WriteSpritePaths(paths,(int)data_ov003_021cf1e4);
    SpriteSet_Load(&base->a,&base->b,&base->c,0xc00,0,2,(Req *)paths,0,0x40,&base->out);
    GraphicsLoad_Init(&obj);
    obj.task=File_Load(Link_GetKind()==2?data_ov003_021cf1f8:data_ov003_021cf214,4,0);
    obj.mode=4; obj.f8=0; obj.flag=1; obj.size=0; obj.count=0;
    GraphicsLoad_Run(&obj);
    obj.mode=9;
    GraphicsLoad_Run(&obj);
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
