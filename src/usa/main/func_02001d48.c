/* func_02001d48: store 1 to `*data_02102b9c` if arg > 0, else store 0. */

extern int data_02102b9c;

void func_02001d48(int arg) {
    data_02102b9c = (arg > 0) ? 1 : 0;
}
