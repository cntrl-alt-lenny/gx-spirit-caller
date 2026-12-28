/* G2d_UnpackAnimationBank: minimal pass-through thunk to GetUnpackedAnimBankImpl_. */

struct G2dBinaryFile;
struct AnimationBank;
extern int GetUnpackedAnimBankImpl_(struct G2dBinaryFile *container, struct AnimationBank **out);

int G2d_UnpackAnimationBank(struct G2dBinaryFile *p, struct AnimationBank **arg1) {
    return GetUnpackedAnimBankImpl_(p, arg1);
}
