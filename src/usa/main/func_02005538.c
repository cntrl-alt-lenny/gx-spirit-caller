typedef struct {
    int f0;
    int f4;
    int f8;
    char pad[0x28];
} Buf_02005554;

extern void func_02001cec(Buf_02005554 *b, int size, int n);
extern void func_02001d78(Buf_02005554 *b, int a);
extern void func_02003af4(int *, int, int, int, int, int);
extern void func_02004ed8(Buf_02005554 *b, int a1, int a2, int a3, int a4, int a5, void *fn);

int func_02005538(char *a0, int a1, int a2) {
    Buf_02005554 buf;

    func_02001cec(&buf, 0x20, 2);
    func_02001d78(&buf, a2);
    func_02004ed8(&buf, (int)a0, 0, 0, 0, a1, func_02003af4);
    return buf.f8;
}
