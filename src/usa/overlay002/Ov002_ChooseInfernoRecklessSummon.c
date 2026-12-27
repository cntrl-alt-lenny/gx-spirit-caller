/* Ov002_ChooseInfernoRecklessSummon: family 8 sibling (same helper as 022431a8). */
struct F02244a50 {
    char pad[0x14];
    struct {
        unsigned int low9 : 9;
        unsigned int bit9 : 1;
        unsigned int tag4 : 4;
        unsigned int rest : 18;
    } f14;
};

extern void Ov002_StoreFieldTargetCopy(struct F02244a50 *self, unsigned int side,
        unsigned int slot);

int Ov002_ChooseInfernoRecklessSummon(struct F02244a50 *self) {
    Ov002_StoreFieldTargetCopy(self, self->f14.bit9, self->f14.tag4);
    return 1;
}
