
extern unsigned int Touch_IsReleased(void);
extern unsigned int Touch_IsHeld(void);
extern int Card_HasDuelUseMark(int card);
extern int Link_IsConnected(void);
typedef struct { int f0,f4,f8,fc,f10,f14,f18,f1c; unsigned flag:1; unsigned scroll:1; unsigned :30; } Slot;
typedef struct { int field_00; char pad04[0x3c]; int field_40,field_44,field_48,field_4c,field_50,field_54,field_58,field_5c; char pad60[0x14]; int field_74; } obj_021bbdc0_t;
typedef struct { int key,val,pad; } Ent;
typedef struct { char pad0[0x14]; int n; Ent ents[1]; } Obj;
typedef struct { Obj *obj; char pad[0x3c]; int mode,f44,selected,index,slot; char pad54[0x4c]; Slot slots[1]; } State;
struct Ov006Obj6a58 { int f_0,f_4,f_8; char pad_c[8]; int f_14,f_18; };
typedef struct { short x,y; int pad,value; } Layout;
typedef struct { int type; union { struct { int a,b; } pos; unsigned long long pair; } data; } Hit;
extern unsigned short gKeys[];
extern int gSharedState[];
typedef struct { int a,top,limit,d,row,f,drag; } Slider;
extern Slider gOv005_ScrollBar;
extern char gOv006_CardStore[];
extern int gOv006_Popup[],gOv006_Dialog[];
extern char gOv006_Drag[];
extern int gOv006_CardInfo[];
extern char gOv006_ModelView[];
extern Layout gOv006_MenuItemsDeckEdit[],gOv006_MenuItemsTradeList[],gOv006_MenuItemsOther[];
extern void Touch_GetPoint(int *,int *);
extern unsigned int Touch_IsPressed(void),Touch_IsReleased(void),Touch_IsHeld(void);
extern int Card_WasObtained(int),Card_HasDuelUseMark(int);
extern int Link_GetKind(void),Link_IsConnected(void);
extern int Sound_FadeOut(unsigned int,int);
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int,int,int,int);
extern void Ov005_UpdateScrollBar(void *);
extern unsigned short Ov006_GetShownCard(char *,int,int,int);
extern short Ov006_GetSectionStart(char *,int,int,int);
extern int Ov006_GetCardAmount(char *,int,unsigned short);
extern int Ov006_GetSortOrder(int,int),Ov006_GetFilter(int,int,int);
extern int Ov006_PressListButton(char *);
extern int Ov006_UpdateListBackground(obj_021bbdc0_t *);
extern int Ov006_UpdateListCursors(State *);
extern void Ov006_UpdateListCards(void *),Ov006_UpdateListButtons(void *,int,int,int,int);
extern void Ov006_UpdateTimeAndDifference(void *,int,int),Ov006_UpdateListIcons(void *,int,int);
extern int Ov006_GetSelectedIndex(char *,int),Ov006_SelectIndex(char *,int,int);
extern int Ov006_BringRowIntoView(void *,int),Ov006_OpenListMenu(void *);
extern int Ov006_ToggleListView(char *),Ov006_RunListRequest(char *);
extern int Ov006_AskToFinishDeck(int *),Ov006_AskToFinishSideExchange(char *),Ov006_AskToFinishTradeList(void *);
struct Object;
struct Obj;
extern int Ov006_UpdateListView(struct Object *),Ov006_SetUpListScrollBar(struct Obj *);
extern int Ov006_UpdateHasFilter(int *);
/* This caller passes self through to the timer calculation in Ov006_GetFramesLeft. */
extern int Ov006_GetSecondsLeft(char *self);
extern int Ov006_FindTouchedInList(void *,int,int,int,int,Hit *);
extern int Ov006_DrawLimitName(int *);
extern void Ov006_DrawCardPack(void *),Ov006_DrawListRows(void *),Ov006_DrawKindCounts(void *),Ov006_DrawListCounts(void *);
extern int Ov006_SetModelCard(void *,int),Ov006_SetModelSecondView(void *,int),Ov006_IsModelSecondView(void *);
extern int Ov006_ShowCardInfo(struct Ov006Obj6a58 *,int);
extern int Ov006_IsCardInfoShown(void *),Ov006_SetInfoCard(int *,int,int),Ov006_SetInfoUnknown(void *,int),Ov006_SetInfoSecondView(void *,int),Ov006_IsInfoSecondView(void *);
extern int Ov006_UpdatePopup(int *),Ov006_ClosePopup(int *);
extern int Ov006_GetValueOfIcon(int,int,int);
extern int Ov006_UpdateDialog(char *),Ov006_CloseDialog(int *),Ov006_UpdateDrag(char *);
extern int Ov006_StartDrag(int *,int,int,int,int,int);
typedef struct { int field0,field4; } pair_t;
extern int Ov006_StopDrag(void *),Ov006_SetDragSource(pair_t *,int,int);
#define F(o) (*(int *)(self+(o)))
typedef enum { FALSE,TRUE } Bool;
static inline Bool active(int *p) { return *p!=0; }
static inline Bool sameHit(Hit *x, Hit *y) {
 if(x->type==y->type) {
  if (x->data.pair==y->data.pair) return TRUE;
 }
 return FALSE;
}
int Ov006_UpdateListInput(char *self) {
 int keys=gKeys[0x2a];
 int repeat=gKeys[0x2b];
 int held=gKeys[0x2c];
 int refresh=0;
 int update=0;
 int redraw=0;
 Slider *slider=&gOv005_ScrollBar;
 char *cards=gOv006_CardStore;
 int *menu=gOv006_Popup;
 int *dialog=gOv006_Dialog;
 char *drag=gOv006_Drag;
 int n,low,high,i,v,id;
 int x2,y2,x,y;
 Slot *slot;
 int width;
 Slot *current;
 int valid;
 Hit other,hit;
 Slot old;
 Layout *layout;
 F(0x54)=-1;
 if(F(0x40)==1 && F(0x74)) {
  n=Ov006_GetSecondsLeft(self);
  if(n>=0 && n<=20 && n!=F(0x6c)) Sound_PlayEffect(0x8e,-1,0,1);
  F(0x6c)=n;
 }
 if(F(0x88)) {
  if(Ov006_RunListRequest(self)) {
   Ov006_UpdateListView((struct Object *)self); Ov006_SetUpListScrollBar((struct Obj *)self); refresh=1; update=1;
  }
 } else if(active(menu)) {
  if(Ov006_UpdatePopup(menu)) {
   slot=(Slot *)(self+0xa0)+F(0x50);
   n=menu[0x1b]; v=menu[0x1d];
   if(n>=0) {
    switch(v) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12:
     switch(n) {
     case 0: i=0; goto selectSlot;
     case 1: case 4: i=1; goto selectSlot;
     case 2: i=2; goto selectSlot;
     case 3: i=3;
     selectSlot:
      F(0x88)=1; F(0x8c)=i; F(0x90)=F(0x50);
      if(F(0x50)==4) F(0x90)=menu[0x1c];
      break;
     case 5:
      id=Ov006_GetSelectedIndex(self,F(0x50));
      id=Ov006_GetShownCard(cards,F(0x50),id,slot->flag);
      F(0x88)=2; F(0x8c)=id; break;
     case 6: case 7:
      id=Ov006_GetSelectedIndex(self,F(0x50));
      id=Ov006_GetShownCard(cards,F(0x50),id,slot->flag);
      F(0x88)=3; F(0x8c)=id; break;
     }
     break;
    case 13:
     i=Ov006_GetValueOfIcon((int)menu,1,n);
     if(i!=Ov006_GetSortOrder((int)cards,F(0x50))) { F(0x88)=4; F(0x8c)=i; }
     break;
    case 14:
     i=Ov006_GetValueOfIcon((int)menu,2,n);
     if(i!=Ov006_GetFilter((int)cards,F(0x50),0)) { F(0x88)=5; F(0x8c)=0; F(0x90)=i; }
     break;
    case 15:
     i=Ov006_GetValueOfIcon((int)menu,3,n);
     if(i!=Ov006_GetFilter((int)cards,F(0x50),1)) { F(0x88)=5; F(0x8c)=1; F(0x90)=i; }
     break;
    case 16:
     i=Ov006_GetValueOfIcon((int)menu,4,n);
     if(i!=Ov006_GetFilter((int)cards,F(0x50),2)) { F(0x88)=5; F(0x8c)=2; F(0x90)=i; }
     break;
    case 17:
     i=Ov006_GetValueOfIcon((int)menu,5,n);
     if(i!=Ov006_GetFilter((int)cards,F(0x50),3)) { F(0x88)=5; F(0x8c)=3; F(0x90)=i; }
     break;
    case 18:
     i=Ov006_GetValueOfIcon((int)menu,6,n);
     if(i!=Ov006_GetFilter((int)cards,F(0x50),4)) { F(0x88)=5; F(0x8c)=4; F(0x90)=i; }
     break;
    case 19:
     i=Ov006_GetValueOfIcon((int)menu,7,n);
     if(i!=Ov006_GetFilter((int)cards,F(0x50),5)) { F(0x88)=5; F(0x8c)=5; F(0x90)=i; }
     break;
    case 20:
     i=Ov006_GetValueOfIcon((int)menu,8,n);
     if(i!=Ov006_GetFilter((int)cards,F(0x50),6)) { F(0x88)=5; F(0x8c)=6; F(0x90)=i; }
     break;
    case 21: case 22: case 23: case 24: case 25: case 26: case 27: case 28: case 29:
     v=Ov006_GetSectionStart(cards,F(0x50),n,slot->flag);
     if(Ov006_SelectIndex(self,F(0x50),v)) refresh=1;
     break;
    }
   }
   if(refresh) { Ov006_UpdateListView((struct Object *)self); Ov006_SetUpListScrollBar((struct Obj *)self); update=1; }
   Ov006_ClosePopup(menu);
  }
 } else if(active(dialog)) {
  if(Ov006_UpdateDialog((char *)dialog)) {
   n=dialog[0x12]; v=dialog[0x13];
   switch(v) {
   case 18: case 21: case 23:
    if(n==0) { Ov006_CloseDialog(dialog); F(0x44)=0; return 1; } break;
   case 20:
    Ov006_CloseDialog(dialog); F(0x44)=2; return 1;
   }
   Ov006_CloseDialog(dialog);
  }
 } else if(*(int *)(drag+8)) {
  if(Ov006_UpdateDrag(drag)) {
   Touch_GetPoint(&x2,&y2);
   Ov006_FindTouchedInList(self,x2,y2,0,F(0x50)!=4,&other);
   if(other.type==1 && (v=other.data.pos.a)>=14 && v<=17) {
    F(0x88)=1; F(0x8c)=v-14; F(0x90)=F(0x58);
   } else if(other.type==4) { F(0x88)=1; F(0x8c)=F(0x50); F(0x90)=F(0x58); }
   Ov006_StopDrag(drag);
  }
 } else if(F(0x7c)) {
  if(Touch_IsHeld() || Touch_IsReleased()) {
   Touch_GetPoint(&x,&y);
   slot=(Slot *)(self+0xa0)+F(0x50);
   if(slot->scroll) {
    i=slot->f8; Ov005_UpdateScrollBar(slider); slot->f8=slider->top; slot->f4=slider->row;
    if(slot->f8!=i) refresh=1;
    if(slider->drag) goto finishInput;
   }
   {
    if(Ov006_FindTouchedInList(self,x,y,1,0,&hit)) {
     switch(hit.type) {
     case 1:
      i=hit.data.pos.a; F(0x54)=i;
      if(i>=0 && i<=13 && i!=0 && i!=5) {
       int n,high;
       Layout *layout;
       switch(F(0x40)) {
       case 0: case 3: layout=gOv006_MenuItemsDeckEdit; high=12; break;
       case 2: layout=gOv006_MenuItemsTradeList; high=11; break;
       default: layout=gOv006_MenuItemsOther; high=3; break;
       }
       for(n=0;n<high;layout++,n++) if(layout->value==i) { F(0x4c)=n; break; }
       F(0x48)=0;
      }
      if(!slot->flag && hit.data.pos.a>=22 && hit.data.pos.a<=29) {
       if(hit.data.pos.a>=22 && hit.data.pos.a<=25) n=hit.data.pos.a-22; else n=hit.data.pos.a-26;
       if(n!=slot->f4) redraw=1;
       slot->f4=n; F(0x48)=1;
      }
      break;
     case 2:
      if(hit.data.pos.a!=slot->f0 || hit.data.pos.b!=slot->f4) redraw=1;
      slot->f0=hit.data.pos.a; slot->f4=hit.data.pos.b; F(0x48)=1;
      break;
     }
    }
    if(Touch_IsPressed()) { unsigned long long pair; F(0x94)=hit.type; pair=hit.data.pair; F(0x98)=(int)pair; F(0x9c)=(int)(pair>>32); }
    else if(Touch_IsReleased()) {
     if(sameHit(&hit,(Hit *)(self+0x94))) if(Ov006_PressListButton(self)) return 1;
    }
    if(Touch_IsPressed() && (unsigned)F(0x40)<=3) {
     if(hit.type==2 && F(0x50)!=4) {
      n=Ov006_GetSelectedIndex(self,F(0x50));
      if(n>=0) {
       unsigned short i=Ov006_GetShownCard(cards,F(0x50),n,slot->flag);
       if(Ov006_GetCardAmount(cards,F(0x50),i)>0) {
        Sound_FadeOut(0x38,0); Sound_PlayEffect(0x83,-1,0,1);
        Ov006_SetDragSource((pair_t *)drag,F(0x50),slot->flag);
        Ov006_StartDrag((int *)drag,x-16,y-16,slot->f0,slot->f4,i);
        F(0x58)=F(0x50);
       }
      }
     } else if(hit.type==3) {
      Sound_FadeOut(0x38,0); Sound_PlayEffect(0x83,-1,0,1);
      Ov006_SetDragSource((pair_t *)drag,F(0x50),1);
      Ov006_StartDrag((int *)drag,x-16,y-16,slot->f0,slot->f4,hit.data.pos.b);
      F(0x58)=hit.data.pos.a;
     }
    }
   }
  } else if((keys&1) && F(0x48)==0) {
   switch(F(0x40)) {
   case 0: case 3: layout=&gOv006_MenuItemsDeckEdit[F(0x4c)]; break;
   case 2: layout=&gOv006_MenuItemsTradeList[F(0x4c)]; break;
   default: layout=&gOv006_MenuItemsOther[F(0x4c)]; break;
   }
   F(0x54)=layout->value;
   if(Ov006_PressListButton(self)) return 1;
   F(0x54)=-1;
  } else if((keys&1) && F(0x48)==1) {
   switch(F(0x40)) {
   case 0: case 1: case 2: case 3:
    refresh=Ov006_BringRowIntoView(self,F(0x50));
    if(Ov006_OpenListMenu(self)) Sound_PlayEffect(0x46,-1,0,1);
    break;
   }
  } else if((keys&2) && F(0x50)==4) {
   Sound_PlayEffect(0x91,-1,0,1); F(0x50)=F(0x5c);
   Ov006_UpdateListBackground((obj_021bbdc0_t *)self); Ov006_UpdateListView((struct Object *)self); Ov006_SetUpListScrollBar((struct Obj *)self);
   refresh=1; Ov006_DrawKindCounts(self); Ov006_UpdateListButtons(self,0,1,0,0);
  } else if(keys&2) {
   switch(F(0x40)) {
   case 0: case 3:
    if(Ov006_AskToFinishDeck((int *)self)) Sound_PlayEffect(0x46,-1,0,1); else Sound_PlayEffect(0x43,-1,0,1); break;
   case 1:
    if(Ov006_AskToFinishSideExchange(self)) Sound_PlayEffect(0x46,-1,0,1); else Sound_PlayEffect(0x43,-1,0,1); break;
   case 2: Ov006_AskToFinishTradeList(self); Sound_PlayEffect(0x46,-1,0,1); break;
   default: Sound_PlayEffect(0x42,-1,0,1); F(0x44)=0; return 1;
   }
  } else if(keys&4) {
   Sound_PlayEffect(0x46,-1,0,1); Ov006_ToggleListView(self); Ov006_UpdateListView((struct Object *)self); Ov006_SetUpListScrollBar((struct Obj *)self); refresh=1;
  } else if(keys&0x400) {
   Sound_PlayEffect(0x46,-1,0,1); F(0x48)=F(0x48)==0 ? 1:0;
  } else if((keys&0x300) && F(0x40)!=6 && F(0x50)!=4) {
   Sound_PlayEffect(0x56,-1,0,1);
   switch(F(0x40)) {
   case 0: case 3: case 5: low=0; high=3; break;
   case 1: low=1; high=2; break;
   case 2: low=0; high=1; break;
   case 6: low=0; high=low; break;
   default: low=1; high=3; break;
   }
   if(keys&0x200) { F(0x50)--; if(F(0x50)<low) F(0x50)=high; }
   else if(keys&0x100) { F(0x50)++; if(F(0x50)>high) F(0x50)=low; }
   Ov006_UpdateListBackground((obj_021bbdc0_t *)self); Ov006_UpdateListView((struct Object *)self); Ov006_SetUpListScrollBar((struct Obj *)self);
   refresh=1; Ov006_DrawKindCounts(self);
   if(F(0x40)==5) Ov006_DrawLimitName((int *)self);
   Ov006_UpdateListButtons(self,0,1,0,0);
  } else if((keys&0x300) && F(0x40)==6) {
   Sound_PlayEffect(0x46,-1,0,1);
   if(keys&0x200) Ov006_SetInfoSecondView(gOv006_CardInfo,Ov006_IsInfoSecondView(gOv006_CardInfo)==0);
   else if(keys&0x100) Ov006_SetModelSecondView(gOv006_ModelView,Ov006_IsModelSecondView(gOv006_ModelView)==0);
  } else if((repeat&0x30) && F(0x48)==0) {
   int low,high;
   Sound_PlayEffect(0x38,-1,0,1);
   if(F(0x50)==4) {
    if(F(0x40)==0 || F(0x40)==3) { low=1; high=3; } else { low=0; high=2; }
   } else {
    switch(F(0x40)) {
    case 0: low=0; high=11; break;
    case 2: low=0; high=10; break;
    case 3: low=1; high=11; break;
    default: low=0; high=2; break;
    }
   }
   if(repeat&0x20) { F(0x4c)--; if(F(0x4c)<low) F(0x4c)=high; }
   else if(repeat&0x10) { F(0x4c)++; if(F(0x4c)>high) F(0x4c)=low; }
  } else if((keys&0x80) && F(0x48)==0) {
   Sound_PlayEffect(0x46,-1,0,1); F(0x48)=1;
  } else if((held&0xf0) && F(0x48)==1) {
   Slot *slot=(Slot *)(self+0xa0)+F(0x50);
   int width;
   old=*slot;
   width=F(0x50)==4 ? 3:4;
   refresh=Ov006_BringRowIntoView(self,F(0x50));
   if(held&0x40) {
    if(slot->scroll) {
     if(slot->f8!=0 || slot->f4!=0 || (keys&0x40)) {
      if(--slot->f4<0) {
       if(slot->f8==0) { slot->f8=slot->f10-width; slot->f4=width-1; }
       else { slot->f8--; slot->f4++; F(0x70)|=1; }
       refresh=1;
      }
     }
    } else if(--slot->f4<0) slot->f4=slot->f10==0 ? 0:slot->f10-1;
   } else if(held&0x80) {
    if(slot->scroll) {
     if(slot->f8<slot->f10-width || slot->f4!=width-1 || (keys&0x80)) {
      if(++slot->f4>=width) {
       if(slot->f8>=slot->f10-width) { slot->f8=0; slot->f4=0; }
       else { slot->f8++; slot->f4--; F(0x70)|=1<<(width-1); }
       refresh=1;
      }
     }
    } else { slot->f4++; if(slot->f4>=slot->f10) slot->f4=0; }
   } else if(slot->flag) {
    if(held&0x20) { if(--slot->f0<0) slot->f0=9; }
    else if(held&0x10) { slot->f0++; if(slot->f0>=10) slot->f0=0; }
   } else if(held&0x20) {
    if(!slot->scroll) slot->f4=0;
    else if(slot->f8==0) slot->f4=0;
    else { slot->f8-=width; if(slot->f8<0) slot->f8=0; refresh=1; }
   } else if(held&0x10) {
    if(!slot->scroll) slot->f4=slot->fc==0 ? 0:slot->f10-1;
    else if(slot->f8>=slot->f10-width) slot->f4=width-1;
    else { slot->f8+=width; refresh=1; if(slot->f8>=slot->f10-width) slot->f8=slot->f10-width; }
   }
   if(slot->f0!=old.f0 || slot->f4!=old.f4 || slot->f8!=old.f8) { Sound_PlayEffect(0x38,-1,0,1); redraw=1; }
  }
 }
