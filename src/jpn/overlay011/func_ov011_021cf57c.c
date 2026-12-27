typedef unsigned int u32;
struct View { char pad[0x220]; int f220; char pad224[0x8c]; unsigned low:21; unsigned state:8; unsigned hi:3; };
struct Config { char pad[0x1e4]; int f1e4; int f1e8; u32 f1ec; char pad1f0[0x70]; u32 f260; int f264; u32 f268; u32 f26c; u32 f270; unsigned low:21; unsigned state:8; unsigned hi:3; unsigned mode:4; unsigned flag:1; unsigned rest:27; };
extern struct View data_ov011_021d3f20;
extern struct Config gOv011_Map;
extern char *GetSystemWork(void);
extern int SysWork_GetNextScene(void);
extern char *SysWork_GetStoryEvent(void);
extern int Story_GetEventState(void);
extern int StoryEvent_PreviewScript(char *);
extern int StoryEvent_HasPendingEvent(void);
extern void StoryEvent_SetTrigger(int);
extern void Story_PrepareScript(void);
extern void Ov000_SetWindowStyle(unsigned int);
extern unsigned Ov000_GetWindowStyle(void);
extern void Ov000_HideTimeBar(unsigned int);
extern void Ov000_LoadWindowFrame(int);
extern unsigned Ov000_IsWindowOpen(void);
extern void Ov000_SetNameColour(unsigned int);
extern void Ov000_ShowFinger(unsigned int);
extern int Ov000_IsWindowMoving(void);
extern void Ov011_HideWindow(void);
extern void Ov011_UpdateAmbience(int);
extern void Ov011_StartHighlight(void);
extern void Ov011_EndHighlight(void);
extern unsigned Ov011_GetHighlightPhase(void);
extern void Ov011_ShowChoiceText(void);
extern void Ov011_UpdateChoice(void);
extern void Ov011_PlacePeople(void);
extern void Ov011_MeetPerson(void);
/* Original calls supply no argument although the C definition takes void *. */
extern void Ov011_ShowWindow();
extern void Ov000_StartScript(int);
extern void Ov000_PauseScript(int);
extern int Ov000_IsScriptDone(void);
void Ov011_UpdateScript(void) {
 struct Config *p = &gOv011_Map;
 switch (data_ov011_021d3f20.state) {
 case 0: break;
 case 1:
  if (Ov000_GetWindowStyle() && Ov000_IsWindowOpen()) Ov011_HideWindow();
  p->state++;
  break;
 case 2:
  if (Ov000_IsWindowMoving() == 0) {
   p->f1e4 = 0; p->f1ec = 0;
   if (p->mode == 1) {
    StoryEvent_PreviewScript((char *)p + 0x1dc);
    Story_PrepareScript();
    Ov000_StartScript(*(int *)SysWork_GetStoryEvent());
    *(u32 *)((char *)p + 0x278) &= ~0x10;
    Ov011_UpdateAmbience(0);
   } else Ov011_MeetPerson();
   Ov000_PauseScript(1);
   Ov000_HideTimeBar(1);
   Ov000_SetWindowStyle(0);
   {
    struct Config *q = &gOv011_Map;
    int ok;
    if (data_ov011_021d3f20.f220) ok=0;
    else if ((*(u32 *)(GetSystemWork()+0x8e8)<<11)>>31) ok=0;
    else if ((*(u32 *)(GetSystemWork()+0x8e8)<<12)>>31) ok=1;
    else if ((*(u32 *)((char *)q+0x274)<<23)>>31) ok=0;
    else if (q->f1ec & 0x3e000) ok=0;
    else ok=1;
    if (ok && Ov000_IsWindowOpen()==0) {
     *(u32 *)(GetSystemWork()+0x8e8) &= ~0x80000;
     Ov011_ShowWindow();
    }
   }
   *(u32 *)(GetSystemWork()+0x8e8) &= ~0x100000;
   Ov000_LoadWindowFrame(0);
   Ov000_SetNameColour(9);
   Ov011_EndHighlight();
   p->state++;
  }
  Ov011_UpdateChoice();
  break;
 case 3:
  if (Ov000_IsWindowMoving()==0 && Ov011_GetHighlightPhase()==0) {
   if (p->f264==1) {
    *(unsigned short *)0x0400000c=(*(unsigned short *)0x0400000c & ~3)|1;
    *(unsigned short *)0x0400000e=(*(unsigned short *)0x0400000e & ~3)|1;
   }
   Ov000_ShowFinger(0);
   Ov000_PauseScript(0);
   p->state++;
  }
  Ov011_UpdateChoice();
  break;
 case 4:
  if (Ov000_IsScriptDone()==0) return;
  *(unsigned short *)0x0400000e=(*(unsigned short *)0x0400000e & ~3)|2;
  Ov000_ShowFinger(1);
  if (SysWork_GetNextScene()==0) {
   unsigned v, w;
   StoryEvent_SetTrigger(5);
   v=StoryEvent_HasPendingEvent();
   w = Story_GetEventState();
   p->flag = w | v;
   if ((*(u32 *)((char *)p+0x278)<<27)>>31 == 0) Ov011_PlacePeople();
   if (p->f264 && ((*(u32 *)((char *)p+0x278)<<27)>>31)==0 && ((*(u32 *)((char *)p+0x274)<<23)>>31)==0) Ov011_HideWindow();
   *(u32 *)((char *)p+0x274)&=~0x100;
   p->f260 &= ~0x100000;
  }
  p->state++;
  break;
 case 5:
  if (Ov000_IsWindowMoving()) return;
  if (Ov000_IsWindowOpen()==0) {
   if(p->f264==0) Ov000_SetWindowStyle(0); else Ov000_SetWindowStyle(1);
   Ov000_HideTimeBar(0); Ov000_LoadWindowFrame(0); Ov011_ShowWindow();
  }
  p->state++;
  break;
 case 6:
  if(Ov000_IsWindowMoving()) return;
  Ov011_StartHighlight();
  if(SysWork_GetNextScene()==0 && ((*(u32 *)((char *)p+0x278)<<27)>>31)==0) Ov011_ShowChoiceText();
  p->state=0;
  break;
 }
}





