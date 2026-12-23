/* An open file: func_02098388 clears it, and lo, hi and cur are its first,
 * last and current position on the card. */
typedef struct { int state[8]; char pad20[4]; int lo, hi, cur; char pad30[0x18]; } File;
extern unsigned short func_0202b0b4(int id);
extern int Task_PostLocked(void *arg0, int arg1, int arg2);
extern void func_02098388(File *file);
extern int func_02098038(void *file, const char *name);
extern int func_02097ea4(File *file, int val, int mode);
extern int func_02038ad4(File *file, void *buf, int len);
extern int func_02097ff0(File *file);
extern void func_020928e8(void *buf, int len);
extern char data_020c6aa0[]; /* "card/CARD_5bg26.bin" */
extern unsigned char data_02105eb8[];
void *func_0202be4c(int id) {
    File file;
    int off;
    int index = func_0202b0b4(id);
    int size;
    int base;
    void *buf;
    if (index > 0) base = 0x20c;
    else base = 0;
    off = index * 0x434;
    size = index > 0 ? 0x434 : 0x640;
    func_02098388(&file);
    func_02098038(&file, data_020c6aa0);
    buf = (void *)Task_PostLocked((void *)size, 4, 0);
    func_02097ea4(&file, off + base, 0);
    func_02038ad4(&file, buf, size);
    func_02097ff0(&file);
    func_020928e8(buf, size);
    data_02105eb8[index] |= 2;
    return buf;
}
