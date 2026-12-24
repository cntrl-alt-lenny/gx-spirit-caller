/* data_02102110: the functions for the kinds of materials (NNSi_G3dFuncSbc_MAT); only the first
 * kind has one. The variable before it begins at zero but lies in .data. */
#pragma explicit_zero_data on
int data_0210210c = 0;

extern void func_020842f8();

void (*data_02102110[4])() = { func_020842f8 };
