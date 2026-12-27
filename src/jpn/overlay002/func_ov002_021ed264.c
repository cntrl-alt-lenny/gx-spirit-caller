typedef unsigned short u16;
struct Ov002Self {
    u16 f0;
    u16 b0 : 1;
    u16 unused1 : 5;
    u16 kind : 6;
    u16 unused2 : 3;
    u16 special : 1;
};
typedef int (*Callback02257888)(void *self, int player, int idx);
extern int Ov002_FitsSlotDestroyOpposingMonsters(struct Ov002Self *effect, int player,
        int targetSlot);
extern int Ov002_SlotMatchesCardId(int a, int b, int c);
extern int func_ov002_021c22cc(int player, int index);
extern int Ov002_CountSlotsWhereExcept(void *effect, Callback02257888 test, int exceptLocation);

int func_ov002_021ed264(struct Ov002Self *self, int player, int idx) {
    if (self->special) return Ov002_FitsSlotDestroyOpposingMonsters(self, player, idx);
    if (self->kind == 0x23) return 1;
    if (player != self->b0) return 0;
    if (idx >= 5) return 0;
    if (Ov002_SlotMatchesCardId(player, idx, 0x1686) == 0) return 0;
    if (func_ov002_021c22cc(player, idx) == 0) return 0;
    return Ov002_CountSlotsWhereExcept(self, (Callback02257888)Ov002_FitsSlotDestroyOpposingMonsters, -1) != 0;
}
