typedef struct { unsigned low:12, value:4, middle:8, high:8; } Selection;
typedef union {
 unsigned raw;
 struct { unsigned low:9, mode:2, bit11:1, confirm:1, mid:8, index:2, high:9; } bits;
} Flags;
typedef struct { char pad[0x2a4]; Flags flags; Selection selection; } Initial;
typedef struct { unsigned int f_0; char _pad_4[4]; unsigned int f_8; } state_2bit_t;
typedef struct { char pad[0x154]; state_2bit_t sub; char pad2[0x10c]; Flags flags; Selection selection; } State;
typedef struct { short x,y,w,h; } Entry;
typedef struct { Entry header; Entry entries[4]; } Table;
extern Initial gOv000_Story;
extern State gOv000_Story_Window;
extern Table gOv000_MenuLayouts[];
extern unsigned short gKeys[];
extern unsigned int Touch_IsReleased(void);
extern unsigned int Touch_IsPressed(void);
extern void Touch_GetPoint(int *,int *);
extern void Ov000_MoveMenuCursor(void);
extern void Ov000_PlayCursorSound(void);
extern unsigned int Ov000_IsButtonChosen(void *p);
extern void Ov000_ClearButtonChosen(state_2bit_t *p);
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int,int,int,int);
void Ov000_ReadMenuInput(void) {
 State *s;
 int mode = gOv000_Story.flags.bits.index;
 Entry *entries = gOv000_MenuLayouts[mode].entries;
 int selection = gOv000_Story.selection.value;
 int count = mode + 2;
 s = &gOv000_Story_Window;
 int x,y,i;
 if (Touch_IsReleased() || Touch_IsPressed()) {
  Touch_GetPoint(&x,&y);
  for(i=0;i<count;i++) {
   if(y >= entries[i].y && y < entries[i].y+entries[i].h && x >= entries[i].x && x < entries[i].x+entries[i].w) {
    selection=i+1;
    s->flags.raw |= 0x800;
    Ov000_MoveMenuCursor();
    if(Touch_IsReleased() && s->selection.value == (unsigned char)selection) {
     s->flags.raw |= 0x1000;
     Sound_PlayEffect(0x3a,-1,0,1);
    } else {
     s->selection.value=(unsigned char)selection;
    }
   }
  }
  if(Ov000_IsButtonChosen(&s->sub)) {
   s->selection.value=0;
   s->selection.middle=255;
   s->selection.high=6;
   Ov000_ClearButtonChosen(&s->sub);
   Sound_PlayEffect(0x43,-1,0,1);
  }
 } else {
  unsigned keys=gKeys[0x2a];
  if(keys & 0x40) {
   if(selection--==1) selection=count;
   s->flags.raw |= 0x800;
   Ov000_MoveMenuCursor();
   Ov000_PlayCursorSound();
  } else if(keys & 0x80) {
   selection++;
   if(selection==count+1) selection=1;
   s->flags.raw |= 0x800;
   Ov000_MoveMenuCursor();
   Ov000_PlayCursorSound();
  } else if(keys & 1) {
   s->flags.raw |= 0x1000;
  } else if(keys & 2) {
   if(s->flags.bits.index==0 || s->flags.bits.mode!=0) {
    Sound_PlayEffect(0x43,-1,0,1);
    s->selection.high=6;
    s->selection.middle=255;
    if(s->flags.bits.mode!=0) selection=0; else selection=2;
   }
  }
  s->selection.value=(unsigned char)selection;
 }
 if(s->flags.bits.confirm) {
  Sound_PlayEffect(0x3a,-1,0,1);
  s->selection.middle=255;
  s->selection.high++;
 }
}



