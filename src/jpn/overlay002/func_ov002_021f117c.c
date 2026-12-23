struct Self {
    unsigned short f0;
    unsigned short owner : 1;
    unsigned short : 15;
    unsigned short f4, f6;
    unsigned short key, mask;
};
extern int func_ov002_021bc7e8(int self, int player, int slot);
extern int func_ov002_0223b340(int arg0, int arg1, int arg2);
extern int func_ov002_0223b378(int key);
extern int func_ov002_0223b3d4(int key, int idx);
extern char data_ov002_022cf0c4[];
int func_ov002_021f117c(struct Self *self, int player, int slot) {
    int i, key, mask, count;
    if (func_ov002_021bc7e8(self->owner, player, slot) != 0) {
        if (self->owner == player || *(unsigned short *)(data_ov002_022cf0c4 + (player & 1) * 0x868 + slot * 20) != 0) {
            key = self->key;
            mask = self->mask;
            count = func_ov002_0223b378(key);
            for (i = 0; i < count; i++) {
                if (!(mask & (1 << i))) {
                    if (func_ov002_0223b340(func_ov002_0223b3d4(key, i), player, slot) != 0)
                        return 1;
                }
            }
        }
    }
    return 0;
}
