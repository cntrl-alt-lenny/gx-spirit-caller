typedef unsigned short u16;
typedef struct { u16 f0, f2, f4, f6; char pad[0x804]; int active; } State;
extern State data_ov002_022ce870;
typedef struct { int raw; } Packed;
extern Packed data_ov002_022cdba8[];
extern Packed *Ov002_GetCardWordByCopy(int unused0);
extern int func_ov002_0229acd0(int cmd, int a, int b, int c);
static inline int pack(u16 hi, u16 lo) { return lo | (hi << 16); }
void func_ov002_021d2c30(void) {
    int flag = (data_ov002_022ce870.f0 & 0x8000) ? 1 : 0;
    int type = data_ov002_022ce870.f2;
    int slot = data_ov002_022ce870.f4;
    int id = data_ov002_022ce870.f6;
    data_ov002_022cdba8[slot] = *Ov002_GetCardWordByCopy(id);
    func_ov002_0229acd0(0x2b, flag, type, pack(slot, id));
    data_ov002_022ce870.active = 0;
}

