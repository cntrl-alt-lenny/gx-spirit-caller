typedef unsigned int u32;
typedef unsigned short u16;
struct Ctx { char pad[0xcec]; int w; };
struct Slot { char pad[0x38]; u16 h38; u16 pad3a; u32 w3c; u32 w40; };
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0c0[];
extern struct Ctx data_ov002_022d008c;
extern int func_ov002_021babc8(int a0, int a1, int a2);
extern int func_ov002_021b9dec(int a0, int a1);
extern int func_ov002_021de390(int arg0, int arg1, int arg2, int arg3);
int func_ov002_022558b0(int id)
{
    int i, player, j, k, off;
    struct Slot *p;
    for (i = 0; i < 2; i++) {
        player = data_ov002_022d008c.w ^ i;
        off = (player & 1) * 0x868;
        for (j = 0; j <= 4; j++) {
            if (func_ov002_021babc8(player, j, id) != 0) {
                p = (struct Slot *)(data_ov002_022cf08c + off);
                for (k = 0; k < 5; k++) {
                    if (k != j && id == func_ov002_021b9dec(player, k) && p->h38 != 0) {
                        u32 f = p->w40;
                        if ((((f >> 1) | (f >> 2)) & 1) == 0) {
                            if (*(u16 *)(data_ov002_022cf0c0 + off + j * 20) > *(u16 *)(data_ov002_022cf0c0 + off + k * 20)) {
                                func_ov002_021de390(player, j, 0, 0);
                                return 1;
                            } else {
                                func_ov002_021de390(player, k, 0, 0);
                                return 1;
                            }
                        }
                    }
                    p = (struct Slot *)((char *)p + 20);
                }
            }
        }
    }
    return 0;
}

