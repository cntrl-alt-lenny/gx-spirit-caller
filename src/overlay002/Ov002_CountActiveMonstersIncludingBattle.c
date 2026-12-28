extern int Ov002_CountActiveMonstersOfIncludingBattle(int player, int id);

int Ov002_CountActiveMonstersIncludingBattle(int cardId) {
    return Ov002_CountActiveMonstersOfIncludingBattle(0, cardId) +
            Ov002_CountActiveMonstersOfIncludingBattle(1, cardId);
}
