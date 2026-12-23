typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { char pad[0xd0]; u32 flags; } DuelState;
typedef struct { char pad[0x16]; u16 index; } First;
typedef struct { char pad[0x7e]; u16 index; } Second;
typedef struct { char pad[0x80c]; int value; } DuelAux;
extern DuelState data_ov002_022d008c;
extern First data_ov002_022cf18c;
extern Second data_ov002_022cf98c;
extern DuelAux data_ov002_022ce870;
extern void func_ov002_021b20ac(int idx, int arg1, int arg2, int arg3);
extern void func_ov002_021b29d4(void);
void func_ov002_021cb0e0(void)
{
    if (data_ov002_022d008c.flags & 1) {
        func_ov002_021b20ac(data_ov002_022cf18c.index, 0x19b8, 1, 1);
        func_ov002_021b20ac(data_ov002_022cf98c.index, 0x19b8, 1, 1);
    }
    data_ov002_022d008c.flags &= ~1;
    func_ov002_021b29d4();
    data_ov002_022ce870.value = 0;
}
