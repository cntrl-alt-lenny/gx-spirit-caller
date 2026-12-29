#ifndef GAME_SPIRIT_TABLES_H_
#define GAME_SPIRIT_TABLES_H_

typedef struct { int values[3]; } SpiritEffects;
typedef struct { unsigned char ids[38]; } IdList;

extern const unsigned short gSpiritCardIds[];
extern const SpiritEffects gSpirit4EffectByLevel;
extern const SpiritEffects gSpiritDuelistChanceFactors;
extern const SpiritEffects gSpiritRecipeChances;
extern const SpiritEffects gSpirit10EffectByLevel;
extern const SpiritEffects gSpiritClosetItemChances;
extern const SpiritEffects gSpirit11Effects;
typedef struct {
    unsigned char ids[13];
    unsigned char padD;
} SpiritTitleIds;

extern const SpiritTitleIds gPlayerTitleRequiredSpirits;
extern const IdList gPlayerTitleRequiredPeople;

extern int Spirit_GetEffect(int id);
extern int Spirit_GetObtainChance(int duelist);

#endif
