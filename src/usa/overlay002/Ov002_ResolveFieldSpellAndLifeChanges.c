typedef unsigned short u16;
typedef struct Card {
    u16 id;
    u16 side : 1;
    u16 unused2 : 11;
    u16 mode : 2;
    u16 flipped : 1;
    u16 unused3 : 1;
} Card;
extern int Ov002_DealEffectDamage(Card *card, int side, int amount);
extern void Ov002_QueueGainLifePoints(int side, int amount);
/* The second argument is still in r1 at the call: the original keeps r1 free
 * for it, although the callee's own body never reads it. */
extern int Ov002_ResolveReplaceFieldSpell(Card *effect, int arg1);
int Ov002_ResolveFieldSpellAndLifeChanges(Card *card, int arg1) {
    if (card->mode == 0) {
        Ov002_ResolveReplaceFieldSpell(card, arg1);
        Ov002_QueueGainLifePoints(card->side, 600);
        Ov002_QueueGainLifePoints(1 - card->side, 600);
    } else {
        Ov002_DealEffectDamage(card, 1 - (card->side ^ card->flipped), 100);
    }
    return 0;
}
