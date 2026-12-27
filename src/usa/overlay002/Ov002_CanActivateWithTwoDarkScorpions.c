typedef unsigned short u16;

typedef struct {
    u16 f0;
    u16 b0 : 1;
    u16 _pad1 : 5;
    u16 kind : 6;
} SelfExt022034f0;

extern int Ov002_CountFaceUpCardsOf(int player, int id);

int Ov002_CanActivateWithTwoDarkScorpions(SelfExt022034f0 *self) {
    if (self->kind == 0x23)
        goto yes;
    if (Ov002_CountFaceUpCardsOf(self->b0, 0x1532) == 0)
        return 0;
    if (Ov002_CountFaceUpCardsOf(self->b0, 0x1686) == 0)
        return 0;
yes:
    return 1;
}
