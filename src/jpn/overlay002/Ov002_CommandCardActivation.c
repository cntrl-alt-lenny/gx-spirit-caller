#include "../game/ov002_duel.h"

typedef struct { u16 f0, f2, f4, f6; char pad[0x804]; int f80c, f810; } Ctx;
extern Ctx data_ov002_022ce870;

extern int Ov002_FindCard(int val);
extern void Ov002_MoveGraveCopyToEnd(int player, u16 val);
extern void Ov002_MoveRemovedCopyToEnd(int player, u16 val);
extern int Ov002_GetRawCardIdAt(int player, int kind, int extra);
extern int func_ov002_0229acd0(int a, int b, int c, int d);
extern int Ov002_IsScreenCommandBusy(int arg);
void Ov002_CommandCardActivation(void) {
    int flag = (data_ov002_022ce870.f0 & 0x8000) != 0;
    int kind, id, val;
    val = data_ov002_022ce870.f6;
    kind = data_ov002_022ce870.f2;
    id = data_ov002_022ce870.f4;
    int result = Ov002_FindCard(val);
    int index = -1;
    if ((result & 0xff) == flag && (((int)(u16)result >> 8) & 0xff) == kind)
        index = (u16)((unsigned int)result >> 16);
    switch (data_ov002_022ce870.f810) {
    case 0:
        if (kind == 14 && index >= 0 && index != data_ov002_022cf08c.players[flag & 1].graveCount - 1) {
            Ov002_MoveGraveCopyToEnd(flag, (u16)val);
            func_ov002_0229acd0(0x16, flag, kind, val);
        }
        if (kind == 15 && index >= 0 && index != data_ov002_022cf08c.players[flag & 1].removedCount - 1) {
            Ov002_MoveRemovedCopyToEnd(flag, (u16)val);
            func_ov002_0229acd0(0x16, flag, kind, val);
        }
        data_ov002_022ce870.f810++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x16) != 0) return;
        func_ov002_0229acd0(0x43, flag, id, 0);
        data_ov002_022ce870.f810++;
        break;
    case 2:
        if (Ov002_IsScreenCommandBusy(0x43) != 0) return;
        if (index < 0 || (kind <= 10 && Ov002_GetRawCardIdAt(flag, kind, index) == 0)) {
            u16 packed = flag & 1;
            packed |= 0x20;
            func_ov002_0229acd0(0x20, packed, id, val);
        }
        else
            func_ov002_0229acd0(0x20, (u16)((flag & 1) | ((kind & 31) << 1) | ((index & 255) << 6)), id, val);
        data_ov002_022ce870.f810++;
        break;
    case 3:
        if (Ov002_IsScreenCommandBusy(0x20) != 0) return;
        if (data_ov002_022cf08c.phase == 2)
            data_ov002_022cf08c.players[data_ov002_022cf08c.turnPlayer & 1].slots[11].flags |= 0x100000;
        data_ov002_022ce870.f80c = 0;
        break;
    }
}
