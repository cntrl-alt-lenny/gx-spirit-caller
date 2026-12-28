#include "../game/ov002_animation.h"
#include "../game/script_player.h"

/* Interior label, 0x500 into the board: its cursor and the location last asked for. */
extern struct {
    char pad0[0x90];
    Ov002BoardLocation cursor;
    Ov002BoardLocation requested;
} data_ov002_022d1830;

extern int Ov002_GetDuelEffectPosition(Ov002Animation *effects, int player, int area, int index,
        Ov002EffectPoint *out);

/* Copied through the raw halfword: a structure assignment compiles to more code. */
typedef union {
    Ov002BoardLocation bits;
    u16 raw;
} PackedLocation;

#define RAW(location) (*(u16 *)&(location))
#define SAME_ZONE(a, b) ((a).player == (b).player && (a).area == (b).area)

/* Starts one of the DUEL_EFFECT animations; effects is the Ov002Animation. Effects on one card take
 * its location from the screen command and look up where it lies. */
int Ov002_StartDuelEffect(Ov002Animation *effects, int mode, int argument) {
    effects->mode = mode;
    effects->argument = argument;
    effects->step = 0;
    effects->timer = 0;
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

        location.raw = RAW(data_ov002_022d1830.cursor);
        RAW(effects->selected) = location.raw;
        Ov002_GetDuelEffectPosition(effects, location.bits.player, location.bits.area,
                location.bits.index, &effects->position);
    }
        break;
    case DUEL_EFFECT_ACTIVATION:
    case DUEL_EFFECT_DESTRUCTION:
    case DUEL_EFFECT_TURN_COUNTER: {
        PackedLocation location;

        location.raw = RAW(data_ov002_022d1830.requested);
        RAW(effects->selected) = location.raw;
        Ov002_GetDuelEffectPosition(effects, location.bits.player, location.bits.area,
                location.bits.index, &effects->position);
    }
        break;
    case DUEL_EFFECT_CARD_MOVE: {
        PackedLocation location;

        location.raw = RAW(effects->from);
        RAW(effects->selected) = location.raw;
        Ov002_GetDuelEffectPosition(effects,location.bits.player, location.bits.area,
                location.bits.index, &effects->position);
    }
        break;
    }
    if (mode == DUEL_EFFECT_SUMMON) {
        effects->created = effects->argument == 2;
    }
    if (mode == DUEL_EFFECT_NEGATION) {
        effects->sameZone = SAME_ZONE(effects->selected, effects->current[0]) ||
                SAME_ZONE(effects->selected, effects->current[1]);
    } else if (mode != DUEL_EFFECT_BATTLE_DESTRUCTION) {
        effects->sameZone = 0;
    }
    if (mode == DUEL_EFFECT_CARD_MOVE) {
        effects->moveDelay = 10;
    }
    if (mode == DUEL_EFFECT_COUNTER) {
        effects->counterKind =
                (unsigned char)(((unsigned short)((unsigned)effects->argument >> 16)) >> 8);
    }
    /* A card leaving a zone that one of the two tasks stands for closes that task. */
    if (((mode == DUEL_EFFECT_DESTRUCTION || mode == DUEL_EFFECT_REMOVAL ||
            mode == DUEL_EFFECT_MATERIAL || mode == DUEL_EFFECT_CARD_MOVE) &&
            SAME_ZONE(effects->from, effects->current[effects->from.player])) ||
            mode == DUEL_EFFECT_EXODIA) {
        if (effects->tasks[effects->from.player] != 0) {
            if (effects->tasks[effects->from.player] != (void *)-1) {
                Script_Close((Script *)effects->tasks[effects->from.player]);
                effects->tasks[effects->from.player] = (void *)-1;
            }
            effects->current[effects->from.player].player = effects->from.player;
            effects->current[effects->from.player].area = 31;
            effects->last[effects->from.player].player = effects->from.player;
            effects->last[effects->from.player].area = effects->from.area;
        }
    }
    effects->battleActive = 0;
    return 1;
}
