/* Ov002_ChooseMonsterTypeExceptEvent13: tag6 bitfield + helper-tail. */
struct FuncOv00202242e0cSelf {
    unsigned short f0;
    struct {
        unsigned short pad  : 6;
        unsigned short tag6 : 6;
        unsigned short top  : 4;
    } f2;
};

struct Ov002Effect;
extern int Ov002_ChooseMonsterType(struct FuncOv00202242e0cSelf *effect, struct Ov002Effect *arg);

int Ov002_ChooseMonsterTypeExceptEvent13(struct FuncOv00202242e0cSelf *self, struct Ov002Effect *arg) {
    if (self->f2.tag6 == 0xd) return 1;
    return Ov002_ChooseMonsterType(self, arg);
}
