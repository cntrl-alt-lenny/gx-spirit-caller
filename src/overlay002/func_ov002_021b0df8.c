extern struct { int pad; int side; } data_ov002_022cd73c;
extern int Card_HasSameName(int a, int b);
extern int Card_IsToken(int unused0);
extern void func_ov002_021b0b54(int id, int value);
extern void func_ov002_021b0bdc(void *self, int arg);
extern int Ov002_GetSlotCardId(int side, int index);
extern int Ov002_IsZoneUsable(int side, int index);
extern int Ov002_GetSlotAttack(int a, int b);

void func_ov002_021b0df8(void) {
    int cards[5];
    int count = 0;
    int empty = 0;
    int i, j, k;
    int n, card;
    for (i = 0; i <= 4; i++) {
        int found = Ov002_GetSlotCardId(data_ov002_022cd73c.side, i);
        if (found != 0) {
            cards[count++] = found;
            func_ov002_021b0bdc(0, Ov002_GetSlotAttack(data_ov002_022cd73c.side, i));
        }
        if (Ov002_IsZoneUsable(data_ov002_022cd73c.side ^ 1, i) == 0) empty++;
    }
    if (count >= 3) {
        for (i = 0; i <= count - 3; i++) {

            if (Card_IsToken(cards[i]) == 0) {
                n = 0;
                for (j = i + 1; j < count; j++) {
                    if (Card_HasSameName(cards[i], cards[j]) != 0) n++;
                }
                if (n >= 2) func_ov002_021b0b54(0x3b, 1);
            }
        }
    }
    if (count == 5) func_ov002_021b0b54(0x3c, 1);
    if (empty == 5) func_ov002_021b0b54(0x3d, 1);
}




