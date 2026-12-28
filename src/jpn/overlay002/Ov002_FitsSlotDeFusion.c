struct self_t { char pad[2]; unsigned short b0:1; unsigned short rest:15; };
struct subrow { char pad[0x30]; unsigned int id:13; unsigned int rest:19; };
extern char gOv002_Duel[];
extern char gOv002_Duel_SlotActive[];
extern int Ov002_CanTargetSlot(struct self_t *card, int side, int slot);
extern int Card_IsFusion(int id);
int Ov002_FitsSlotDeFusion(struct self_t *self, int player, int idx) {
    int row = (player & 1) * 0x868;
    int col = idx * 20;
    unsigned int slot = (unsigned int)(gOv002_Duel + row);
    int id;
    slot += col;
    id = ((struct subrow *)slot)->id;
    if (idx >= 5) return 0;
    if (id == 0) return 0;
    if (*(unsigned short *)(gOv002_Duel_SlotActive + row + col) == 0) return 0;
    if (Ov002_CanTargetSlot(self, player, idx) == 0) return 0;
    return Card_IsFusion(id) != 0;
}

