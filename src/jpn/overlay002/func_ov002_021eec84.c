typedef struct {
    unsigned short id;
    unsigned short side:1;
    unsigned short rest:14;
    unsigned short flag15:1;
} Card;

extern int func_ov002_021e7658(Card *self, int player, int idx);
extern int func_ov002_021e8ce4(Card *self, int player, int idx);
extern int func_ov002_021ea2a0(Card *self, int player, int idx);
extern int func_ov002_021eb874(Card *self, int player, int idx);
extern int func_ov002_021ed514(Card *self, int player, int idx);
extern int func_ov002_021f16e4(Card *self, int player, int idx);

int func_ov002_021eec84(Card *self, int player, int idx) {
    if (self->flag15) {
        switch (self->id) {
        case 0x14c5: return func_ov002_021e8ce4(self, player, idx);
        case 0x169b: return func_ov002_021ed514(self, player, idx);
        case 0x1753: return func_ov002_021eb874(self, player, idx);
        case 0x1a35: return func_ov002_021f16e4(self, player, idx);
        case 0x1b1e: return func_ov002_021e7658(self, player, idx);
        }
    }
    return func_ov002_021ea2a0(self, player, idx);
}
