/* Ov002_ChooseStoreEventSlotCopy: family 8 sibling (different helper). */
struct F02243290 {
    char pad[0x14];
    struct {
        unsigned int low9 : 9;
        unsigned int bit9 : 1;
        unsigned int tag4 : 4;
        unsigned int rest : 18;
    } f14;
};

extern void Ov002_StoreFieldTargetCopy(struct F02243290 *self, unsigned int side,
        unsigned int slot);

int Ov002_ChooseStoreEventSlotCopy(struct F02243290 *self) {
    Ov002_StoreFieldTargetCopy(self, self->f14.bit9, self->f14.tag4);
    return 1;
}
