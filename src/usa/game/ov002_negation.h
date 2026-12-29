#ifndef GAME_OV002_NEGATION_H_
#define GAME_OV002_NEGATION_H_

/* What is negated on the field. The arrays are indexed by the player whose cards are negated. */
struct NegationFlags {
    int trapsNegated[2];            /* 1: all Traps; 2: all but Royal Decree */
    int spellsNegated[2];
    int monsterEffectsNegated[2];   /* 1, or the serial of the card that negates */
    int flipEffectsNegated;
    int continuousTrapsNegated;
    int continuousSpellsNegated;
    int fieldSpellsNegated;
    int equipsNegated;
    int defenceMonstersNegated;
};

void Ov002_CollectEffectNegationFlags(struct NegationFlags *state);

#endif
