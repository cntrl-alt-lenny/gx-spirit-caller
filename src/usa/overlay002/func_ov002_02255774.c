typedef int s32;

struct Ctx {
    char pad[0xcec];
    s32 w;
};

extern struct Ctx data_ov002_022d008c;
extern s32 func_ov002_021babc8(s32 a, s32 b, s32 c);
extern int func_ov002_021bb82c(int player, int id);
extern int func_ov002_021de390(s32 a, s32 b, s32 c, s32 d);

s32 func_ov002_02255774(void)
{
    s32 p;
    s32 j;
    s32 i;

    for (i = 0; i < 2; i++) {
        p = data_ov002_022d008c.w ^ i;
        for (j = 0; j <= 4; j++) {
            if (func_ov002_021babc8(p, j, 0x147a) != 0 && func_ov002_021bb82c(p, 0x146f) == 0) {
                func_ov002_021de390(p, j, 0, 0);
                return 1;
            }
        }
    }
    return 0;
}
