extern char *GetSystemWork(void);
extern char *SysWork_GetStoryEvent(void);
extern void *Duelist_GetState(int x);
extern unsigned int SysWork_GetTime(void);
extern void SysWork_SetPlace(unsigned int value);
extern void SysWork_SetDuelist(int value);
extern void SysWork_SetVisitEventSeen(unsigned int value);
extern unsigned int SysWork_IsVisitEventSeen(void);
extern int Story_GetEventState(void);
extern int StoryEvent_HasPendingEvent(void);
extern void StoryEvent_SetTrigger(int value);
extern int Ov011_GetHitMapColour(int this_, int flag);
extern void Ov011_UpdateAmbience(int);
extern int Ov011_FindDuelistToTalkToInPlace(int arg);
extern void Ov011_SetDuelistTalkedHere(int id, int flag);
extern int Ov011_StartStoryAndGetSpotField(void);
extern int Ov011_IsPlaceWithScene(int arg0);
extern void Ov011_LeaveMap(void);
extern unsigned int Ov011_GetPersonDuelist(int i);
extern unsigned int Ov011_GetPersonEvent(int i);
extern unsigned int Ov011_GetSlotKind(int arg0);
extern int Ov011_GetSlotPlace(int arg0);
extern int Ov011_GetPlaceField(int arg0, int arg1);
extern void Ov011_SetDuel(int a,int b,int c);
extern void Ov000_RunScriptFile(void *);
extern char gOv011_PathNoPerson[];
typedef struct {
 unsigned int pad[0x258/4];
 unsigned int unused258:10; unsigned int id:8; unsigned int rest258:14;
 unsigned int pad25c[3];
 unsigned int unused268:13; unsigned int field:4; unsigned int rest268:15;
 unsigned int pad26c[2];
 unsigned int flags274;
} State;
extern State gOv011_Map;
typedef struct { unsigned int pad[0x294/4]; unsigned int unused294:10; unsigned int id:8; unsigned int rest294:14; unsigned int pad298[6]; unsigned int flags; } Base;
extern Base gOv011_MapScene;
typedef struct {unsigned int pad[2]; unsigned int unused:8; unsigned int flag:1; unsigned int rest:23;} Actor;
void Ov011_MeetPerson(void) {
 State *s = &gOv011_Map;
 int a,b,c;
 StoryEvent_SetTrigger(6);
 Ov011_UpdateAmbience(0);
 gOv011_MapScene.flags &= ~0x100;
 if(Ov011_GetSlotKind(gOv011_MapScene.id)==1) {
  a=Ov011_GetSlotPlace(s->id);
  c=a+0x65;
  b=Ov011_FindDuelistToTalkToInPlace(a);
  SysWork_SetPlace(c);
  { unsigned int *p=(unsigned int *)(SysWork_GetStoryEvent()+0x1c); *p=(*p&~0xff)|(unsigned char)c; }
  c=Ov011_GetPlaceField(c,SysWork_GetTime());
  if(b) {
   SysWork_SetDuelist(b); Ov011_StartStoryAndGetSpotField(); Ov011_SetDuelistTalkedHere(b,1);
  } else {
   SysWork_SetDuelist(0);StoryEvent_SetTrigger(5);
   if(Story_GetEventState() || StoryEvent_HasPendingEvent()) {Ov011_StartStoryAndGetSpotField();}
   else if(Ov011_IsPlaceWithScene(s->id)) {
    Ov011_LeaveMap(); s->flags274=(s->flags274&0xe01fffff)|0x600000; s->flags274 |= 0x100;
   } else {
    Ov000_RunScriptFile(gOv011_PathNoPerson);
    *(unsigned int *)(GetSystemWork()+0x8e8)|=0x80000;
   }
  }
 } else {
  b=Ov011_GetPersonDuelist(s->id);
  if(b==0x65 && SysWork_IsVisitEventSeen()==0) {
   SysWork_SetPlace(0x65);SysWork_SetDuelist(Ov011_GetPersonEvent(s->id));SysWork_SetVisitEventSeen(1);
  } else if(b!=0x65) {
   if(((Actor *)Duelist_GetState(b))->flag==0) {
    if(s->field==0) { unsigned int v=Ov011_GetHitMapColour(*(int *)((char *)s+0x21c)>>12,*(int *)((char *)s+0x220)>>12); unsigned int *p=(unsigned int *)((char *)s+0x268); *p=((v<<28)>>15)|(*p&~0x1e000); }
    SysWork_SetDuelist(b);Ov011_SetDuelistTalkedHere(b,1);
   } else StoryEvent_SetTrigger(5);
  } else StoryEvent_SetTrigger(5);
  c=Ov011_StartStoryAndGetSpotField();
 }
 if((*(unsigned int *)(SysWork_GetStoryEvent()+0x10)&0x100) || (*(unsigned int *)(SysWork_GetStoryEvent()+0x10)&0x200)) Ov011_SetDuel(b,0,c);
 else { unsigned int *p=(unsigned int *)(SysWork_GetStoryEvent()+0x1c); *p &=~0xff; }
}





