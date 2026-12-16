typedef unsigned short u16;
typedef struct Card {
    u16 id;
    u16 side : 1;
    u16 unused2 : 11;
    u16 mode : 2;
    u16 flipped : 1;
    u16 unused3 : 1;
} Card;
extern int func_ov002_021df818(Card *card, int side, int amount);
extern void func_ov002_021e05fc(int side, int amount);
/* The second argument is still in r1 at the call: the original keeps r1 free
 * for it, although the callee's own body never reads it. */
extern int func_ov002_0220e988(Card *self, int arg1);
int func_ov002_0221e650(Card *card, int arg1) {
    if (card->mode == 0) {
        func_ov002_0220e988(card, arg1);
        func_ov002_021e05fc(card->side, 600);
        func_ov002_021e05fc(1 - card->side, 600);
    } else {
        func_ov002_021df818(card, 1 - (card->side ^ card->flipped), 100);
    }
    return 0;
}
