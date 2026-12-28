struct self_t { char pad[4]; unsigned short low:6; unsigned short value:9; unsigned short high:1; };
struct subrow { char pad[0x30]; unsigned int id:13; unsigned int flag:1; unsigned int mid:8; unsigned int value:8; unsigned int high:2; };
struct slot_t { unsigned int id:13; unsigned int flag:1; unsigned int mid:8; unsigned int value:8; unsigned int high:2; };
extern char gOv002_Duel[];
extern char gOv002_Duel_SlotActive[];
extern unsigned int Card_GetType(int id);
int Ov002_FitsSlotMaskOfDispel(struct self_t *self, int player, int idx) {
    int row, col, id; unsigned int slot;
    if (idx < 5 || idx > 10) return 0;
    player &= 1;
    player *= 0x868;
    row = player;
    idx *= 20;
    col = idx;
    slot = (unsigned int)(gOv002_Duel + row);
    slot += col;
    id = ((struct subrow *)slot)->id;
    if (id == 0) return 0;
    if (*(unsigned short *)(gOv002_Duel_SlotActive + row + col) == 0) return 0;
    if (Card_GetType(id) == 23) return 0;

    return self->value != (((struct slot_t *)(gOv002_Duel + row + 0x30 + col))->value * 2 + ((struct slot_t *)(gOv002_Duel + row + 0x30 + col))->flag);
}






