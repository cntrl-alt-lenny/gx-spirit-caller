/* func_ov002_02208ac0: sub-shape 1 sibling, identical shape to Ov002_StartSilentMagicianLV4. */
struct FuncOv00202208bb0Self {
    unsigned short f0;
    struct {
        unsigned short pad  : 6;
        unsigned short tag6 : 6;
        unsigned short top  : 4;
    } f2;
};

extern int Ov002_CanActivateSendSelfToLevelUp(struct FuncOv00202208bb0Self *self, int arg);

int func_ov002_02208ac0(struct FuncOv00202208bb0Self *self, int arg) {
    if (self->f2.tag6 != 2) return 1;
    return Ov002_CanActivateSendSelfToLevelUp(self, arg);
}
