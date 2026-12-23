extern int func_0209db3c(void);
extern void func_0209dd68(int, int);
/* The original passes trailing record words beyond the callee's four named parameters. */
extern int func_0209dc3c(int, unsigned short, int, int, ...);
int func_020a05bc(int a, int b, int c, int d, unsigned short e) {
 int r = func_0209db3c();
 if (r != 0) return r;
 func_0209dd68(0x1d, a);
 r = func_0209dc3c(0x1d, 4, b, c, d, e);
 return r == 0 ? 2 : r;
}
