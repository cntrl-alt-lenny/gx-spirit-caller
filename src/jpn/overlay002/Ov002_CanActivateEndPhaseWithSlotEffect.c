/* Ov002_CanActivateEndPhaseWithSlotEffect: tag6 bitfield + helper-tail. */
struct FuncOv0020220cdb0Self {
    unsigned short f0;
    struct {
        unsigned short pad  : 6;
        unsigned short tag6 : 6;
        unsigned short top  : 4;
    } f2;
};

struct Ov002Effect;
extern int Ov002_CanActivateWithSourceSlotEffect(struct FuncOv0020220cdb0Self *effect, struct Ov002Effect *arg);

int Ov002_CanActivateEndPhaseWithSlotEffect(struct FuncOv0020220cdb0Self *self, struct Ov002Effect *arg) {
    if (self->f2.tag6 != 5) return 1;
    return Ov002_CanActivateWithSourceSlotEffect(self, arg);
}
