/* func_0204f29c: init call, then populate several fields on the
 * func_0204987c() singleton (called fresh, uncached, for each field
 * write), then register 5 (id, data) pairs via func_020677dc.
 */
#include "../game/match_record.h"

extern void func_0204f34c(int x);
extern void func_020677dc(int id, void *data);
extern char data_020ff894[];
extern char data_020ff8a0[];
extern char data_020ff8c0[];
extern char data_020ff8cc[];
extern char data_020ff8d8[];

void func_0204f29c(int param0, int param1, int param2, int param3)
{
    func_0204f34c(0);
    func_0204987c()->mode = param0;
    func_0204987c()->unk16 = param1;
    func_0204987c()->unk45c = param2;
    func_0204987c()->unk460 = param3;
    func_0204987c()->unk175 = 0;
    func_0204987c()->unk2c8[0] = 0;
    func_020677dc(0x32, data_020ff8a0);
    func_020677dc(0x33, data_020ff8c0);
    func_020677dc(0x34, data_020ff8cc);
    func_020677dc(0x35, data_020ff8d8);
    func_020677dc(0x36, data_020ff894);
}
