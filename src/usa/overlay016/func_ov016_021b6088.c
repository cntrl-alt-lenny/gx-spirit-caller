#include <nitro/g2.h>
#include <nitro/mi.h>

typedef struct {
 unsigned int a,b; unsigned char pad8[0x14];
 struct { unsigned int low8:8; unsigned int:24; };
 unsigned char pad20[4];
 struct { unsigned int:17; unsigned int mid4:4; unsigned int:11; };
} state_t;
typedef struct { int a,b,count,value,field10; char pad[0x10]; int field24; } Input;
typedef struct { char pad[0x54]; int value; char rest[0x34]; } Entry;
typedef struct { char pad[0x1dc]; int position,x,unused,y; } State;
typedef struct { char pad[0xd8]; unsigned short active; } StateC;
extern char gOv016_Roster[];
extern char gOv016_SceneState[];
extern state_t gTextState;
extern State gOv016_FriendInfo;
extern StateC data_ov016_021bb264;
extern void Text_InitArea(state_t *p, int a, int b);
extern char *GameText_Get(int id);
extern int Text_GetWidth(char *text, int font);
extern void Text_DrawWithOutline(int a0,char *a1,int a2,int a3,int a4,int a5);
extern int Ov016_SetScrollBar(Input *arg);
extern void Ov016_InitFriendInfo(State *s);
int Ov016_OpenRoster(Input *p) {
 char *table = gOv016_SceneState;
 void *text;
 char *bg;
 MIi_CpuClearFast(0,gOv016_Roster,0x28);
 p->field10=0;
 p->field24=0;
 MIi_CpuClearFast(0,G2_GetBG0CharPtr()+0x40,0x580);
 Text_InitArea(&gTextState,0x16,2);
 text=GameText_Get(0x6b9);
 bg=G2_GetBG0CharPtr();
 Text_DrawWithOutline((int)&gTextState,text,(int)(bg+0x40),(0xb0-Text_GetWidth(GameText_Get(0x6b9),0xc))/2+1,2,0xc);
 for(p->count=0;p->count<0x3c;p->count++) {
  if (*(int *)(table+p->count*0x54+0x8c)==0) break;
 }
 Ov016_SetScrollBar(p);
 *(int *)0x04000014=0x160;
 *(int *)0x04000018=0x160;
 gOv016_FriendInfo.position=0;
 data_ov016_021bb264.active=1;
 gOv016_FriendInfo.x=-128;
 gOv016_FriendInfo.y=-184;
 Ov016_InitFriendInfo(&gOv016_FriendInfo);
 return 1;
}
