/* NNS_G3dGlbMaterialColorSpecEmi: frameless-leaf pack -> global+152 (default tier). */
extern char gG3dGlobal[];
void NNS_G3dGlbMaterialColorSpecEmi(int a0, int a1, int a2) {
    *(int *)(gG3dGlobal + 152) = a0 | (a1 << 16) | ((a2 != 0) << 15);
}
