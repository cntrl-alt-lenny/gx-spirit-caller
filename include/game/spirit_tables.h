#ifndef GAME_SPIRIT_TABLES_H_
#define GAME_SPIRIT_TABLES_H_

#include "game/types.h"

typedef struct { int values[3]; } SpiritEffects;
typedef struct { fx32 byLevel[3]; } SpiritChanceFactors;
typedef struct { unsigned char ids[38]; } IdList;

/* Persons 68 to 85 are the spirits. */
#define FIRST_SPIRIT_PERSON 68

extern const unsigned short gSpiritCardIds[18];
extern const SpiritEffects gSpiritDuelChances;
extern const SpiritChanceFactors gSpiritDuelistChanceFactors;
extern const SpiritEffects gSpiritRecipeChances;
extern const SpiritEffects gSpiritCardGiftBonuses;
extern const SpiritEffects gSpiritClosetItemChances;
extern const SpiritEffects gSpiritPlaceRevealBonuses;
typedef struct {
    unsigned char ids[13];
    unsigned char padD;
} SpiritTitleIds;

extern const SpiritTitleIds gPlayerTitleRequiredSpirits;
extern const IdList gPlayerTitleRequiredPeople;

extern int Spirit_GetEffect(int id);
extern int Spirit_GetObtainChance(int duelist);

#endif
