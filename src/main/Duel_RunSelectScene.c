#include <nitro/types.h>
#include <nitro/g2.h>
#include <nitro/mi.h>
#include <nitro/os_format.h>

typedef struct {
 char p0[0x38]; u32 f38; char p3c[0xb30];
 int state; u32 row; int drawn; u32 digit; char p7c[8];
 u32 b84,b88,b8c; char p90[0x10]; int ba0; char pa4[0xc];
 int bb0,bb4; char pb8[4]; int bbc[2]; int bc4[2];
 char pcc[0x6c]; u32 c38; int c3c,c40,c44,c48;
 char pc4c[0x218]; unsigned flag0:1; unsigned flag1:1; unsigned :30;
} State;
typedef struct { unsigned a,b; unsigned char pad8[0x14]; unsigned low8:8; unsigned :24; unsigned char pad20[4]; unsigned :17; unsigned mid4:4; unsigned :11; } state_t;
extern State gSharedState;
typedef struct { char pad[0x54]; unsigned short pressed; unsigned short repeat; } Pad;
extern char gKeys[];
extern int gSharedState_DeckIndices[];
extern struct { int x; unsigned bits:3; unsigned :29; } gSave;
extern state_t gTextState;
extern char gDuelSelectCardDataWork[],gSave_Name[];
extern int data_020c4ee8[],gDuelSelectPlaceNames[];
extern s8 gDuelSelectYouName[],gDuelSelectPlayerLineFormat[],gDuelSelectYourDeckText[],gDuelSelectLineFormat[],gDuelSelectHumanVsCpuText[],gDuelSelectCpuVsCpuText[],gDuelSelectCpuVsHumanText[],gDuelSelectFirstPlayerFormat[],gDuelSelectJankenOrderText[],gDuelSelectTimeLimitFormat[],gDuelSelectTimeLimitOnText[],gDuelSelectNoText[],gDuelSelectRandomFormat[],gDuelSelectFormatLabel[],gDuelSelectPlaceFormat[],gDuelSelectPuzzleFormat[],gDuelSelectPaletteSwapFormat[],gDuelSelectOnText[],gDuelSelectOffText[],gDuelSelectAgingFormat[],gDuelSelectCursorText[];
extern void Text_LoadFonts(int mask);
extern int CardData_SetWork(void *files);
extern void GameText_Load(int);
extern int Deck_GetCount(void),Deck_GetDuelist(int index),Puzzle_GetCount(void),
        Puzzle_GetFile(int puzzle);
extern void Text_InitArea(state_t*text,int width,int height),Text_SetLanguage(int language);
extern char *GameText_Get(int id);
extern char *Deck_GetName(int index);
extern void Text_Draw(void *text, s8 *string, void *tiles, int x, int y, int size);
/* Draw the menu labels using the Japanese layout. */
extern void Text_DrawMixed4bpp(void *text, s8 *string, void *tiles, int x, int y, int size);
extern void Duel_SetUpFixedOpponent(int unused0);
extern void Duel_SetUpPuzzle(int puzzle,int level),GameText_Free(void),CardData_Free(void),
        Text_FreeFonts(void),Scene_SetFunction(void*scene);
