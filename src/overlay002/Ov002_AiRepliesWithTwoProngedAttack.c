typedef unsigned short u16;
struct Self { u16 f0; u16 bit0:1; u16 rest:15; };
extern char data_ov002_022cf16c[];
extern int Ov002_GetSlotAttack(int a, int b);
extern int Ov002_GetSlotDefense(int a, int b);
int Ov002_AiRepliesWithTwoProngedAttack(struct Self *self) {
    int offset;
    int j;
    int maximum = 0;
    int i;
    for (i = 0; i < 5; i++) {
        if (maximum <= Ov002_GetSlotAttack(self->bit0, i))
            maximum = Ov002_GetSlotAttack(self->bit0, i);
        if (maximum <= Ov002_GetSlotDefense(self->bit0, i))
            maximum = Ov002_GetSlotDefense(self->bit0, i);
    }
    for (j = 0, offset = 0; j < 5; j++, offset += 0x14) {
        if (*(u16 *)(data_ov002_022cf16c + ((1 - self->bit0) & 1) * 0x868 + offset + 0x38) != 0) {
            if (Ov002_GetSlotAttack(1 - self->bit0, j) > maximum)
                return 1;
        }
    }
    return 0;
}




