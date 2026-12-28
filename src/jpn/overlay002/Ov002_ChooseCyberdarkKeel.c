/* Ov002_ChooseCyberdarkKeel: tag6 bitfield + helper-tail. */
struct FuncOv00202244cb4Self {
    unsigned short f0;
    struct {
        unsigned short pad  : 6;
        unsigned short tag6 : 6;
        unsigned short top  : 4;
    } f2;
};

struct Ov002Effect;
extern int Ov002_ChooseListTarget(struct FuncOv00202244cb4Self *effect, struct Ov002Effect *arg);

int Ov002_ChooseCyberdarkKeel(struct FuncOv00202244cb4Self *self, struct Ov002Effect *arg) {
    if (self->f2.tag6 != 6) return 1;
    return Ov002_ChooseListTarget(self, arg);
}
