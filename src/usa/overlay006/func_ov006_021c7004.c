/* func_ov006_021c7004 (ov006, D) - setup that reads a :3 bitfield from a global,
 * picks a glyph id by a flag, measures the string and centres it (128 - w/2),
 * with a signed /2. The lsl#29;lsr#29 pair MUST be a :3 bitfield (a plain &7
 * gives and). Returns 1. */
struct Ov006Mode4 { int pad; unsigned chan : 3; };
extern struct Ov006Mode4 data_02104e6c;
extern void func_02001cec(void *p, int a, int b);
extern void func_02001d48(int c);
extern void func_02001d78(void *p, int a);
extern int  func_0200506c(void *p, char *g, void *r, int x, int e, int f);
extern int  func_02005538(char *g, int a, int b);
extern char *func_0202c06c(int id);
extern char *func_0202c3f8(int idx);
extern int  func_0208ddac(void);
extern int  func_02094410(int a, int b, int c);

int func_ov006_021c7004(char *obj) {
    int q = func_0208ddac();
    char *g;
    int w;
    func_02094410(0, q + 0x20, 0xc00);
    func_02001cec(obj + 4, 0x20, 3);
    func_02001d48(data_02104e6c.chan);
    func_02001d78(obj + 4, 5);
    if (*(int *)(obj + 0x38) == 0) {
        g = func_0202c06c(0x1cd);
    } else {
        g = func_0202c3f8(*(int *)(obj + 0x38));
    }
    w = func_02005538(g, 12, 5);
    func_0200506c(obj + 4, g, q + 0x20, 0x80 - w / 2, 6, 12);
    func_02001d78(obj + 4, -1);
    return 1;
}
