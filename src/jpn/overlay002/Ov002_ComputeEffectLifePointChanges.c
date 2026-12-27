#include "../game/ov002_duel.h"

struct Self {
    u16 id;
    u16 side:1, slot:5, kind:6, phase:2, flip:1, pad:1;
    u16 p4, p6, a8, a10, a12, p14;
    u32 p16;
    union {
        u32 raw;
        struct { unsigned index:9, flag9:1, pad10:8, flag18:1, rest:13; } bits;
    } extra;
};
extern char gOv002_Battle[], data_ov002_022ce1a8[];

extern unsigned int Card_GetLevel(int id);
extern int Card_GetAttack(int id), Card_GetDefence(int id), Card_IsMonster(int id),
        Card_IsToken(int id), Card_IsElementalHero(int id);
/* The callback receives an id in r0; its C definition ignores that argument. */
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

void Ov002_ComputeEffectLifePointChanges(struct Self *self, int *out) {
    int side = self->side ^ self->flip;
    int target = self->a8 & 1;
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
    case 0x104c:
    case 0x142c:
    case 0x1b02:
        out[side] = 500;
        break;
    case 0x12a2:
    case 0x1450:
    case 0x1451:
    case 0x1455:
    case 0x1467:
    case 0x17a4:
        out[side] = 1000;
        break;
    case 0x14f3:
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
    case 0x16da:
        out[side] = self->extra.raw * 500;
        break;
    case 0x1a14:
        out[side] = Ov002_CountFaceUpMonstersWhere(side, Card_IsElementalHero) * 1000;
        break;
    case 0x1370:
        v = Ov002_GetEquippedSlot(self->side, self->slot);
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
    case 0x14e6:
        out[side] = self->a8 * 1000;
        break;
    case 0x15e7:
        switch (self->a12){case 1:out[side] = 1200;
        break;
        case 2:out[1 - side] = -800;
        break;
        }break;
    case 0x16a0:
        if (!Card_IsToken(self->a10)&&Card_IsMonster(self->a10)) out[side] = Card_GetAttack(self->a10);
        break;
    case 0x14ed:
    case 0x1506:
        out[side] = (u16)self->extra.raw;
        break;
    case 0x1aa2:
        out[side] = self->a8 * 400;
        break;
    case 0x1101:
        out[1 - side] = -1000;
        out[side] = -500;
        break;
    case 0xfff:
    case 0x1855:
    case 0x18da:
    case 0x1929:
    case 0x1af7:
        out[1 - side] = -self->a8;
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
    case 0x1574:
    case 0x18b6:
    case 0x1a51:
    case 0x1ab0:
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
    case 0x14b2:
    case 0x1520:
    case 0x1525:
    case 0x1565:
    case 0x1586:
    case 0x1756:
    case 0x1762:
    case 0x17e1:
    case 0x187b:
    case 0x18b7:
    case 0x1a69:
    case 0x1ae0:
    case 0x1b03:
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
    case 0x16fa:
    case 0x19a4:
    case 0x19f0:
    case 0x1aa0:
        out[1 - side] = -1000;
        break;
    case 0x144b:
        out[1 - side] = -1200;
        break;
    case 0x190a:
        out[1 - side] = -1500;
        break;
    case 0x1b7f:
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
    case 0x13f0:
    case 0x13f3:
        {
            unsigned char player = Ov002_GetEquippedSlot(self->side, self->slot);
            out[player] = -500;
        }
        break;
    case 0x11cf:
        out[side] = -300;
        break;
    case 0x1578:
        out[side] = -1000;
        break;
    case 0x118a:
        out[side] = -2000;
        break;
    case 0x169a:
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
        out[target] = data_ov002_022cf08c.players[target & 1].handCount * -200;
        break;
    case 0x161d:
        side = 1 - side;
        out[side] = data_ov002_022cf08c.players[side & 1].handCount * -400;
        break;
    case 0x1421:
        if (self->a8) out[1 - side] = -500;
        break;
    case 0x159b:
        out[1 - side] = self->a8 * -300;
        break;
    case 0x15ee:
        out[1 - side] = self->a10 * -1000;
        break;
    case 0x15f4:
        side = 1 - side;
        out[side] = (data_ov002_022cf08c.players[side & 1].handCount + Ov002_CountFieldCardsIncludingBattle(side)) * -200;
        break;
    case 0x129a:
        out[1 - side] = -Ov002_GetSlotAttack(*(int *)gOv002_Battle, *(int *)(gOv002_Battle+0x1c));
        break;
    case 0x1190:
        if (self->a12) out[1 - side] = -1000;
        break;
    case 0x144e:
    case 0x144f:
        if (self->a12) out[1 - side] = -800;
        break;
    case 0x1641:
    case 0x18c8:
    case 0x18d1:
    case 0x193b:
    case 0x1943:
    case 0x19d3:
        out[1 - side] = -Card_GetAttack(data_ov002_022cf08c.records[self->extra.bits.index].id);
        break;
    case 0x170b:
    case 0x1987:
    case 0x19e0:
        out[side] = Card_GetAttack(data_ov002_022cf08c.records[self->extra.bits.index].id);
        break;
    case 0x1a23:
        out[side] = Card_GetDefence(data_ov002_022cf08c.records[self->extra.bits.index].id);
        break;
    case 0x17c7:
        out[1 - side] = -Card_GetAttack(data_ov002_022cf08c.records[self->extra.bits.index].id)/2;
        break;
    case 0x17c8:
        out[1 - side] = -Card_GetDefence(data_ov002_022cf08c.records[self->extra.bits.index].id)/2;
        break;
    case 0x18d0:
        out[1 - side] = -Card_GetDefence(data_ov002_022cf08c.records[self->extra.bits.index].id);
        break;
    case 0x174a:
    case 0x174b:
        out[1 - side] = Card_GetLevel(data_ov002_022cf08c.records[self->extra.bits.index].id) * -500;
        break;
    case 0x1792:
        out[side] = Card_GetLevel(data_ov002_022cf08c.records[self->extra.bits.index].id) * 300;
        break;
    case 0x16c5:
        out[1 - side] = -1500;
        break;
    case 0x16cc:
        out[1 - side] = -700;
        break;
    case 0x16dc:
        out[1 - side] = -3000;
        break;
    case 0x16fe:
        out[(u16)self->extra.raw] = (u16)(self->extra.raw>>16) * -400;
        break;
    case 0x1794:
        out[1 - side] = -2000;
        break;
    case 0x1804:
        out[target] = data_ov002_022cf08c.players[target & 1].graveCount * -100;
        break;
    case 0x188b:
        out[target] = data_ov002_022cf08c.players[target & 1].removedCount * -300;
        break;
    case 0x1761:
        out[1 - side] = -500;
        out[side] = 500;
        break;
    case 0x163f:
        out[side] = self->phase == 1?1000:-2000;
        break;
    case 0x173f:
        t = 1 - side;
        v = data_ov002_022cf08c.players[side & 1].lifePoints-data_ov002_022cf08c.players[t & 1].lifePoints;
        out[t] = -(v < 0 ? 0 : v);
        break;
    case 0x1767:
        out[1 - side] = Ov002_CountFaceUpMonstersOfAttribute(side, 1) * -600;
        break;
    case 0x1770:
        out[*(int *)gOv002_Battle] = -1000;
        break;
    case 0x174e:
    case 0x18d7:
        out[self->extra.bits.flag18] = -1000;
        break;
    case 0x1802:
        v = Ov002_SumSlotEffectValues(self->side, self->slot, self->id);
        out[0] = (v & 255) * -500;
        out[1] = (((u16)v >> 8) & 255) * -500;
        break;
    case 0x1869:
        out[1 - side] = -1000;
        if (self->kind == 22) out[side] = -1000;
        break;
    case 0x1914:
        v = Card_GetAttack(self->id);
        out[self->extra.bits.flag9] = -v;
        break;
    case 0x1950:
        out[1 - side] = -800;
        out[side] = -800;
        break;
    case 0x192c:
        out[1 - side] = Ov002_CountInGraveByType(side, 22) * -200;
        break;
    case 0x194a:
        if (*(int *)(gOv002_Battle+0xa8) == side) out[1 - side]-=*(int *)(gOv002_Battle+0x9c);
        if (*(int *)(gOv002_Battle+0xbc) == side) out[1 - side]-=*(int *)(gOv002_Battle+0xb0);
        break;
    case 0x1984:
        out[1 - side] = Ov002_CountFaceUpMonstersOfType(side, 18) * -200;
        break;
    case 0x19cf:
        side = 1 - side;
        out[side] = data_ov002_022cf08c.players[side & 1].extraCount * -100;
        break;
    case 0x1a40:
        out[0] = Ov002_CountSpellsAndTraps(0) * 500-1000;
        out[0] = out[0] > 0 ? 0 : out[0];
        out[1] = Ov002_CountSpellsAndTraps(1) * 500-1000;
        out[1] = out[1] > 0 ? 0 : out[1];
        break;
    case 0x1a71:
        out[side] = data_ov002_022cf08c.players[(1 - side) & 1].handCount * 500;
        break;
    case 0x1aad:
        if (self->phase == 2) out[1 - side] = -1000;
        else if (self->kind == 5) out[side] = -800;
        else out[1 - side] = -300;
        break;
    case 0x1af8:
        out[1 - side] = (*(int *)(data_ov002_022ce1a8+0x484)+1) * -400;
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
        if (self->phase == 2) out[1 - side] = -2000;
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
    case 0x151b:
        out[side] = 4000;
        break;
    case 0x175a:
        out[side] = self->a12;
        break;
    case 0x17a5:
        out[side] = 700;
        break;
    }
}
