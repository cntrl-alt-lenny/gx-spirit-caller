typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
struct Self {
 u16 card;
 u16 player:1; u16 rest2:15;
 u16 pad4:2; u16 blocked:1; u16 rest4:13;
 char pad6[14];
 u32 key:9; u32 flag9:1; u32 pad14:4; u32 flag14:1; u32 rest14:17;
};
struct Record { u32 card:13; u32 bit:1; u32 pad:8; u32 value:8; u32 pad2:2; };
extern u32 Ov002_FindCard(u32 copy);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern void *Ov002_GetCardWord(int player, int area, int index);
extern void Ov002_StartSpecialSummon(int player, struct Record *card, int faceUp, int position,
        u32 sourceAndFlags);
int Ov002_ResolveTimeMachine(struct Self *self) {
 int packed;
 int player, kind, extra;
 if (self->blocked) return 0;
 if (Ov002_CountFreeMonsterZones(self->player) != 0) {
  if (Ov002_CanSpecialSummon(self->player) != 0) {
   packed = Ov002_FindCard(self->key);
   player = (u8)packed;
   kind = (u8)((u16)packed >> 8);
   extra = (u16)((u32)packed >> 16);
   if (kind == 14) {
    if (Ov002_CanSpecialSummonFromGrave(self->player, player, extra) != 0) {
     struct Record *record = Ov002_GetCardWord(player, kind, extra);
     Ov002_StartSpecialSummon(self->flag9, record, 1, self->flag14, 0);
    }
   }
  }
 }
 return 0;
}
