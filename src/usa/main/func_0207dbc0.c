extern void func_02098294(void *buf);
extern int  func_02097f44(void *buf, int arg);
extern void func_02097efc(void *buf);

struct Buf_207dca8 {
    char _pad8[8];
    int *f8;     /* +0x8 -> ptr */
    char _pad24[0x24 - 0x8 - 4];
    int  f24;    /* +0x24 */
    char _tail[0x4c - 0x24 - 4];
};

int func_0207dbc0(int arg)
{
    struct Buf_207dca8 buf;
    int result;

    result = 0;
    func_02098294(&buf);
    if (func_02097f44(&buf, arg) != 0) {
        result = buf.f8[0x64 / 4] + buf.f24;
        func_02097efc(&buf);
    }
    return result;
}
