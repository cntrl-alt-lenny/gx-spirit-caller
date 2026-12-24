#include "game/ov002_duel.h"

struct Self { u16 code; struct { u16 side:1; u16 rest:15; } flags; };
struct State { char pad[0x48c]; void *current; char pad2[0x128]; int step; };
extern struct State data_ov002_022ce288;

extern int Card_GetName(int a0);
extern void func_ov002_021ae400(int a, int b);
extern void Ov002_AddTarget(struct Self *self, int side, int slot);
extern int func_ov002_02240ee4(int a, int b, int c);
extern int func_ov002_02240efc(void *a, int b, int c);
extern int func_ov002_02240f44(void *arg0, int arg1, int arg2);
extern void Ov002_StartSlotSelection(int arg0, int arg1, int arg2);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_FormatText(char *dest, int format, int value);
int func_ov002_02240f88(struct Self *self, u16 *arg) {
    int callback;
    char buffer[256];
    switch (self->code) {
    case 0x1327: callback = (int)func_ov002_02240ee4; break;
    case 0x140a: callback = (int)func_ov002_02240efc; break;
    case 0x1719: callback = (int)func_ov002_02240f44; break;
    }
    switch (data_ov002_022ce288.step) {
    case 0:
        Ov002_FormatText(buffer, 0x8a, Card_GetName(*arg));
        func_ov002_021ae400(self->flags.side, (int)buffer);
        data_ov002_022ce288.current = arg;
        Ov002_StartSlotSelection(self->flags.side, self->code, callback);
        data_ov002_022ce288.step++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked()) {
            Ov002_AddTarget(self, data_ov002_022cf16c.selectedPlayer, data_ov002_022cf16c.selectedArea + data_ov002_022cf16c.selectedIndex);
            data_ov002_022ce288.step++;
            return 0;
        } else {
            data_ov002_022ce288.step--;
            return 0;
        }
    case 2:
        data_ov002_022ce288.current = self;
        return 1;
    }
    return 0;
}