extern int Duel_RunScene(void);
#define S gSharedState
#define PAD (*(Pad *)gKeys)
#define K PAD.repeat
int Duel_RunSelectScene(void) {
 int i,n;
 int digits[5];
 s8 buf[256];
 switch(S.state) {
 case 0:
 S.c3c=0; S.c48=0; S.c38=(unsigned short)S.f38; S.bc4[0]=0; S.bc4[1]=1; S.bb0=0; S.bb4=-1; S.c40=0; S.flag0=1;
 S.state++; S.row=0; S.drawn=0; S.digit=0;
 Text_LoadFonts(2); CardData_SetWork(gDuelSelectCardDataWork); GameText_Load(0); break;
 case 1:
 if (!S.drawn || K) {
 S.drawn=1;
 { int u=(K&0x80) && S.row<10; int d=(K&0x40) && S.row>0; int v=S.row-d; S.row=v+u; }
 switch(S.row) {
 case 0: case 1: { int u=(K&0x10)&&gSharedState_DeckIndices[S.row]<Deck_GetCount()-1; int d=(K&0x20)&&gSharedState_DeckIndices[S.row]>0; int v=gSharedState_DeckIndices[S.row]-d; gSharedState_DeckIndices[S.row]=v+u; break; }
 case 2: { int u=(K&0x10)&&S.c40<2; int d=(K&0x20)&&S.c40>0; int v=S.c40-d; S.c40=v+u; break; }
 case 3: { int u=(K&0x10)&&S.c48<2; int d=(K&0x20)&&S.c48>0; int v=S.c48-d; S.c48=v+u; break; }
 case 4: { int u=(K&0x10)&&S.bb0<1; int d=(K&0x20)&&S.bb0>0; int v=S.bb0-d; S.bb0=v+u; break; }
 case 5: {
 { int u=(K&0x200)&&S.digit<4; int d=(K&0x100)&&S.digit>0; int v=S.digit-d; S.digit=v+u; }
 n=S.c38;
 for(i=0;i<5;i++) { digits[i]=n%10; n/=10; }
 { int u=(K&0x10)&&digits[S.digit]<9; int d=(K&0x20)&&digits[S.digit]>0; int v=digits[S.digit]-d; digits[S.digit]=v+u; }
 S.c38=0;
 for(i=4;i>=0;i--) S.c38=S.c38*10+digits[i];
 S.c38 = S.c38<0xffff ? S.c38 : 0xffff;
 break; }
 case 6: { int u=(K&0x10)&&S.b88<3; int d=(K&0x20)&&S.b88>0; int v=S.b88-d; S.b88=v+u; break; }
 case 7: { int u=(K&0x10)&&S.b84<64; int d=(K&0x20)&&S.b84>0; int v=S.b84-d; S.b84=v+u; break; }
 case 8: { int u=(K&0x10)&&S.b8c<Puzzle_GetCount()-1; int d=(K&0x20)&&S.b8c>0; int v=S.b8c-d; S.b8c=v+u; break; }
 case 9: { int u=(K&0x10)&&S.flag0<1; int d=(K&0x20)&&S.flag0>0; int v=S.flag0-d; S.flag0=v+u; break; }
 case 10: { int u=(K&0x10)&&S.flag1<1; int d=(K&0x20)&&S.flag1>0; int v=S.flag1-d; S.flag1=v+u; break; }
 }
 { State *menu; int j, line=0; int n;
 Text_InitArea(&gTextState,32,24);
 MIi_CpuClearFast(0,G2_GetBG1CharPtr(),0x8000); Text_SetLanguage(0);
 menu=&S;
 for(j=0;j<2;j++) {
 char *name;
 n=menu->bc4[j];
 if(n==0) { menu->bbc[j]=0; OS_SPrintf(buf,gDuelSelectPlayerLineFormat,j,n,gDuelSelectYouName,gDuelSelectYourDeckText); }
 else if(n<Deck_GetCount()) {
 menu->bbc[j]=Deck_GetDuelist(n);
 Text_SetLanguage(gSave.bits);
 if(menu->bbc[j]==0) name=gSave_Name; else name=GameText_Get(menu->bbc[j]+0x578);
 OS_SPrintf(buf,gDuelSelectLineFormat,j,n,name,Deck_GetName(n));
 }
 Text_Draw(&gTextState,buf,G2_GetBG1CharPtr(),16,(line+1)*10,10);
 line++;
 }
 Text_SetLanguage(0);
 switch(S.c40) {
 case 0: OS_SPrintf(buf,gDuelSelectHumanVsCpuText); break;
 case 1: OS_SPrintf(buf,gDuelSelectCpuVsCpuText); break;
 case 2: OS_SPrintf(buf,gDuelSelectCpuVsHumanText); break;
 }
 Text_DrawMixed4bpp(&gTextState,buf,G2_GetBG1CharPtr(),16,(line+1)*10,10);
 if(S.c48<2) OS_SPrintf(buf,gDuelSelectFirstPlayerFormat,S.c48); else OS_SPrintf(buf,gDuelSelectJankenOrderText);
 Text_DrawMixed4bpp(&gTextState,buf,G2_GetBG1CharPtr(),16,(line+2)*10,10);
 OS_SPrintf(buf,gDuelSelectTimeLimitFormat,S.bb0?gDuelSelectTimeLimitOnText:gDuelSelectNoText);
 Text_DrawMixed4bpp(&gTextState,buf,G2_GetBG1CharPtr(),16,(line+3)*10,10);
 OS_SPrintf(buf,gDuelSelectRandomFormat,S.c38);
 Text_DrawMixed4bpp(&gTextState,buf,G2_GetBG1CharPtr(),16,(line+4)*10,10);
 OS_SPrintf(buf,gDuelSelectFormatLabel,data_020c4ee8[S.b88]);
 Text_DrawMixed4bpp(&gTextState,buf,G2_GetBG1CharPtr(),16,(line+5)*10,10);
 OS_SPrintf(buf,gDuelSelectPlaceFormat,gDuelSelectPlaceNames[S.b84]);
 Text_DrawMixed4bpp(&gTextState,buf,G2_GetBG1CharPtr(),16,(line+6)*10,10);
 OS_SPrintf(buf,gDuelSelectPuzzleFormat,Puzzle_GetFile(S.b8c));
 Text_DrawMixed4bpp(&gTextState,buf,G2_GetBG1CharPtr(),16,(line+7)*10,10);
 OS_SPrintf(buf,gDuelSelectPaletteSwapFormat,S.flag0?gDuelSelectOnText:gDuelSelectOffText);
 Text_DrawMixed4bpp(&gTextState,buf,G2_GetBG1CharPtr(),16,(line+8)*10,10);
 OS_SPrintf(buf,gDuelSelectAgingFormat,S.flag1?gDuelSelectOnText:gDuelSelectOffText);
 Text_DrawMixed4bpp(&gTextState,buf,G2_GetBG1CharPtr(),16,(line+9)*10,10);
 Text_DrawMixed4bpp(&gTextState,gDuelSelectCursorText,G2_GetBG1CharPtr(),0,(S.row+1)*10,10);
 }
 }
 if(PAD.pressed&0xc00) { Duel_SetUpFixedOpponent(0); S.state++; }
 else if(PAD.pressed&3) {
 if(S.b88==3) Duel_SetUpPuzzle(S.b8c,0);
 else switch(S.c40) {
 case 0: S.c3c=0; S.c40=0; S.c44=1; break;
 case 1: S.c3c=0; S.c40=1; S.c44=1; break;
 case 2: S.c3c=1; S.c44=0; S.c40=1; break;
 }
 S.bb4 = (S.bb0 && S.b88==1) ? 0x23280 : -1;
 S.state++;
 }
 break;
 case 2:
 GameText_Free(); CardData_Free(); Text_FreeFonts(); S.ba0=0; Scene_SetFunction(Duel_RunScene); return 0;
 }
 return 0;
}
