/* Close every script slot that is in use, run the two teardown calls and
 * clear the whole player (0x30f4 bytes). */
#include <nitro/mi.h>

extern int Script_Close(void *p);
extern int func_02021bac(void);
extern int func_02023188(void);

typedef struct {
    int  f0;
    int  f4;
    char pad[0x618 - 8];
} Entry020210b8;

extern struct {
    char pad0[0x34];
    Entry020210b8 slots[8];
} data_02194340;

int ScriptPlayer_Finish(void) {
    void *fillbase = &data_02194340;
    int i;
    Entry020210b8 *e = data_02194340.slots;
    for (i = 0; i < 8; i++) {
        if (e->f4 != 0) {
            Script_Close(e);
        }
        e++;
    }
    func_02023188();
    func_02021bac();
    Fill32(0, fillbase, 0x30f4);
    return 1;
}
