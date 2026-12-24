#include "../game/ov002_duel.h"

extern int Card_IsHarpie(int);
extern int Ov002_CountInDeck(int,int);
extern int Ov002_CountActiveCardsOf(int,int,int);
extern int Ov002_CountActiveCards(int);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_CountFaceUpSlotMatches(int,int);
extern int Ov002_CountSlotMatches(int,int);
extern int Ov002_CountMonsters(int);
extern int Ov002_CountFaceUpMonstersWhere(int,int (*)(int));
extern int Ov002_CountMonstersWithFilters(int,int,int);
extern int Ov002_CountMonstersByFaceAndPosition(int,unsigned short,unsigned short);
extern int Ov002_CountSpellsAndTrapsWithFilters(int,int,int,int);
extern int Ov002_CountSetSpellTraps(int);
extern int Ov002_CountInGraveByType(int,int);
extern int Ov002_IsFieldSpell(int);
extern int Ov002_IsEquipCardAt(int,int,int);
extern int Ov002_CountInGrave(int,int);
extern int Ov002_CountInHand(int,int);
extern int Ov002_CountListableCards(int,int,int);
extern int func_ov002_02254fd0(int);
extern int func_ov002_02280870(int);
extern int func_ov002_02281810(int,int);
extern int func_ov002_02281884(int player, int id);

int func_ov002_0227c588(int player, int level, int id) {
    switch (id) {
    case 0xfb7: case 0xfb8: case 0xfb9: case 0xfba: case 0xfbb:
        return func_ov002_02281810(player,0x1645) == 0;
    case 0x1386: case 0x1387: case 0x1388: case 0x16ec: case 0x1725:
    case 0x1729: case 0x1985: case 0x1986: case 0x1b2e: case 0x1b2f:
        return 1;
    }
    if (level > 0) {
        switch(id) {
        case 0x10f6: case 0x10f7:
        case 0x1102: case 0x1246: case 0x1281: case 0x12be: case 0x12ea:
        case 0x12ec: case 0x12fc: case 0x12fe: case 0x12ff: case 0x1317:
        case 0x131b: case 0x1322: case 0x1468: case 0x14f0:
            return 1;
        case 0x1331:
            if (func_ov002_02280870(player) > 0) return 1;
            break;
        case 0xfd6: case 0x11e4:
            if (level == 1) return 1;
            break;
        case 0x179a:
            if (data_ov002_022cf08c.phase == 5) return 1;
            break;
        case 0x1906:
            if (Ov002_CountInDeck(player,id) == 0 && Ov002_CountSlotMatches(player,0x1907) != 0) return 1;
            break;
        case 0x1497: case 0x1498: case 0x1499: case 0x149a:
            if (Ov002_CountInDeck(player,id) == 0 && Ov002_CountInHand(player,id) <= 1) return 1;
            break;
        }
    }
    if (level > 1) {
        switch(id) {
        case 0xfe0: return func_ov002_02281884(player,0x12c5) == 0;
        case 0x12bb: case 0x157b: return Ov002_CountMonstersWithFilters(1-player,1,0) == 0;
        case 0x11ed: {
            int result = 0; int other = 1-player;
            if (Ov002_CountActiveCardsOf(other,0x1102,-1) == 0) {
                int count = Ov002_CountInHand(other,0x1102);
                if (count + Ov002_CountInGrave(other,0x1102) > 0) result = 1;
            }
            return result;
        }
        case 0xfce: {
            int result = 0; int other = 1-player;
            if (Ov002_CountActiveCardsOf(other,0x10ef,-1) == 0) {
                int count = Ov002_CountInHand(other,0x10ef);
                if (count + Ov002_CountInGrave(other,0x10ef) > 0) result = 1;
            }
            return result;
        }
        case 0x1152: return Ov002_CountInGraveByType(player,0x16) == 0;
        case 0x100c: return Ov002_CountInGraveByType(player,0x17) == 0;
        case 0x1086: case 0x10b0: case 0x11f0: return Ov002_CountSetSpellTraps(1-player) == 0;
        case 0x12a8: case 0x13cd: case 0x1709: case 0x1706:
            if (Ov002_IsFieldSpell(0x10f4) == 0) {
                int count = Ov002_CountInHand(player,0x10f4);
                if (count + Ov002_CountInGrave(player,0x10f4) > 0) return 1;
            }
            return 0;
        case 0x1129: case 0x1133: case 0x1134: case 0x114c: case 0x118e: case 0x1221:
            return Ov002_CountActiveCards(0x140e) == 0;
        case 0xfb6: return func_ov002_02280870(player) > 0;
        case 0x147a: return Ov002_CountFaceUpCardsOf(player,0x146f) == 0;
        case 0x14cb: case 0x174d: return Ov002_CountMonsters(1-player) == 0;
        case 0x1505: return Ov002_CountMonsters(1-player) == 1;
        case 0x158b: return Ov002_CountSlotMatches(player,id) > 0;
        case 0x185f: {
            int result = 0; int other = 1-player;
            if (!Ov002_CountMonstersByFaceAndPosition(other,result,1)) { if (!Ov002_CountSpellsAndTrapsWithFilters(other,result,1,1)) result = 1; }
            return result;
        }
        case 0x179a: return Ov002_CountInGrave(player,0x179a) > 0;
        case 0x185d: return Ov002_CountMonsters(player) == 0;
        case 0x118a: return func_ov002_02281884(player,0x142a) == 0;
        case 0x1298: {
            int i; int other = 1-player; Ov002Slot *p = &data_ov002_022cf08c.players[other & 1].slots[5];
            for (i=5;i<10;i++,p++) {
                if (Ov002_IsEquipCardAt(other,i,p->card.id) != 0) return 0;
            }
            p = &data_ov002_022cf08c.players[player & 1].slots[5];
            for (i=5;i<10;i++,p++) {
                if (Ov002_IsEquipCardAt(player,i,p->card.id) != 0) return 1;
            }
            break;
        }
        case 0x13a4:
            if (func_ov002_02254fd0(player) != 0) return 1;
            break;
        case 0x1807:
            if (Ov002_CountSlotMatches(player,0x1807) != 0 && (Ov002_CountInHand(player,0x180b) != 0 || Ov002_CountInHand(player,0x180c) != 0)) return 1;
            break;
        case 0x1918: return Ov002_CountInGrave(player,0x1919) == 0;
        case 0x1526:
            if (Ov002_CountMonstersWithFilters(1-player,1,0) < 2 && func_ov002_02280870(player) > 0) return 1;
            return 0;
        case 0x18f7: return Ov002_CountInGrave(player,0x12e5) == 0;
        case 0x1914:
            if (Ov002_CountFaceUpSlotMatches(0,0x1784) == 0 && Ov002_CountFaceUpSlotMatches(1,0x1784) == 0) return 1;
            return 0;
        case 0x18f6: return Ov002_CountMonsters(player) > 0;
        case 0x19bc:
            if (Ov002_CountInHand(player,0x18f6) == 0 && Ov002_CountSlotMatches(player,0x18f6) == 0 && func_ov002_02281884(player,0x19b5) == 0 && Ov002_CountSlotMatches(player,0x1870) == 0) return 1;
            return 0;
        case 0x1a1e: return Ov002_CountFaceUpMonstersWhere(player,Card_IsHarpie) == 0;
        case 0x1aae: case 0x1aaf: case 0x1ab0:
            if (Ov002_CountInHand(player,id) <= 1 && Ov002_CountListableCards(player,id,0) == 0) return 1;
            break;
        }
    }
    return 0;
}