finishInput:
 if(F(0x40)==1 && F(0x74) && Ov006_GetSecondsLeft(self)==0) {
  if(!active(dialog) || dialog[0x13]!=20) {
   if(active(menu)) Ov006_ClosePopup(menu);
   if(active(dialog)) Ov006_CloseDialog(dialog);
   if(*(int *)(drag+8)) Ov006_StopDrag(drag);
   Sound_FadeOut(0x8e,0); Sound_PlayEffect(0x43,-1,0,1);
   F(0x88)=6; F(0x8c)=20; F(0x90)=0;
  }
 }
 if((unsigned)(F(0x40)-1)<=1 && Link_GetKind() && !Link_IsConnected()) { F(0x44)=3; return 1; }
 current=(Slot *)(self+0xa0)+F(0x50);
 width=F(0x50)==4 ? 3:4;
 if(current->scroll) while(current->f10-current->f8<width) current->f8--;
 n=Ov006_GetSelectedIndex(self,F(0x50));
 if(n<0) id=0; else id=Ov006_GetShownCard(cards,F(0x50),n,current->flag);
 valid=Card_WasObtained(id);
 n=Card_HasDuelUseMark(id);
 Ov006_SetModelCard(gOv006_ModelView,valid && n ? id:0);
 if(!Ov006_IsCardInfoShown(gOv006_CardInfo)) {
  Ov006_ShowCardInfo((struct Ov006Obj6a58 *)gOv006_CardInfo,1);
  if(F(0x40)==6) Ov006_SetInfoUnknown(gOv006_CardInfo,valid==0);
 }
 if(F(0x40)==6 && (refresh || redraw)) Ov006_SetInfoUnknown(gOv006_CardInfo,valid==0);
 Ov006_SetInfoCard(gOv006_CardInfo,id,0);
 if(current->scroll) { slider->top=current->f8; slider->limit=current->f10-width; slider->row=current->f4; }
 Ov006_UpdateHasFilter((int *)self); Ov006_UpdateListCursors((State *)self);
 Ov006_UpdateListButtons(self,1,0,1,1);
 if(F(0x40)==1) Ov006_UpdateTimeAndDifference(self,1,0);
 Ov006_UpdateListIcons(self,1,1);
 if(refresh) { Ov006_UpdateListCards(self); Ov006_DrawListRows(self); gSharedState[7]=1; }
 if(update) { Ov006_DrawKindCounts(self); Ov006_DrawListCounts(self); }
 if((refresh || redraw) && F(0x40)==6) Ov006_DrawCardPack(self);
 return 0;
}
