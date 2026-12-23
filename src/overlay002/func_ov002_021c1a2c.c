typedef unsigned short u16;
struct Entry { unsigned id:13; unsigned rest:19; char pad[16]; };
struct Player { char pad[48]; struct Entry cards[5]; char tail[2004]; };
struct Slot { u16 v; char pad[18]; };
struct SlotPlayer { struct Slot slots[5]; char tail[2052]; };
extern struct Player data_ov002_022cf16c[];
extern struct SlotPlayer data_ov002_022cf1a4[];
extern int func_ov002_021b8fcc(int a0, int a1);
extern int func_ov002_021bd030(int self);
extern int func_ov002_021c1954(int self, int arg1);

/* Callers pass a card id as the third argument; it is not used here. */
int func_ov002_021c1a2c(int self, int idx, int id) {
    if (data_ov002_022cf16c[self & 1].cards[idx].id == 0) return 0;
    if (data_ov002_022cf1a4[self & 1].slots[idx].v == 0) return 1;
    if (func_ov002_021c1954(self, idx) != 0) return 0;
    if (func_ov002_021b8fcc(self, idx) != 0) {
        if (func_ov002_021bd030(1 - self) < 0) return 0;
    }
    return 1;
}
