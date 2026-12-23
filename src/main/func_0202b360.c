extern char data_020c6a60[];
extern int  func_0202b0b4(void);
extern void func_02038ad4(void *strm, void *buf, int len);
extern void func_020928e8(void *addr, int len);
extern int  func_02097ea4(void *strm, int off, int sel);
extern void func_02097ff0(void *strm);
extern void func_02098038(void *strm, void *data);
extern void func_02098388(void *strm);

void func_0202b360(int unused, int *out) {
    unsigned char strm[0x48];
    int off;
    off = func_0202b0b4() << 3;
    out[1] = 0;
    out[0] = 0;
    func_02098388(strm);
    func_02098038(strm, data_020c6a60);
    func_02097ea4(strm, off, 0);
    func_02038ad4(strm, out, 8);
    func_02097ff0(strm);
    func_020928e8(out, 8);
}
