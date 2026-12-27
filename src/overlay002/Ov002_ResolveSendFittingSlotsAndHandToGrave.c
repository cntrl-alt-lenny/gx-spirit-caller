typedef unsigned short u16;
struct Self { u16 id; u16 side:1; u16 rest:15; };
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce288;
extern char data_ov002_022cf16c[];
extern char data_ov002_022cf178[];
extern void Ov002_SendHandCardToGrave(int player, void *card, int flags);
extern int Ov002_SendSlotsToGrave(int a, int b);
extern int Ov002_GetFittingSlots(void *effect);
int Ov002_ResolveSendFittingSlotsAndHandToGrave(struct Self *self) {
    int side;
    switch (data_ov002_022ce288.state) {
    case 0x80:
        Ov002_SendSlotsToGrave((int)self, Ov002_GetFittingSlots(self));
        return 0x7f;
    case 0x7f:
        side = self->side;
        if (*(int *)(data_ov002_022cf178 + (side & 1) * 0x868)) {
            Ov002_SendHandCardToGrave(side, data_ov002_022cf16c + (side & 1) * 0x868 + 0x120, 0);
            return 0x7f;
        }
        side = 1 - side;
        if (*(int *)(data_ov002_022cf178 + (side & 1) * 0x868)) {
            Ov002_SendHandCardToGrave(side, data_ov002_022cf16c + (side & 1) * 0x868 + 0x120, 1);
            return 0x7f;
        }
        return 0;
    }
    return 0;
}
