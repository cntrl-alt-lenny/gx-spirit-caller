typedef unsigned int u32;
struct Source { char pad[0x2a0]; int mode; char pad2[0x18]; u32 value:8; u32 rest:24; };
struct State { char pad[0x268]; u32 low:5; u32 kind:4; u32 mid:4; u32 other:4; u32 rest:15; int unused; u32 value:8; u32 upper:24; };
extern struct Source data_ov011_021d3f20;
extern struct State gOv011_Map;
extern unsigned char data_ov011_021d3493[];
extern unsigned char data_ov011_021d349b[];
extern char *GameText_Get(int id);
extern int Ov000_ClearText(void);
extern void Ov000_DropRestOfText(void);
extern void Ov000_SetNameColour(int);
extern void Ov000_DrawName(char *);
extern void Ov000_DrawText(char *, int);
extern int Ov011_FindPlaceByColour(int);
extern void Ov000_ClearName(void);
extern void Ov000_SetPortraitsTalking(int, int);
void Ov011_ShowChoiceText(void) {
 struct State *s = &gOv011_Map;
 int value = data_ov011_021d3f20.value;
 int n;
 switch(data_ov011_021d3f20.mode) {
 case 1:
  n = data_ov011_021d3493[s->kind];
  if(s->value) {
   int i = Ov011_FindPlaceByColour(s->value);
   Ov000_DrawText(GameText_Get(i + (n + 0x4b0 + data_ov011_021d349b[s->kind])), 0);
  } else if(s->other == 0) {
   Ov000_DropRestOfText();
   Ov000_ClearText();
  } else {
   Ov000_DrawText(GameText_Get(n + 0x4af + value), 0);
  }
  break;
 case 0:
  if(s->kind == 0) {
   Ov000_DropRestOfText();
   Ov000_ClearText();
   Ov000_ClearName();
  } else {
   if(s->kind == s->mid) {
    Ov000_SetNameColour(9);
    Ov000_DrawName(GameText_Get(0x4b2));
   } else {
    Ov000_ClearName();
   }
   Ov000_DrawText(GameText_Get(value + 0x4b9), 0);
  }
  break;
 }
 Ov000_SetPortraitsTalking(3,0);
}

