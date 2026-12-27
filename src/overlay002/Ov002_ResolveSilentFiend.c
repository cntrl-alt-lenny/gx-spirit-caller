typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
struct Self { u16 card; u16 side:1; u16 :15; u16 f4; u16 low:8; u16 kind:8; };
struct Node0223def4 { char pad[8]; u16 arr8[5]; u16 f18; };
struct Record { u32 card:13; u32 bit:1; u32 pad:8; u32 value:8; u32 pad2:2; };
struct Player { char pad[0x418]; struct Record records[0x114]; };
extern struct Player data_ov002_022cf16c[];
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_GetTargetCopy(struct Node0223def4 *effect, int index);
extern int Ov002_FindCard(u32 copy);
extern int func_ov002_021c33e4(int player, int gravePlayer, int graveIndex);
extern void func_ov002_0227ac64(int player, struct Record *card, int faceUp, int position,
        u32 sourceAndFlags);
int Ov002_ResolveSilentFiend(struct Self *self) {
    int value;
    u16 low;
    u8 side, kind;
    u16 high;
    if (Ov002_CountFreeMonsterZones(self->side) == 0) return 0;
    if (Ov002_CanSpecialSummon(self->side) == 0) return 0;
    if (self->kind == 1) {
        value = Ov002_FindCard(Ov002_GetTargetCopy((struct Node0223def4 *)self, 0));
        low = value;
        kind = low >> 8;
        side = value;
        high = (u32)value >> 16;
        if (kind == 14) {
            if (func_ov002_021c33e4(self->side, side, high) != 0) {
                struct Record *record;
                int offset = high * 4;
                record = (struct Record *)((char *)&data_ov002_022cf16c[side & 1] + 0x418 + offset);
                func_ov002_0227ac64(self->side, record, 1, 1, (u32)self->card << 16);
                return 0x7f;
            }
        }
    }
    return 0;
}



