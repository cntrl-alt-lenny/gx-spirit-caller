struct F222ffc0_Self {
    unsigned short f0;
    struct {
        unsigned short bit0 : 1;
        unsigned short rest : 15;
    } f2;
};

struct F222ffc0_State {
    char pad[0x5a8];
    int state;
    int count;
};

extern struct F222ffc0_State data_ov002_022ce288;

extern int Ov002_DrawCards(int player, int count);
extern int Ov002_CountFaceUpSlotMatches(int self, int arg2);

int Ov002_ResolveDrawPlusFaceUpCopies(struct F222ffc0_Self *self) {
    switch (data_ov002_022ce288.state) {
    case 0x80:
        Ov002_DrawCards(self->f2.bit0, 1);
        data_ov002_022ce288.count = Ov002_CountFaceUpSlotMatches(self->f2.bit0, 0x181e);
        return 0x7f;
    case 0x7f:
        if (data_ov002_022ce288.count == 0)
            return 0;
        Ov002_DrawCards(self->f2.bit0, 1);
        data_ov002_022ce288.count--;
        return 0x7f;
    default:
        return 0;
    }
}
