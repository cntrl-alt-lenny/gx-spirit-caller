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

extern struct F222ffc0_State gOv002_Chain;

extern int Ov002_DrawCards(int player, int count);
extern int Ov002_CountFaceUpSlotMatches(int player, int cardId);

int Ov002_ResolveDrawPlusFaceUpCopies(struct F222ffc0_Self *self) {
    switch (gOv002_Chain.state) {
    case 0x80:
        Ov002_DrawCards(self->f2.bit0, 1);
        gOv002_Chain.count = Ov002_CountFaceUpSlotMatches(self->f2.bit0, 0x181e);
        return 0x7f;
    case 0x7f:
        if (gOv002_Chain.count == 0)
            return 0;
        Ov002_DrawCards(self->f2.bit0, 1);
        gOv002_Chain.count--;
        return 0x7f;
    default:
        return 0;
    }
}
