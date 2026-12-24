#include "../game/ov002_duel.h"

typedef struct { unsigned short flags, kind, id, count; unsigned char pad[0x804]; int active; int state; } State;
typedef struct { unsigned short player:1, kind:4, id:9, type:2; } Record;
typedef struct { unsigned char pad[0x494]; volatile int index; } History;
extern State data_ov002_022ce870;

extern History data_ov002_022ce1a8;
extern unsigned short data_ov002_022ce640[];
extern int Ov002_FindInGrave(int player, int id);
extern int Ov002_FindInRemoved(unsigned int a, unsigned int b);
extern int Ov002_FindInHand(unsigned int a, unsigned int b);
extern void Ov002_MoveGraveCopyToEnd(int player, unsigned short id);
extern void Ov002_MoveRemovedCopyToEnd(int player, unsigned short id);
extern int func_ov002_0229acd0(int a, int b, int c, int d);
extern int Ov002_IsScreenCommandBusy(int arg);
void Ov002_CommandShowTarget(void) {
    int f = (data_ov002_022ce870.flags & 0x8000) ? 1 : 0;
    int t = data_ov002_022ce870.kind;
    int v = data_ov002_022ce870.id;
    int u = data_ov002_022ce870.count;
    Record rec;
    int a;
    switch (data_ov002_022ce870.state) {
    case 0:
        if (t == 14) {
            if (Ov002_FindInGrave(f, v) != data_ov002_022cf08c.players[f & 1].graveCount - 1) {
                Ov002_MoveGraveCopyToEnd(f, (unsigned short)v);
                func_ov002_0229acd0(0x16, f, t, v);
            }
        }
        if (t == 15) {
            if (Ov002_FindInRemoved(f, v) != data_ov002_022cf08c.players[f & 1].removedCount - 1) {
                Ov002_MoveRemovedCopyToEnd(f, (unsigned short)v);
                func_ov002_0229acd0(0x16, f, t, v);
            }
        }
        data_ov002_022ce870.state++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x16) != 0) return;
        if (u >= 6) {
            rec.player = (unsigned short)f;
            rec.kind = (unsigned short)t;
            rec.id = (unsigned short)v;
            rec.type = data_ov002_022cf08c.records[rec.id].count;
            data_ov002_022ce640[data_ov002_022ce1a8.index] = *(unsigned short *)&rec;
            data_ov002_022ce1a8.index = (data_ov002_022ce1a8.index + 1) & 0x7f;
        }
        if (t != 11) a = 0;
        else a = Ov002_FindInHand(f, v);
        func_ov002_0229acd0(0x17, f, (unsigned short)((unsigned char)t | ((unsigned char)a << 8)), t == 13 ? 1 : 0);
        data_ov002_022ce870.state++;
        break;
    case 2:
        if (Ov002_IsScreenCommandBusy(0x17) == 0) data_ov002_022ce870.active = 0;
        break;
    }
}
