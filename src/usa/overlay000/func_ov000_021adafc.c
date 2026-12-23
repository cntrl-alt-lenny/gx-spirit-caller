/* func_ov000_021adafc: clear a 5376-byte VRAM region at a base chosen by a
 * mode flag. */
extern int  func_0201d4dc(int a);
extern int  MIi_CpuClearFast(int a, void *b, int c);
extern char data_ov000_021c74ac[];
extern char data_ov000_021c74e4[];
int func_ov000_021adafc(void) {
    char *m = data_ov000_021c74e4;
    int base = *(int *)(data_ov000_021c74ac + 668) ? *(int *)(m + 612) : 1184;
    return MIi_CpuClearFast(0, (char *)base + func_0201d4dc(8), 5376);
}
