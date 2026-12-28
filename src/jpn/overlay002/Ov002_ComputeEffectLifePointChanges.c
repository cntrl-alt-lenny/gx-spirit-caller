#include "game/card_ids.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"

#include "../game/ov002_battle.h"

#include "../game/ov002_chain.h"

extern unsigned int Card_GetLevel(int id);
extern int Card_GetAttack(int id), Card_GetDefence(int id), Card_IsMonster(int id),
        Card_IsToken(int id), Card_IsElementalHero(int id);
extern int Card_IsNormalMonster(int id);
extern int Ov002_GetEquippedSlot(int player, int slot), Ov002_SumSlotEffectValues(int player,
        int slot, int effectId);
extern int Ov002_CountFaceUpMonstersOfType(int player, int attr);
extern int Ov002_CountFaceUpMonstersOfAttribute(int player, int attr);
extern int Ov002_CountFieldCardsIncludingBattle(int player), Ov002_CountMonsters(int),
        Ov002_CountSpellsAndTraps(int), Ov002_CountInGraveByType(int player, int),
        Ov002_GetSlotAttack(int, int);
extern int Ov002_CountFaceUpMonstersWhere(int player, int (*fn)(int)),
        Ov002_CountInGraveWhere(int self, int (*cb)(int));

void Ov002_ComputeEffectLifePointChanges(Ov002Effect *self, int *out) {
    int side = self->player ^ self->swapPlayer;
    int target = self->targets[0] & 1;
    int v, t;
    out[0] = out[1] = 0;
    switch (self->id) {
    case 0x10f8:
        out[target] = 200;
        break;
    case 0x10f9:
        out[target] = 500;
        break;
    case 0x10fa:
        out[target] = 600;
        break;
    case 0x10fb:
        out[target] = 800;
        break;
    case 0x10fc:
        out[target] = 1000;
        break;
    case MYSTERIOUS_PUPPETEER:
    case SPRING_OF_REBIRTH:
    case CHAIN_HEALING:
        out[side] = 500;
        break;
    case 0x12a2:
    case 0x1450:
    case 0x1451:
    case 0x1455:
    case 0x1467:
    case BLESSINGS_OF_THE_NILE:
        out[side] = 1000;
        break;
    case ZOLGA:
    case 0x1793:
        out[side] = 2000;
        break;
    case 0x137a:
        v = Ov002_CountMonsters(0);
        v += Ov002_CountMonsters(1);
        out[side] = v * 300;
        break;
    case 0x1757:
        out[side] = Ov002_CountMonsters(side) * 400;
        break;
    case 0x19cd:
        out[side] = Ov002_CountMonsters(side) * 800;
        break;
    case SOUL_ABSORPTION:
        out[side] = self->value * 500;
        break;
    case 0x1a14:
        out[side] = Ov002_CountFaceUpMonstersWhere(side, Card_IsElementalHero) * 1000;
        break;
    case 0x1370:
        v = Ov002_GetEquippedSlot(self->player, self->slot);
        if (v == 0xffff) break;
        out[side] = (Ov002_GetSlotAttack(v & 255, ((u16)v >> 8) & 255)+1)>>1;
        break;
    case 0x1877:
        out[1 - side] = 500;
        break;
    case 0x1322:
    case 0x137b:
    case 0x16f5:
        out[1 - side] = 1000;
        break;
    case 0x141f:
        out[side] = 1000;
        out[1 - side] = 1000;
        break;
    case EMERGENCY_PROVISIONS:
        out[side] = self->targets[0] * 1000;
        break;
    case 0x15e7:
        switch (self->targets[2]){case 1:out[side] = 1200;
        break;
        case 2:out[1 - side] = -800;
        break;
        }break;
    case 0x16a0:
        if (!Card_IsToken(self->targets[1])&&Card_IsMonster(self->targets[1])) out[side] = Card_GetAttack(self->targets[1]);
        break;
    case CESTUS_OF_DAGLA:
    case 0x1506:
        out[side] = (u16)self->value;
        break;
    case 0x1aa2:
        out[side] = self->targets[0] * 400;
        break;
    case 0x1101:
        out[1 - side] = -1000;
        out[side] = -500;
        break;
    case 0xfff:
    case 0x1855:
    case 0x18da:
    case 0x1929:
    case LINEAR_ACCELERATOR_CANNON:
        out[1 - side] = -self->targets[0];
        break;
    case 0x10b0:
        side = 1 - side;
        out[side] = Ov002_CountSpellsAndTraps(side) * -500;
        break;
    case 0x191d:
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
    case 0x1627:
        out[1 - side] = -400;
        break;
    case 0x10dd:
    case 0x11a6:
    case 0x1355:
    case 0x13a8:
    case 0x1435:
    case NIGHTMARE_WHEEL:
    case 0x1520:
    case 0x1525:
    case 0x1565:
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
    case 0x1637:
    case 0x1aba:
        out[1 - side] = -600;
        break;
    case 0x158c:
        out[1 - side] = -700;
        break;
    case 0x14e0:
    case 0x1702:
    case 0x179b:
        out[1 - side] = -800;
        break;
    case 0x11bc:
    case 0x1460:
    case STEALTH_BIRD:
    case HAMON_LORD_OF_STRIKING_THUNDER:
    case 0x19f0:
    case SUPER_CONDUCTOR_TYRANNO:
        out[1 - side] = -1000;
        break;
    case 0x144b:
        out[1 - side] = -1200;
        break;
    case 0x190a:
        out[1 - side] = -1500;
        break;
    case MASKED_CHOPPER:
        out[1 - side] = -2000;
        break;
    case 0x10fd:
        out[target] = -200;
        break;
    case 0x10fe:
        out[target] = -500;
        break;
    case 0x10ff:
        out[target] = -600;
        break;
    case 0x1100:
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
    case 0x118a:
        out[side] = -2000;
        break;
    case FALLING_DOWN:
        out[side] = -800;
        break;
    case 0x11c9:
        out[1 - side] = 3000;
        break;
    case 0x12e9:
        out[target] = -300;
        break;
    case 0x1301:
        side = 1 - side;
        out[side] = Ov002_CountMonsters(side) * -500;
        break;
    case 0x1307:
        out[target] = gOv002_Duel.players[target & 1].handCount * -200;
        break;
    case 0x161d:
        side = 1 - side;
        out[side] = gOv002_Duel.players[side & 1].handCount * -400;
        break;
    case 0x1421:
        if (self->targets[0]) out[1 - side] = -500;
        break;
    case DARK_ROOM_OF_NIGHTMARE:
        out[1 - side] = self->targets[0] * -300;
        break;
    case WAVE_MOTION_CANNON:
        out[1 - side] = self->targets[1] * -1000;
        break;
    case 0x15f4:
        side = 1 - side;
        out[side] = (gOv002_Duel.players[side & 1].handCount + Ov002_CountFieldCardsIncludingBattle(side)) * -200;
        break;
    case REFLECT_BOUNDER:
        out[1 - side] = -Ov002_GetSlotAttack(BATTLE.player, BATTLE.slot);
        break;
    case 0x1190:
        if (self->targets[2]) out[1 - side] = -1000;
        break;
    case 0x144e:
    case 0x144f:
        if (self->targets[2]) out[1 - side] = -800;
        break;
    case SHINATO_KING_OF_A_HIGHER_PLANE:
    case ELEMENTAL_HERO_FLAME_WINGMAN:
    case 0x18d1:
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
    case 0x16cc:
        out[1 - side] = -700;
        break;
    case 0x16dc:
        out[1 - side] = -3000;
        break;
    case 0x16fe:
        out[(u16)self->value] = (u16)(self->value>>16) * -400;
        break;
    case 0x1794:
        out[1 - side] = -2000;
        break;
    case 0x1804:
        out[target] = gOv002_Duel.players[target & 1].graveCount * -100;
        break;
    case 0x188b:
        out[target] = gOv002_Duel.players[target & 1].removedCount * -300;
        break;
    case 0x1761:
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
    case 0x1767:
        out[1 - side] = Ov002_CountFaceUpMonstersOfAttribute(side, 1) * -600;
        break;
    case MARSHMALLON:
        out[BATTLE.player] = -1000;
        break;
    case 0x174e:
    case 0x18d7:
        out[self->valueBit18] = -1000;
        break;
    case 0x1802:
        v = Ov002_SumSlotEffectValues(self->player, self->slot, self->id);
        out[0] = (v & 255) * -500;
        out[1] = (((u16)v >> 8) & 255) * -500;
        break;
    case 0x1869:
        out[1 - side] = -1000;
        if (self->event == 22) out[side] = -1000;
        break;
    case 0x1914:
        v = Card_GetAttack(self->id);
        out[self->eventPlayer] = -v;
        break;
    case 0x1950:
        out[1 - side] = -800;
        out[side] = -800;
        break;
    case 0x192c:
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
        if (self->category == 2) out[1 - side] = -1000;
        else if (self->event == 5) out[side] = -800;
        else out[1 - side] = -300;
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
        if (self->category == 2) out[1 - side] = -2000;
        else out[1 - side] = -500;
        break;
    case 0x1b4f:
        out[1 - side] = Ov002_CountInGraveWhere(side, Card_IsNormalMonster) * -200;
        break;
    case 0x12e8:
        out[target] = 400;
        break;
    case 0x1454:
        out[side] = 800;
        break;
    case 0x1459:
        out[side] = 200;
        break;
    case NUTRIENT_Z:
        out[side] = 4000;
        break;
    case 0x175a:
        out[side] = self->targets[2];
        break;
    case 0x17a5:
        out[side] = 700;
        break;
    }
}
