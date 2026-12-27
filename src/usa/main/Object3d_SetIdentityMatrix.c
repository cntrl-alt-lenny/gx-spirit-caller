/* Identity transform with twelve fractional bits and no translation. */
void Object3d_SetIdentityMatrix(int *matrix) {
    matrix[0] = 0x1000;
    matrix[1] = 0;
    matrix[2] = 0;
    matrix[3] = 0;
    matrix[4] = 0x1000;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    matrix[8] = 0x1000;
    matrix[9] = 0;
    matrix[10] = 0;
    matrix[11] = 0;
}
