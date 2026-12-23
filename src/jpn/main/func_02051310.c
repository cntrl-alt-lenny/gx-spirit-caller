/* func_02051310: init call, then populate several fields on the
 * func_0204987c() singleton (called fresh, uncached, for each field
 * write) and one byte of data_0219dbac, kick two more inits, then
 * bail unless both a readiness flag and a field are clear, finally
 * dispatching func_020515a4 with the singleton's field_1f8.
 */
#include "../game/match_record.h"

extern void func_0204f29c(int p0, int p1, int p2, int p3);
extern void func_02049868(int x);
extern int  func_0204f7ac(void);
extern int  func_0204ab14(int r4);
extern void func_020515a4(int x);
extern unsigned char data_0219dbac[];

void func_02051310(int a0, int a1, int a2, int a3, int a4) {
    func_0204f29c(2, a0, a1, a2);
    *(int *)((char *)func_0204987c() + 0x464) = a3;
    func_0204987c()->unk468 = a4;
    func_0204987c()->unkf4[0] = func_0204987c()->unk1f8;
    func_0204987c()->unk2e8 = 1;
    func_0204987c()->unke = 0;
    data_0219dbac[1] = 0;

    func_02049868(0xa);
    if (func_0204ab14(func_0204f7ac()) != 0) {
        return;
    }
    if (*(int *)((char *)func_0204987c() + 0x10) != 0) {
        return;
    }
    func_020515a4(func_0204987c()->unk1f8);
}
