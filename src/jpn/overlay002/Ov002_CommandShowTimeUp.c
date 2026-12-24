/* Ov002_CommandShowTimeUp: if data_ov002_022ce870.f810 is 0, seed timeUpTurn
 * from turnCount (only when f2==0), fire a 0x3d command carrying f2, and
 * increment f810. Otherwise, clear f80c only if Ov002_IsScreenCommandBusy(0x3d)
 * reports 0. */
#include "../game/ov002_duel.h"

typedef struct {
    char _pad0[2];
    unsigned short f2;
    char _pad1[0x808];
    int f80c;
    int f810;
} S021d1abc;

extern S021d1abc data_ov002_022ce870;

extern int func_ov002_0229acd0(int cmd, int a, int b, int c);
extern int Ov002_IsScreenCommandBusy(int arg);

void Ov002_CommandShowTimeUp(void) {
    unsigned short f2 = data_ov002_022ce870.f2;

    if (data_ov002_022ce870.f810 == 0) {
        if (f2 == 0) {
            data_ov002_022cf08c.timeUpTurn = data_ov002_022cf08c.turnCount;
        }
        func_ov002_0229acd0(0x3d, f2, 0, 0);
        data_ov002_022ce870.f810++;
    } else {
        if (Ov002_IsScreenCommandBusy(0x3d) == 0) {
            data_ov002_022ce870.f80c = 0;
        }
    }
}
