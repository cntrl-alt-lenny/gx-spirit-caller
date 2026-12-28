#include "../game/ov002_ai.h"
#include "game/ov002_ai_cards.h"

struct State { int side; int target; int pad[5]; int attackerSlot; int targetSlot; };
extern struct State gOv002_Battle;

extern int Card_GetAttack(int id);
extern int Card_IsDestinyHero(int id);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CountFaceUpMonstersOfType(int player, int attr);
extern int Ov002_CountMonstersByPosition(u32 side, u32 id);
extern int Ov002_CanAttack(int player, int slot, int mode);
extern int Ov002_CountMonstersInGrave(int player);
extern int Ov002_GetSlotAttack(int player, int slot);
extern int Ov002_GetSlotDefense(int player, int slot);
extern int Ov002_GetSlotBaseDefense(int a, int b);
extern int Ov002_EffectFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_AiIsGraveBenefitCard(int id);
extern int Ov002_AiCanPayDiscard(Ov002Effect *effect, Ov002Effect *previous);

static inline int positive(int value) { return value < 0 ? 0 : value; }

int Ov002_AiTestDamageStepReply(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->event == 20) {
        unsigned owner = effect->player;
        int side = gOv002_Battle.side;
        int slot = gOv002_Battle.attackerSlot;
        unsigned target = gOv002_Battle.target;
        int targetSlot = gOv002_Battle.targetSlot;
        int direct = targetSlot >= MONSTER_SLOTS;
        int i;
        int attackChange = 0, defenceChange = 0;
        switch (effect->id) {
        case GRACEFUL_DICE:
            attackChange = 400;
            defenceChange = attackChange;
            break;
        case SKULL_DICE:
            attackChange -= 400;
            defenceChange = attackChange;
            break;
        case REINFORCEMENTS:
            attackChange = 500;
            break;
        case CASTLE_WALLS:
            defenceChange = 500;
            break;
        case RUSH_RECKLESSLY:
            attackChange = 700;
            break;
        case THE_RELIABLE_GUARDIAN:
            defenceChange = 700;
            break;
        case SNAKE_FANG:
            defenceChange -= 500;
            break;
        case MASK_OF_WEAKNESS:
            attackChange -= 700;
            break;
        case DEAL_OF_PHANTOM:
            attackChange = Ov002_CountMonstersInGrave(owner) * 100;
            break;
        case SHRINK:
            attackChange = -Card_GetAttack(DUEL.players[target & 1].slots[targetSlot].card.id) / 2;
            break;
        case BARK_OF_DARK_RULER:
            attackChange = -DUEL.players[owner & 1].lifePoints;
            if (Ov002_AiIsGraveBenefitCard(DUEL.players[target & 1].slots[targetSlot].card.id)) {
                return 0;
            }
            if (DUEL.players[target & 1].slots[targetSlot].battlePosition) {
                if (attackChange <= - 800) {
                    attackChange = -800;
                }
            }
            break;
        case CURSE_OF_AGING:
            if (!Ov002_AiCanPayDiscard(effect, previous)) {
                return 0;
            }
            attackChange = 500;
            break;
        case THE_BIG_MARCH_OF_ANIMALS:
            attackChange = Ov002_CountFaceUpMonstersOfType(owner, 11) * 200;
            break;
        case RISING_ENERGY:
            attackChange = 1500;
            break;
        case ENERGY_DRAIN:
            defenceChange = DUEL.players[(1 - owner) & 1].handCount * 200;
            attackChange = defenceChange;
            break;
        case MICRO_RAY:
            defenceChange -= 4000;
            break;
        case BLAST_WITH_CHAIN:
            attackChange = 500;
            break;
        case PYRAMID_ENERGY:
            attackChange = 200;
            defenceChange = 500;
            break;
        case LIMITER_REMOVAL:
            if (side != target) {
                if (side == owner) {
                    int count = 0;
                    if (!DUEL.players[side & 1].slots[slot].battlePosition &&
                            Ov002_EffectFitsSlot(effect, side, slot)) {
                        for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
                            if (Ov002_EffectFitsSlot(effect, owner, i) && !DUEL.players[owner &
                                    1].slots[i].battlePosition) {
                                count += 1 + (DUEL.players[owner &
                                        1].slots[i].card.id == CYBER_TWIN_DRAGON);
                            }
                        }
                        if (Ov002_CountMonstersByPosition(1 - owner, 1) + 1 < count) {
                            return 1;
                        }
                    }
                } else {
                    if (!DUEL.players[target & 1].slots[targetSlot].battlePosition &&
                            Ov002_EffectFitsSlot(effect, side, slot)) {
                        int a = Ov002_GetSlotAttack(target, targetSlot);
                        int b = Ov002_GetSlotAttack(side, slot);
                        if (a * 2 - b >= DUEL.players[(1 - owner) & 1].lifePoints) {
                            return 1;
                        }
                    }
                }
            }
            break;
        case UNITY:
            for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
                if (i != targetSlot && DUEL.players[owner & 1].slots[i].faceUp) {
                    defenceChange += Ov002_GetSlotBaseDefense(owner, i);
                }
            }
            break;
        case COVERING_FIRE:
            for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
                if (Ov002_EffectFitsSlot(effect, owner, i)) {
                    int a = Ov002_GetSlotAttack(owner, i);
                    attackChange = a > attackChange ? a : attackChange;
                }
            }
            break;
        case 0x1a60:
            if (owner == target) {
                if (Card_IsDestinyHero(Ov002_GetSlotCardId(target, targetSlot))) {
                    attackChange = 800;
                }
            }
            if (owner != target) {
                if (Card_IsDestinyHero(Ov002_GetSlotCardId(side, slot))) {
                    attackChange = 800;
                }
            }
            break;
        case D_CHAIN:
            attackChange = 500;
            break;
        }
        if (direct) {
            int count = 0;
            for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
                count += Ov002_CanAttack(side, i, 1);
            }
            if (count > 1) {
                switch (effect->id) {
                case GRACEFUL_DICE:
                    return side == effect->player;
                case SKULL_DICE:
                    return target == effect->player;
                }
            }
            if (owner == side && attackChange != 0) {
                int a = Ov002_GetSlotAttack(side, slot);
                if (attackChange + a >= DUEL.players[(1 - owner) & 1].lifePoints) {
                    return 1;
                }
            }
        } else {
            if (side != target && (attackChange | defenceChange)) {
                if (owner == target) {
                    int state = DUEL.players[owner & 1].slots[targetSlot].battlePosition;
                    int a = Ov002_GetSlotAttack((1 - owner), slot);
                    int b;
                    int change;
                    if (state) {
                        b = Ov002_GetSlotDefense(owner, targetSlot);
                    } else {
                        b = Ov002_GetSlotAttack(owner, targetSlot);
                    }
                    if (state) {
                        change = positive(-attackChange) + positive(defenceChange);
                    } else {
                        change = positive(-attackChange) + positive(attackChange);
                    }
                    int total = b + change;
                    if (a <= total) {
                        int damage = total - a;
                        if (a > b) {
                            return 1;
                        }
                        switch (Ov002_GetSlotCardId(owner, targetSlot)) {
                        case STONE_STATUE_OF_THE_AZTECS:
                            return 1;
                        }
                        if (damage >= DUEL.players[(1 - owner) & 1].lifePoints) {
                            return 1;
                        }
                    }
                } else {
                    int state = DUEL.players[(1 - owner) & 1].slots[targetSlot].battlePosition;
                    int a = Ov002_GetSlotAttack(owner, slot);
                    int b;
                    int change;
                    if (state) {
                        b = Ov002_GetSlotDefense((1 - owner), targetSlot);
                    } else {
                        b = Ov002_GetSlotAttack((1 - owner), targetSlot);
                    }
                    if (state) {
                        change = positive(attackChange) + positive(-defenceChange);
                    } else {
                        change = positive(attackChange) + positive(-attackChange);
                    }
                    if (a <= b && a + change > b) {
                        return 1;
                    }
                    if (!state) {
                        int life = DUEL.players[(1 - owner) & 1].lifePoints;
                        if (a - b < life && a + change - b >= life) {
                            return 1;
                        }
                    }
                }
                return 0;
            }
        }
    }
    return 0;
}
