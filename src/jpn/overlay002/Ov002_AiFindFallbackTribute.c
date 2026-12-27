extern unsigned int Ov002_AiGetTributeMask(int player, int forSummon);
extern int Ov002_AiPickFallbackTributeFromMask(int player, int forSummon, unsigned int mask);

int Ov002_AiFindFallbackTribute(int player, int forSummon) {
    unsigned int mask = Ov002_AiGetTributeMask(player, forSummon);

    return Ov002_AiPickFallbackTributeFromMask(player, forSummon, mask);
}
