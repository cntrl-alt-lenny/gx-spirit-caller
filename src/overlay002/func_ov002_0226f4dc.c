#include "game/ov002_duel.h"

extern int data_ov002_022cd73c[];

extern int Card_IsMonster(int x);
extern s32 Ov002_FindInDeck(s32 side, s32 id);
extern s32 Ov002_FindInHand(u32 a, u32 b);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_CountFaceUpCards(int arg0);
extern int Ov002_CountFaceUpSlotMatches(int self, int arg2);
extern int Ov002_HasFaceUpToonWorld(int arg);
extern int Ov002_CountMonsters(int arg0);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CountTributableMonstersExcept(int self, int excludeKey);
extern int Ov002_IsCardProhibited(int a, int b);
extern int func_ov002_021c38c4(int side, int index);
extern int func_ov002_021c9be8(int arg0, int arg1);
extern int Ov002_CanSpecialSummon(int a);
extern int func_ov002_021ca3f0(int arg0, int arg1);
extern int func_ov002_0226d6f4(int arg0, int arg1);
extern int func_ov002_0226d784(int a, int b);
extern int func_ov002_0226d864(int a, int b);
extern int func_ov002_0226d95c(int player, int arg1);
extern int func_ov002_0226d9e4(int player, int id);
extern int func_ov002_0226daec(int player, int arg1);
extern int func_ov002_0226db7c(void *arg0, int arg1);
extern int func_ov002_0226dbb0(int player);
extern int func_ov002_0226dd10(int player);
extern int func_ov002_0226de80(int arg0);
extern int func_ov002_0226df10(int player, int arg1);
extern int func_ov002_0226df90(int arg0);
extern int func_ov002_0226e038(int player);
extern int func_ov002_0226e0ec(int player, int id);
extern int func_ov002_0226e580(int player, int card);
extern int func_ov002_0226e6e0(int player, int card);
extern int func_ov002_0226ead0(int player, int arg1);
int func_ov002_0226f4dc(int player, int index) {
    int card = data_ov002_022cf16c.records[index].id;
    int flags = 0;
    if (card == 0) return flags;
    if (Card_IsMonster(card) == 0) return flags;
    if (Ov002_IsCardProhibited(card, -1) != 0) {
        if (player == data_ov002_022cd73c[1]) data_ov002_022cf16c.unk1d80 = 0x10;
        return 0;
    }
    if (Ov002_CanSpecialSummon(player) == 0) {
        if (player == data_ov002_022cd73c[1]) data_ov002_022cf16c.unk1d80 = 0x11;
        return 0;
    }
    if (func_ov002_021ca3f0(player, card) == 0) return flags;
    switch (card) {
    case 0x112e:
    case 0x128c:
    case 0x15b1:
    case 0x15b4:
    case 0x15f9:
    case 0x15fa:
    case 0x1953:
    case 0x1954:
    case 0x1a6d:
    case 0x1a6e:
    case 0x1a6f:
    case 0x1b4c:
    case 0x1b4d:
    case 0x1b4e:
        if (data_ov002_022cf16c.phase != 2 && data_ov002_022cf16c.phase != 4) return 0;
        if (data_ov002_022cf16c.turnPlayer != player) return 0;
        break;
    case 0x196b:
    case 0x196c:
    case 0x196d:
    case 0x196e:
        if (Ov002_FindInHand(player, index) < 0) {
            if (data_ov002_022cf16c.phase != 2 && data_ov002_022cf16c.phase != 4) return 0;
            if (data_ov002_022cf16c.turnPlayer != player) return 0;
            break;
        }
    default:
        if (func_ov002_021c9be8(player, card) == 0) {
            if (player == data_ov002_022cd73c[1]) data_ov002_022cf16c.unk1d80 = 0x17;
            return 0;
        }
        break;
    }
    switch (card) {
    case 0x1488:
        if (Ov002_CountFreeMonsterZones(player)) flags |= 4;
        break;
    case 0x1299:
        if (Ov002_CountFreeMonsterZones(player) && Ov002_CountMonsters(player) + 1 < Ov002_CountMonsters(1 - player)) flags |= 4;
        break;
    case 0x164c:
        if (Ov002_CountFreeMonsterZones(player) && data_ov002_022cf16c.players[player & 1].handCount <= 1 && Ov002_CountFaceUpCardsOf(player, 0x165e)) flags |= 4;
        break;
    case 0x17c7:
    case 0x17c8:
        if (Ov002_CountFreeMonsterZones(player) && Ov002_CountFaceUpCards(0x17bf) && data_ov002_022cf16c.players[player & 1].lifePoints > Ov002_CountActiveCards(0x132c) * 500 + 500) flags |= 4;
        break;
    case 0x1806:
        if (Ov002_CountFreeMonsterZones(player) && data_ov002_022cf16c.players[player & 1].handCount > 1) flags |= 4;
        break;
    case 0x18f6:
        if (Ov002_CountFreeMonsterZones(player) && Ov002_CountMonsters(player) == 0 && Ov002_CountMonsters(1-player) != 0) flags |= 4;
        break;
    case 0x18f9:
        if (Ov002_CountFreeMonsterZones(player) && data_ov002_022cf16c.players[player & 1].handCount == 1) flags |= 4;
        break;
    case 0x196b:
    case 0x196c:
    case 0x196d:
    case 0x196e:
        if (func_ov002_0226df10(player, card)) flags |= 4;
        break;
    case 0x19aa:
        if (Ov002_CountFreeMonsterZones(player) && Ov002_CountFaceUpSlotMatches(player, card)) flags |= 4;
        break;
    case 0x1a92:
        if (func_ov002_0226e038(player)) flags |= 4;
        break;
    case 0xfde:
    case 0xfdf:
    case 0xfe9:
        if (func_ov002_0226d6f4(player, card)) flags |= 4;
        break;
    case 0x112e:
    case 0x128c:
        if (Ov002_FindInDeck(player, index) >= 0 && func_ov002_0226d784(player, card)) flags |= 4;
        break;
    case 0x111c:
        if (func_ov002_0226dbb0(player)) flags |= 4;
        break;
    case 0x138a:
        if (func_ov002_0226dd10(player)) flags |= 4;
        break;
    case 0x1466:
    case 0x1483:
    case 0x1484:
    case 0x1485:
    case 0x1486:
    case 0x1487:
    case 0x16c5:
    case 0x16c6:
    case 0x16c7:
    case 0x16c8:
    case 0x18b4:
    case 0x19ca:
        if (func_ov002_0226e580(player, (unsigned short)card)) flags |= 4;
        break;
    case 0x16c9:
    case 0x16cb:
    case 0x16e4:
        if (func_ov002_0226e6e0(player, card)) flags |= 4;
        break;
    case 0x13e9:
        if (func_ov002_0226de80(player)) flags |= 4;
        break;
    case 0x14fc:
        if (Ov002_CountFreeMonsterZones(player) && Ov002_CountFaceUpCardsOf(player, 0x1414)) flags |= 4;
        break;
    case 0x1578:
        if (func_ov002_0226df90(player)) flags |= 4;
        break;
    case 0x19a3:
    case 0x19a4:
    case 0x19c8:
        if (func_ov002_0226d9e4(player, card)) flags |= 4;
        break;
    case 0x19a6:
        if (func_ov002_0226db7c(player, card)) flags |= 4;
        break;
    case 0x1758:
    case 0x176c:
    case 0x17c2:
    case 0x1894:
    case 0x18b9:
    case 0x18e8:
    case 0x1982:
    case 0x198c:
    case 0x19f0:
    case 0x19f7:
    case 0x19f8:
        if (func_ov002_0226d784(player, card)) flags |= 4;
        break;
    case 0x17c6:
    case 0x19a5:
        if (func_ov002_0226d864(player, card)) flags |= 4;
        break;
    case 0x1a65:
        if (func_ov002_0226d95c(player, card)) flags |= 4;
        break;
    case 0x1895:
        if (func_ov002_0226daec(player, card)) flags |= 4;
        break;
    case 0x15b1:
    case 0x15b4:
    case 0x15f9:
    case 0x15fa:
    case 0x1953:
    case 0x1954:
    case 0x1a6d:
    case 0x1a6e:
    case 0x1a6f:
    case 0x1b4c:
    case 0x1b4d:
    case 0x1b4e:
        if (func_ov002_0226e0ec(player, card)) flags |= 4;
        break;
    case 0x127d:
    case 0x127e:
    case 0x127f:
    case 0x12a5:
    case 0x154a:
        if (Ov002_HasFaceUpToonWorld(player) == 0) return 0;
        switch (func_ov002_021c38c4(player, index)) {
        case 0: case 1: case 2: case 3: case 4:
            if (Ov002_CountFreeMonsterZones(player) == 0) {
                if (player == data_ov002_022cd73c[1]) data_ov002_022cf16c.unk1d80 = 0xb;
            } else flags |= 4;
            break;
        case 5: case 6:
            if (Ov002_CountTributableMonstersExcept(player, -1) < 1) {
                if (player == data_ov002_022cd73c[1]) data_ov002_022cf16c.unk1d80 = 0;
            } else if (func_ov002_0226ead0(player, 1) == 0) {
                if (player == data_ov002_022cd73c[1]) data_ov002_022cf16c.unk1d80 = 0xb;
            } else flags |= 4;
            break;
        default:
            if (Ov002_CountTributableMonstersExcept(player, -1) < 2) {
                if (player == data_ov002_022cd73c[1]) data_ov002_022cf16c.unk1d80 = 0;
            } else if (func_ov002_0226ead0(player, 1) == 0) {
                if (player == data_ov002_022cd73c[1]) data_ov002_022cf16c.unk1d80 = 0xb;
            } else flags |= 4;
            break;
        }
        break;
    }
    return flags;
}
