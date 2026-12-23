extern char data_ov002_022cf0c4[];
extern int func_ov002_021b9dec(int player, int index);
/* This caller passes the card ID in r0; the current C callee ignores it. */
extern int func_0202ea5c(int unused0);
extern int func_0202f5cc(int id, int *out);
extern int func_ov002_021c22cc(int player, int index);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021bc1a8(int player, int index);
struct Self { unsigned short f0; unsigned short side:1; unsigned short pad:5; unsigned short kind:6; };
int func_ov002_021f0758(struct Self *self, int player, int idx) {
    int id = func_ov002_021b9dec(player, idx);
    if (self->kind == 0x23) return 1;
    if (id == 0) return 0;
    if (idx >= 5) return 0;
    if (self->side != player) return 0;
    if (*(unsigned short *)(data_ov002_022cf0c4 + (player & 1)*0x868 + idx*20) == 0) return 0;
    if (func_0202ea5c(id) == 0) return 0;
    if (func_0202f5cc(id, 0) == 0) return 0;
    if (func_ov002_021c22cc(player, idx) == 0) return 0;
    if (func_ov002_021bc538(self->side) == 0) {
        if (func_ov002_021bc1a8(player, idx) == 0) return 0;
    }
    return 1;
}

