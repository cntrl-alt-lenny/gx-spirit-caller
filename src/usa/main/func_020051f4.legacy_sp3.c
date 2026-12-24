/* func_020051f4: family 6 sibling (different fnptr + helper). */
extern void func_02003efc(int x, int y, int z, int a3, int a4, int a5);
extern void Text_Layout(int a, int b, int c, int d, int e, int f, void *g);

void func_020051f4(int a, int b, int c, int d, int e, int f) {
    Text_Layout(a, b, c, d, e, f, (void *)func_02003efc);
}
