typedef struct {
    unsigned short id;
    unsigned short side:1;
    unsigned short rest:14;
    unsigned short flag15:1;
} Card;

extern int func_ov002_021e7748(Card *self, int player, int idx);
extern int func_ov002_021e8dd4(Card *self, int player, int idx);
extern int func_ov002_021ea390(Card *self, int player, int idx);
extern int func_ov002_021eb964(Card *self, int player, int idx);
extern int func_ov002_021ed604(Card *self, int player, int idx);
extern int func_ov002_021f17d4(Card *self, int player, int idx);

int func_ov002_021eed74(Card *self, int player, int idx) {
    if (self->flag15) {
        switch (self->id) {
        case 0x14c5: return func_ov002_021e8dd4(self, player, idx);
        case 0x169b: return func_ov002_021ed604(self, player, idx);
        case 0x1753: return func_ov002_021eb964(self, player, idx);
        case 0x1a35: return func_ov002_021f17d4(self, player, idx);
        case 0x1b1e: return func_ov002_021e7748(self, player, idx);
        }
    }
    return func_ov002_021ea390(self, player, idx);
}
