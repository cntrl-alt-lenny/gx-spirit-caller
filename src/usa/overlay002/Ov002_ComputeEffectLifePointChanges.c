#include "game/ov002_decision_cards.h"
#include "game/ov002_effect_cards.h"
#include "game/card_ids.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"
#include "../game/card_text.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

#include "../game/ov002_battle.h"

#include "../game/ov002_chain.h"

extern unsigned int Card_GetLevel(int id);
extern int Card_GetAttack(int id);
extern int Card_GetDefence(int id);
extern int Card_IsToken(int id);
extern int Card_IsElementalHero(int id);
extern int Card_IsNormalMonster(int id);

void Ov002_ComputeEffectLifePointChanges(Ov002Effect *self, int *out) {
    int side = self->player ^ self->swapPlayer;
    int target = self->targets[0] & 1;
    int v, t;
    out[0] = out[1] = 0;
    switch (self->id) {
    case MOOYAN_CURRY:
        out[target] = 200;
        break;
    case RED_MEDICINE:
        out[target] = 500;
        break;
    case GOBLIN_S_SECRET_REMEDY:
        out[target] = 600;
        break;
    case SOUL_OF_THE_PURE:
        out[target] = 800;
        break;
    case DIAN_KETO_THE_CURE_MASTER:
        out[target] = 1000;
        break;
    case MYSTERIOUS_PUPPETEER:
    case SPRING_OF_REBIRTH:
    case CHAIN_HEALING:
        out[side] = 500;
        break;
    case SKULL_MARK_LADYBUG:
    case 0x1450:
    case DANCING_FAIRY:
    case 0x1455:
    case DARK_MAGICIAN_S_TOME_OF_BLACK_MAGIC:
    case BLESSINGS_OF_THE_NILE:
        out[side] = 1000;
        break;
    case ZOLGA:
    case 0x1793:
        out[side] = 2000;
        break;
    case GIFT_OF_THE_MYSTICAL_ELF:
        v = Ov002_CountMonsters(0);
        v += Ov002_CountMonsters(1);
        out[side] = v * 300;
        break;
    case WHITE_MAGICIAN_PIKERU:
        out[side] = Ov002_CountMonsters(side) * 400;
        break;
    case 0x19cd:
        out[side] = Ov002_CountMonsters(side) * 800;
        break;
    case SOUL_ABSORPTION:
        out[side] = self->value * 500;
        break;
    case ELEMENTAL_RECHARGE:
        out[side] = Ov002_CountFaceUpMonstersWhere(side, Card_IsElementalHero) * 1000;
        break;
    case 0x1370:
        v = Ov002_GetEquippedSlot(self->player, self->slot);
        if (v == 0xffff) {
            break;
        }
        out[side] = (Ov002_GetSlotAttack(v & 255, ((u16)v >> 8) & 255)+1)>>1;
        break;
    case 0x1877:
        out[1 - side] = 500;
        break;
    case SNATCH_STEAL:
    case THE_EYE_OF_TRUTH:
    case 0x16f5:
        out[1 - side] = 1000;
        break;
    case RAIN_OF_MERCY:
        out[side] = 1000;
        out[1 - side] = 1000;
        break;
    case EMERGENCY_PROVISIONS:
        out[side] = self->targets[0] * 1000;
        break;
    case POISON_OF_THE_OLD_MAN:
        switch (self->targets[2]){case 1:out[side] = 1200;
        break;
        case 2:out[1 - side] = -800;
        break;
        }break;
    case ALTAR_FOR_TRIBUTE:
        if (!Card_IsToken(self->targets[1])&&Card_IsMonster(self->targets[1])) {
            out[side] = Card_GetAttack(self->targets[1]);
        }
        break;
    case CESTUS_OF_DAGLA:
    case 0x1506:
        out[side] = (u16)self->value;
        break;
    case SURVIVAL_INSTINCT:
        out[side] = self->targets[0] * 400;
        break;
    case TREMENDOUS_FIRE:
        out[1 - side] = -1000;
        out[side] = -500;
        break;
    case CATAPULT_TURTLE:
    case 0x1855:
    case ROCK_BOMBARDMENT:
    case SPIRITUAL_FIRE_ART_KURENAI:
    case LINEAR_ACCELERATOR_CANNON:
        out[1 - side] = -self->targets[0];
        break;
    case PRINCESS_OF_TSURUGI:
        side = 1 - side;
        out[side] = Ov002_CountSpellsAndTraps(side) * -500;
        break;
    case EBON_MAGICIAN_CURRAN:
        side = 1 - side;
        out[side] = Ov002_CountMonsters(side) * -300;
        break;
    case 0x19ce:
        side = 1 - side;
        out[side] = Ov002_CountMonsters(side) * -600;
        break;
    case COFFIN_SELLER:
    case 0x18b6:
    case CYBER_SUMMON_BLASTER:
    case CYBERDARK_KEEL:
        out[1 - side] = -300;
        break;
    case MASS_DRIVER:
        out[1 - side] = -400;
        break;
    case BLACK_PENDANT:
    case CANNON_SOLDIER:
    case MINOR_GOBLIN_OFFICIAL:
    case WOODLAND_SPRITE:
    case 0x1435:
    case NIGHTMARE_WHEEL:
    case 0x1520:
    case 0x1525:
    case TOON_CANNON_SOLDIER:
    case 0x1586:
    case 0x1756:
    case BACKFIRE:
    case 0x17e1:
    case POISON_FANGS:
    case 0x18b7:
    case D_CHAIN:
    case BLAST_ASMODIAN:
    case CHAIN_DETONATION:
        out[1 - side] = -500;
        break;
    case BOWGANIAN:
    case ANCIENT_GEAR_TANK:
        out[1 - side] = -600;
        break;
    case 0x158c:
        out[1 - side] = -700;
        break;
    case DRAGONS_GUNFIRE:
    case 0x1702:
    case 0x179b:
        out[1 - side] = -800;
        break;
    case 0x11bc:
    case METEOR_OF_DESTRUCTION:
    case STEALTH_BIRD:
    case HAMON_LORD_OF_STRIKING_THUNDER:
    case 0x19f0:
    case SUPER_CONDUCTOR_TYRANNO:
        out[1 - side] = -1000;
        break;
    case AMAZON_ARCHER:
        out[1 - side] = -1200;
        break;
    case 0x190a:
        out[1 - side] = -1500;
        break;
    case MASKED_CHOPPER:
        out[1 - side] = -2000;
        break;
    case SPARKS:
        out[target] = -200;
        break;
    case HINOTAMA:
        out[target] = -500;
        break;
    case FINAL_FLAME:
        out[target] = -600;
        break;
    case OOKAZI:
        out[target] = -800;
        break;
    case MASK_OF_DISPEL:
    case MASK_OF_THE_ACCURSED:
        {
            unsigned char player = Ov002_GetEquippedSlot(self->player, self->slot);
            out[player] = -500;
        }
        break;
    case 0x11cf:
        out[side] = -300;
        break;
    case LAVA_GOLEM:
        out[side] = -1000;
        break;
    case AMEBA:
        out[side] = -2000;
        break;
    case FALLING_DOWN:
        out[side] = -800;
        break;
    case 0x11c9:
        out[1 - side] = 3000;
        break;
    case RAIMEI:
        out[target] = -300;
        break;
    case JUST_DESSERTS:
        side = 1 - side;
        out[side] = Ov002_CountMonsters(side) * -500;
        break;
    case RESTRUCTER_REVOLUTION:
        out[target] = gOv002_Duel.players[target & 1].handCount * -200;
        break;
    case DES_KOALA:
        side = 1 - side;
        out[side] = gOv002_Duel.players[side & 1].handCount * -400;
        break;
    case TYPE_ZERO_MAGIC_CRUSHER:
        if (self->targets[0]) {
            out[1 - side] = -500;
        }
        break;
    case DARK_ROOM_OF_NIGHTMARE:
        out[1 - side] = self->targets[0] * -300;
        break;
    case WAVE_MOTION_CANNON:
        out[1 - side] = self->targets[1] * -1000;
        break;
    case SECRET_BARREL:
        side = 1 - side;
        out[side] = (gOv002_Duel.players[side & 1].handCount + Ov002_CountFieldCardsIncludingBattle(side)) * -200;
        break;
    case REFLECT_BOUNDER:
        out[1 - side] = -Ov002_GetSlotAttack(BATTLE.player, BATTLE.slot);
        break;
    case 0x1190:
        if (self->targets[2]) {
            out[1 - side] = -1000;
        }
        break;
    case 0x144e:
    case 0x144f:
        if (self->targets[2]) {
            out[1 - side] = -800;
        }
        break;
    case SHINATO_KING_OF_A_HIGHER_PLANE:
    case ELEMENTAL_HERO_FLAME_WINGMAN:
    case NITRO_UNIT:
    case 0x193b:
    case ELEMENTAL_HERO_SHINING_FLARE_WINGMAN:
    case 0x19d3:
        out[1 - side] = -Card_GetAttack(gOv002_Duel.records[self->eventCopy].id);
        break;
    case 0x170b:
    case ELEMENTAL_HERO_STEAM_HEALER:
    case OPTION_HUNTER:
        out[side] = Card_GetAttack(gOv002_Duel.records[self->eventCopy].id);
        break;
    case 0x1a23:
        out[side] = Card_GetDefence(gOv002_Duel.records[self->eventCopy].id);
        break;
    case 0x17c7:
        out[1 - side] = -Card_GetAttack(gOv002_Duel.records[self->eventCopy].id)/2;
        break;
    case 0x17c8:
        out[1 - side] = -Card_GetDefence(gOv002_Duel.records[self->eventCopy].id)/2;
        break;
    case 0x18d0:
        out[1 - side] = -Card_GetDefence(gOv002_Duel.records[self->eventCopy].id);
        break;
    case 0x174a:
    case 0x174b:
        out[1 - side] = Card_GetLevel(gOv002_Duel.records[self->eventCopy].id) * -500;
        break;
    case 0x1792:
        out[side] = Card_GetLevel(gOv002_Duel.records[self->eventCopy].id) * 300;
        break;
    case INFERNO:
        out[1 - side] = -1500;
        break;
    case FUHMA_SHURIKEN:
        out[1 - side] = -700;
        break;
    case BLASTING_THE_RUINS:
        out[1 - side] = -3000;
        break;
    case 0x16fe:
        out[(u16)self->value] = (u16)(self->value>>16) * -400;
        break;
    case 0x1794:
        out[1 - side] = -2000;
        break;
    case CEMETARY_BOMB:
        out[target] = gOv002_Duel.players[target & 1].graveCount * -100;
        break;
    case D_D_DYNAMITE:
        out[target] = gOv002_Duel.players[target & 1].removedCount * -300;
        break;
    case GOBLIN_THIEF:
        out[1 - side] = -500;
        out[side] = 500;
        break;
    case GRANADORA:
        out[side] = self->category == 1?1000:-2000;
        break;
    case 0x173f:
        t = 1 - side;
        v = gOv002_Duel.players[side & 1].lifePoints-gOv002_Duel.players[t & 1].lifePoints;
        out[t] = -(v < 0 ? 0 : v);
        break;
    case SOLAR_RAY:
        out[1 - side] = Ov002_CountFaceUpMonstersOfAttribute(side, 1) * -600;
        break;
    case MARSHMALLON:
        out[BATTLE.player] = -1000;
        break;
    case 0x174e:
    case KOZAKY_S_SELF_DESTRUCT_BUTTON:
        out[self->valueBit18] = -1000;
        break;
    case GREED:
        v = Ov002_SumSlotEffectValues(self->player, self->slot, self->id);
        out[0] = (v & 255) * -500;
        out[1] = (((u16)v >> 8) & 255) * -500;
        break;
    case 0x1869:
        out[1 - side] = -1000;
        if (self->event == 22) {
            out[side] = -1000;
        }
        break;
    case 0x1914:
        v = Card_GetAttack(self->id);
        out[self->eventPlayer] = -v;
        break;
    case OXYGEDDON:
        out[1 - side] = -800;
        out[side] = -800;
        break;
    case MAGICAL_EXPLOSION:
        out[1 - side] = Ov002_CountInGraveByType(side, 22) * -200;
        break;
    case 0x194a:
        if (BATTLE.damage[0].target == side) {
            out[1 - side] -= BATTLE.damage[0].amount;
        }
        if (BATTLE.damage[1].target == side) {
            out[1 - side] -= BATTLE.damage[1].amount;
        }
        break;
    case MAGICAL_BLAST:
        out[1 - side] = Ov002_CountFaceUpMonstersOfType(side, 18) * -200;
        break;
    case 0x19cf:
        side = 1 - side;
        out[side] = gOv002_Duel.players[side & 1].extraCount * -100;
        break;
    case 0x1a40:
        out[0] = Ov002_CountSpellsAndTraps(0) * 500-1000;
        out[0] = out[0] > 0 ? 0 : out[0];
        out[1] = Ov002_CountSpellsAndTraps(1) * 500-1000;
        out[1] = out[1] > 0 ? 0 : out[1];
        break;
    case 0x1a71:
        out[side] = gOv002_Duel.players[(1 - side) & 1].handCount * 500;
        break;
    case 0x1aad:
        if (self->category == 2) {
            out[1 - side] = -1000;
        } else if (self->event == 5) {
            out[side] = -800;
        } else {
            out[1 - side] = -300;
        }
        break;
    case CHAIN_STRIKE:
        out[1 - side] = (EFFECTS.current + 1) * -400;
        break;
    case 0x1b18:
        out[1] = 800;
        out[0] = 800;
        break;
    case 0x1b19:
        out[1] = -500;
        out[0] = -500;
        break;
    case 0x1b2d:
        if (self->category == 2) {
            out[1 - side] = -2000;
        } else {
            out[1 - side] = -500;
        }
        break;
    case 0x1b4f:
        out[1 - side] = Ov002_CountInGraveWhere(side, Card_IsNormalMonster) * -200;
        break;
    case BLUE_MEDICINE:
        out[target] = 400;
        break;
    case 0x1454:
        out[side] = 800;
        break;
    case MARIE_THE_FALLEN_ONE:
        out[side] = 200;
        break;
    case NUTRIENT_Z:
        out[side] = 4000;
        break;
    case MYSTIK_WOK:
        out[side] = self->targets[2];
        break;
    case CARD_7:
        out[side] = 700;
        break;
    }
}
