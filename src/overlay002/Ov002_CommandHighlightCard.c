typedef struct { unsigned short flags, kind, id; unsigned char pad[0x806]; int active; int state; } State;
extern State data_ov002_022ce950;
extern char data_ov002_022cf180[];
extern char data_ov002_022cf188[];
extern unsigned int Ov002_FindCard(int id);
extern int Ov002_FindInGrave(int player, int id);
extern int Ov002_FindInRemoved(unsigned int a, unsigned int b);
extern void Ov002_MoveGraveCopyToEnd(int player, unsigned short id);
extern void Ov002_MoveRemovedCopyToEnd(int player, unsigned short id);
extern int func_ov002_0229ade0(int a, int b, int c, int d);
extern int Ov002_IsScreenCommandBusy(int arg);

void Ov002_CommandHighlightCard(void) {
    int f = (data_ov002_022ce950.flags & 0x8000) ? 1 : 0;
    int t;
    int v = data_ov002_022ce950.id;
    t = data_ov002_022ce950.kind;
    int u;
    if (v == 0) u = 0;
    else u = (unsigned short)(Ov002_FindCard(v) >> 16);
    switch (data_ov002_022ce950.state) {
    case 0:
        if (t == 14) {
            if (Ov002_FindInGrave(f, v) != *(int *)(data_ov002_022cf180 + (f & 1) * 0x868) - 1) {
                Ov002_MoveGraveCopyToEnd(f, (unsigned short)v);
                func_ov002_0229ade0(0x16, f, t, v);
            }
        }
        if (t == 15) {
            if (Ov002_FindInRemoved(f, v) != *(int *)(data_ov002_022cf188 + (f & 1) * 0x868) - 1) {
                Ov002_MoveRemovedCopyToEnd(f, (unsigned short)v);
                func_ov002_0229ade0(0x16, f, t, v);
            }
        }
        data_ov002_022ce950.state = data_ov002_022ce950.state + 1;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x16) != 0) return;
        func_ov002_0229ade0(7, f, t, u);
        data_ov002_022ce950.state = data_ov002_022ce950.state + 1;
        break;
    case 2:
        if (Ov002_IsScreenCommandBusy(7) == 0) data_ov002_022ce950.active = 0;
        break;
    }
}



