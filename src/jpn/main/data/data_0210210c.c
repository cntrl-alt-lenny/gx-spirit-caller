/* Two objects in one range, so that the zero word stays in .data. */
#pragma explicit_zero_data on
unsigned int data_0210210c = 0;

/* The handlers that NNSi_G3dFuncSbc_MAT calls by the kind of a command; only the first is there. */
extern void func_020842f8(void *obj, int arg, unsigned char *command, int id);
void (*data_02102110[4])(void *, int, unsigned char *, int) = {func_020842f8, 0, 0, 0};
