/* Ov002_CanActivateDamageOrHandSummon: tag6 bitfield + helper-tail. */
struct FuncOv00202205cfcSelf {
    unsigned short f0;
    struct {
        unsigned short pad  : 6;
        unsigned short tag6 : 6;
        unsigned short top  : 4;
    } f2;
};

struct Ov002Effect;
extern int Ov002_CanActivateWithHandAndSummonPermission(struct FuncOv00202205cfcSelf *effect, struct Ov002Effect *arg);

int Ov002_CanActivateDamageOrHandSummon(struct FuncOv00202205cfcSelf *self, struct Ov002Effect *arg) {
    if (self->f2.tag6 == 0xf) return 1;
    return Ov002_CanActivateWithHandAndSummonPermission(self, arg);
}
