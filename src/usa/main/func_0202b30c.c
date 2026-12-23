/* Stream init/register: zero two header words in *out, then
 * init->open(data)->write->copy(out,8)->close->clean-DC(out,8). r4 = func_0202b060()<<3 held across
 * the write; r5 = out (arg1) held across stores+copy+clean.
 */
extern char data_020c6980[];
extern int  func_0202b060(void);
extern void func_02038a84(void *strm, void *buf, int len);
extern void func_02092800(void *addr, int len);
extern int  func_02097db0(void *strm, int off, int sel);
extern void func_02097efc(void *strm);
extern void func_02097f44(void *strm, void *data);
extern void func_02098294(void *strm);

void func_0202b30c(int unused, int *out) {
    unsigned char strm[0x48];
    int off;
    off = func_0202b060() << 3;
    out[1] = 0;
    out[0] = 0;
    func_02098294(strm);
    func_02097f44(strm, data_020c6980);
    func_02097db0(strm, off, 0);
    func_02038a84(strm, out, 8);
    func_02097efc(strm);
    func_02092800(out, 8);
}
