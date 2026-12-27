/* Shift the nine matrix components only for positive shifts. */
void Object3d_ShiftMatrixBasis(int *p, int shift) {
    if (shift <= 0) {
        return;
    }
    p[0] <<= shift;
    p[1] <<= shift;
    p[2] <<= shift;
    p[3] <<= shift;
    p[4] <<= shift;
    p[5] <<= shift;
    p[6] <<= shift;
    p[7] <<= shift;
    p[8] <<= shift;
}
