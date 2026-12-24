/* func_020387ac: clear byte at global+0xef. */

extern char gSound[];
void func_020387ac(void) {
    gSound[0xef] = 0;
}
