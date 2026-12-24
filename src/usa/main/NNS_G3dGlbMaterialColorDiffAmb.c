/* NNS_G3dGlbMaterialColorDiffAmb: frameless-leaf pack -> global+148 (default tier). */
extern char gG3dGlobal[];
void NNS_G3dGlbMaterialColorDiffAmb(int a0, int a1, int a2) {
    *(int *)(gG3dGlobal + 148) = a0 | (a1 << 16) | ((a2 != 0) << 15);
}
