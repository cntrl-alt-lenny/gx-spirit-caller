/* An open file: func_02098294 clears it, and lo, hi and cur are its first,
 * last and current position on the card. */
typedef struct { int state[8]; char pad20[4]; int lo, hi, cur; char pad30[0x18]; } File;
extern unsigned short func_0202b060(int id);
extern int Task_PostLocked(void *arg0, int arg1, int arg2);
extern void func_02098294(File *file);
extern int func_02097f44(void *file, const char *name);
extern int func_02097db0(File *file, int val, int mode);
extern int func_02038a84(File *file, void *buf, int len);
extern int func_02097efc(File *file);
extern void func_02092800(void *buf, int len);
extern char data_020c69c0[]; /* "card/CARD_5bg26.bin" */
extern unsigned char data_02105dd8[];
void *func_0202bdf8(int id) {
    File file;
    int off;
    int index = func_0202b060(id);
    int size;
    int base;
    void *buf;
    if (index > 0) base = 0x20c;
    else base = 0;
    off = index * 0x434;
    size = index > 0 ? 0x434 : 0x640;
    func_02098294(&file);
    func_02097f44(&file, data_020c69c0);
    buf = (void *)Task_PostLocked((void *)size, 4, 0);
    func_02097db0(&file, off + base, 0);
    func_02038a84(&file, buf, size);
    func_02097efc(&file);
    func_02092800(buf, size);
    data_02105dd8[index] |= 2;
    return buf;
}
