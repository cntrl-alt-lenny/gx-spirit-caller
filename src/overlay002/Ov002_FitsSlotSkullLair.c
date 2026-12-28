typedef unsigned short u16;
struct Self { char pad[10]; u16 value; };
struct Row { char pad[0x30]; unsigned int id : 13; unsigned int rest : 19; };
extern char gOv002_Duel[];
extern char gOv002_Duel_SlotActive[];
extern int Ov002_GetSlotLevel(int player, int slot);
int Ov002_FitsSlotSkullLair(struct Self *self, int player, int idx) {
    int off, slot;
    if (idx >= 5) return 0;
    off = (player & 1) * 0x868;
    slot = idx * 20;
    if (((struct Row *)((int)(gOv002_Duel + off) + slot))->id == 0) return 0;
    if (*(u16 *)(gOv002_Duel_SlotActive + off + slot) != 0) {
        if (self->value != 0) {
            if (self->value == Ov002_GetSlotLevel(player, idx)) return 1;
        }
        return 0;
    }
    return 0;
}



