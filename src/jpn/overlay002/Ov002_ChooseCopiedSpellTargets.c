/* Ov002_ChooseCopiedSpellTargets: sub-shape 3 sibling. */
extern int Ov002_RunEffectChoice(unsigned short *effect, unsigned short *previous);

int Ov002_ChooseCopiedSpellTargets(unsigned short *dst, unsigned short *src) {
    int r;
    *dst = *src;
    r = Ov002_RunEffectChoice(dst, src);
    *dst = 0x183e;
    return r;
}
