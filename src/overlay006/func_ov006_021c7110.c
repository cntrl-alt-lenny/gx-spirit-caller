/* func_ov006_021c7110 (ov006, D) - setup that reads a :3 bitfield from a global,
 * picks a glyph id by a flag, measures the string and centres it (128 - w/2),
 * with a signed /2. The lsl#29;lsr#29 pair MUST be a :3 bitfield (a plain &7
 * gives and). Returns 1. */
#include <nitro/g2.h>
#include <nitro/mi.h>

struct Ov006Mode4 { int pad; unsigned chan : 3; };
extern struct Ov006Mode4 data_02104f4c;
extern void func_02001d0c(void *p, int a, int b);
extern void func_02001d68(int c);
extern void func_02001d98(void *p, int a);
extern int  func_02005088(void *p, char *g, void *r, int x, int e, int f);
extern int  func_02005554(char *g, int a, int b);
extern char *func_0202c0c0(int id);
extern char *func_0202c44c(int idx);

int func_ov006_021c7110(char *obj) {
    int q = G2_GetBG2CharPtr();
    char *g;
    int w;
    MIi_CpuClearFast(0, q + 0x20, 0xc00);
    func_02001d0c(obj + 4, 0x20, 3);
    func_02001d68(data_02104f4c.chan);
    func_02001d98(obj + 4, 5);
    if (*(int *)(obj + 0x38) == 0) {
        g = func_0202c0c0(0x1cd);
    } else {
        g = func_0202c44c(*(int *)(obj + 0x38));
    }
    w = func_02005554(g, 12, 5);
    func_02005088(obj + 4, g, q + 0x20, 0x80 - w / 2, 6, 12);
    func_02001d98(obj + 4, -1);
    return 1;
}
