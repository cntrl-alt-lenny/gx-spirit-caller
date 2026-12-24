/* Ov002_AiUsesInsectImitation: loop i in [0,5); on a hit from the first sink,
 * chain two more calls (self->b0 and self->f0 re-read fresh each site,
 * matching the orig's repeated ldrh reloads across each bl). Returns 1
 * on the first successful chain, else 0. */
struct Ov002Self { unsigned short f0; unsigned short b0 : 1; };
extern int Ov002_EffectFitsSlot(struct Ov002Self *self, int bit0, int i);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_CountListableCards(int bit0, int f0, int call2result);

int Ov002_AiUsesInsectImitation(struct Ov002Self *self) {
    int i;
    for (i = 0; i < 5; i++) {
        if (Ov002_EffectFitsSlot(self, self->b0, i) != 0) {
            int call2 = Ov002_GetSlotLevel(self->b0, i);
            if (Ov002_CountListableCards(self->b0, self->f0, call2) != 0)
                return 1;
        }
    }
    return 0;
}
