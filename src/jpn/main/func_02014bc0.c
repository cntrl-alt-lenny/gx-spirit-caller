/* func_02014bc0: require state-bit0 @0x8d8 set, state[0x920]==1 and
 * func_02019668()==3; then write 0xc0100 to arg[2] (off 8) and tail to
 * func_0201b774. */

extern char *GetSystemWork(void);
extern int func_02019668(void);
extern void func_0201b774(void);

struct Bit0 { unsigned int b : 1; };

void func_02014bc0(char *o) {
    char *s = GetSystemWork();
    if (((struct Bit0 *)(s + 0x8d8))->b == 0) return;
    if (*(int *)(s + 0x920) != 1) return;
    if (func_02019668() != 3) return;
    *(int *)(o + 8) = 0xc0100;
    func_0201b774();
}
