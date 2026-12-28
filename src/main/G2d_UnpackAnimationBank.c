/* G2d_UnpackAnimationBank: minimal pass-through thunk to GetUnpackedAnimBankImpl_. */

extern int GetUnpackedAnimBankImpl_(void *container, void *out);

int G2d_UnpackAnimationBank(void *p, void *arg1) {
    return GetUnpackedAnimBankImpl_(p, arg1);
}
