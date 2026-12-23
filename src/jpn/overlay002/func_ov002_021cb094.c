typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
    char pad0[0xd0];
    u32 flags;
    char pad1[0xc58];
    int state;
    int value;
} DuelState;
typedef struct {
    char pad0[2];
    u16 half;
    char pad1[0x808];
    int value;
} DuelAux;
extern DuelState data_ov002_022d008c;
extern DuelAux data_ov002_022ce870;
void func_ov002_021cb094(void)
{
    data_ov002_022d008c.state = 6;
    data_ov002_022d008c.value = (data_ov002_022ce870.half & 1) == 0;
    data_ov002_022d008c.flags |= 1;
    data_ov002_022ce870.value = 0;
}
