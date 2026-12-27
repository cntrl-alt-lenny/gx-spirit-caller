#include "game/ov002_screen.h"

typedef struct { unsigned short side:1, area:5, index:8, rest:2; } EffectLocation;
typedef union { EffectLocation bits; unsigned short raw; } PackedLocation;
extern char data_ov002_022d1830[];
extern int Ov002_GetDuelEffectPosition(char *effects, int player, int area, int index, void *out);
extern int Script_Close(void *slot);
#define FIELD(o) (*(int *)(effects + (o)))
#define LOCATION(o) (*(EffectLocation *)(effects + (o)))
#define SAME_ZONE(a,bits) ((a).side == (bits).side && (a).area == (bits).area)
int Ov002_StartDuelEffect(char *effects, int mode, int argument) {
    FIELD(0xc54) = mode;
    FIELD(0xc58) = argument;
    FIELD(0xc60) = 0;
    FIELD(0xc64) = 0;
    switch (mode) {
    case DUEL_EFFECT_SUMMON:
    case DUEL_EFFECT_BATTLE_DAMAGE:
    case DUEL_EFFECT_BATTLE_DESTRUCTION:
    case DUEL_EFFECT_PLACEMENT:
    case DUEL_EFFECT_SLOT_LINK:
    case DUEL_EFFECT_MATERIAL:
    case DUEL_EFFECT_NEGATION:
    case DUEL_EFFECT_REMOVAL:
    case DUEL_EFFECT_REVEAL:
    case DUEL_EFFECT_COUNTER:
    case DUEL_EFFECT_DECK_SHUFFLE:
    case DUEL_EFFECT_HAND_SHUFFLE:
    case DUEL_EFFECT_MONSTER_SHUFFLE: {
        PackedLocation location;
        location.raw = *(unsigned short *)(data_ov002_022d1830 + 0x90);
        *(unsigned short *)(effects + 0xc68) = location.raw;
        Ov002_GetDuelEffectPosition(effects, location.bits.side, location.bits.area,
                location.bits.index, effects + 0xc80);
    }
        break;
    case DUEL_EFFECT_ACTIVATION:
    case DUEL_EFFECT_DESTRUCTION:
    case DUEL_EFFECT_TURN_COUNTER: {
        PackedLocation location;
        location.raw = *(unsigned short *)(data_ov002_022d1830 + 0x92);
        *(unsigned short *)(effects + 0xc68) = location.raw;
        Ov002_GetDuelEffectPosition(effects, location.bits.side, location.bits.area,
                location.bits.index, effects + 0xc80);
    }
        break;
    case DUEL_EFFECT_CARD_MOVE: {
        PackedLocation location;
        location.raw = *(unsigned short *)(effects + 0xc6a);
        *(unsigned short *)(effects + 0xc68) = location.raw;
        Ov002_GetDuelEffectPosition(effects, location.bits.side, location.bits.area,
                location.bits.index, effects + 0xc80);
    }
        break;
    }
    if (mode == DUEL_EFFECT_SUMMON) {
        FIELD(0xd30) = FIELD(0xc58) == 2;
    }
    if (mode == DUEL_EFFECT_NEGATION) {
        FIELD(0xcf8) = SAME_ZONE(LOCATION(0xc68), LOCATION(0xc74)) || SAME_ZONE(LOCATION(0xc68),
                LOCATION(0xc76));
    } else if (mode != DUEL_EFFECT_BATTLE_DESTRUCTION) {
        FIELD(0xcf8) = 0;
    }
    if (mode == DUEL_EFFECT_CARD_MOVE) {
        FIELD(0xcd4) = 10;
    }
    if (mode == DUEL_EFFECT_COUNTER) {
        FIELD(0xd0c) = (unsigned char)(((unsigned short)((unsigned)FIELD(0xc58) >> 16)) >> 8);
    }
    if (((mode == DUEL_EFFECT_DESTRUCTION || mode == DUEL_EFFECT_REMOVAL ||
            mode == DUEL_EFFECT_MATERIAL || mode == DUEL_EFFECT_CARD_MOVE) &&
            SAME_ZONE(LOCATION(0xc6a), ((EffectLocation *)(effects +
            0xc74))[LOCATION(0xc6a).side])) || mode == DUEL_EFFECT_EXODIA) {
        if (((void **)(effects + 0xd50))[LOCATION(0xc6a).side] != 0) {
            if (((void **)(effects + 0xd50))[LOCATION(0xc6a).side] != (void *)-1) {
                Script_Close(((void **)(effects + 0xd50))[LOCATION(0xc6a).side]);
                ((void **)(effects + 0xd50))[LOCATION(0xc6a).side] = (void *)-1;
            }
            ((EffectLocation *)(effects + 0xc74))[LOCATION(0xc6a).side].side = LOCATION(0xc6a).side;
            ((EffectLocation *)(effects + 0xc74))[LOCATION(0xc6a).side].area = 31;
            ((EffectLocation *)(effects + 0xc78))[LOCATION(0xc6a).side].side = LOCATION(0xc6a).side;
            ((EffectLocation *)(effects + 0xc78))[LOCATION(0xc6a).side].area = LOCATION(0xc6a).area;
        }
    }
    FIELD(0xd3c) = 0;
    return 1;
}
