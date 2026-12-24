/* func_ov002_02259190: helper-call + return 8/0 based on result. */

extern int Ov002_ListCards(int a, int b, int c);

int func_ov002_02259190(int arg0, int arg1) {
    return Ov002_ListCards(arg0, 0xfffe, arg1) != 0 ? 8 : 0;
}
