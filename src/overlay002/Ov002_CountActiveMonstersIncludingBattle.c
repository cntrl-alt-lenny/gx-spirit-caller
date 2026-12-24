/* Ov002_CountActiveMonstersIncludingBattle: sum the per-player Ov002_CountActiveMonstersOfIncludingBattle result over both
 * players (0 and 1). */
extern int Ov002_CountActiveMonstersOfIncludingBattle(int player, int arg);
int Ov002_CountActiveMonstersIncludingBattle(int arg0) {
    return Ov002_CountActiveMonstersOfIncludingBattle(0, arg0) + Ov002_CountActiveMonstersOfIncludingBattle(1, arg0);
}
