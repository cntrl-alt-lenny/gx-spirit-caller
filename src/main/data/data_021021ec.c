/* data_021021f0: the functions for the kinds of materials (NNSi_G3dFuncSbc_MAT); only the first
 * kind has one. The variable before it begins at zero but lies in .data. */
#pragma explicit_zero_data on
int data_021021ec = 0;

extern void func_020843e0();

void (*data_021021f0[4])() = { func_020843e0 };
