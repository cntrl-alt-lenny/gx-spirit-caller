struct G2dBinaryFile;
struct AnimationBank;
extern int GetUnpackedAnimBankImpl_(struct G2dBinaryFile *container, struct AnimationBank **out);

int G2d_UnpackAnimationBank(struct G2dBinaryFile *file, struct AnimationBank **bank) {
    return GetUnpackedAnimBankImpl_(file, bank);
}
