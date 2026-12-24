#include "../game/ov002_duel.h"

extern int data_ov002_022cd65c[];

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Card_IsMonster(int x);
extern int Card_IsSpecialSummonOnly(int a);
extern int func_0203141c(int x);
extern int func_0203176c(int x);
extern int Ov002_SlotHasEffect(int arg0,int arg1,int arg2);
extern int Ov002_IsSpellTrapSetBlocked(int arg0);
extern int Ov002_HasSpellZoneForCard(int player,int arg1);
extern int Ov002_IsCardProhibited(int a,int b);
extern int func_ov002_021c9b08(int arg0,int arg1);
extern int func_ov002_021c9b68(int arg0);
extern int func_ov002_021fd65c(int a,int b,int c);
extern int func_ov002_0226ea58(int a,int b);
extern int func_ov002_0226f3ec(int a,int b);
int func_ov002_022585a8(int card,int player,int slot)
{
    Ov002CardWord *entry = &data_ov002_022cf08c.players[player & 1].hand[slot];
    int result;
    int index = entry->index * 2 + entry->player;
    result = 0;
    if (player == (data_ov002_022cd65c[1] ^ 1)) return 0;
    if (Ov002_IsCardProhibited(card,-1)) {
        if (player == data_ov002_022cd65c[1]) data_ov002_022cf08c.unk1d80=0x10;
        return 0;
    }
    if (!func_ov002_021c9b08(player,card)) {
        if (player == data_ov002_022cd65c[1]) data_ov002_022cf08c.unk1d80=0x17;
        return 0;
    }
    switch (data_ov002_022cf08c.phase) {
    case 2:
    case 4:
        {
        int type = Card_GetType(card);
        switch (type) { case 0x16: case 0x17:
            if (Ov002_HasSpellZoneForCard(player,card)) {
                if (func_ov002_021fd65c(player,slot,card)) result |= 8;
                if (func_ov002_021c9b68(player)) {
                    if (!Ov002_IsSpellTrapSetBlocked(card)) result |= 0x80;
                }
            } else { data_ov002_022cf08c.unk1d80=0xc; }
        break; default:
            if (Card_IsSpecialSummonOnly(card)) {
                data_ov002_022cf08c.unk1d80=0xd;
                result |= func_ov002_0226f3ec(player,index);
            } else if (!((data_ov002_022cf08c.players[player & 1].slots[11].flags >> 17) & 1)) {
                result |= func_ov002_0226ea58(player,index);
                result |= func_ov002_0226f3ec(player,index);
            } else {
                data_ov002_022cf08c.unk1d80=2;
                result |= func_ov002_0226f3ec(player,index);
            }
            if (func_0203176c(card) && Ov002_HasSpellZoneForCard(player,card) && func_ov002_021c9b68(player)) result |= 0x80;
            if (func_0203141c(card)) {
                if (func_ov002_021fd65c(player,slot,card)) result |= 8;
            }
        }
        }
        break;
    case 3:
        switch (Card_GetType(card)) {
        case 0x16:
            if (Card_GetIcon(card) != 5) data_ov002_022cf08c.unk1d80=5;
            else if (Ov002_HasSpellZoneForCard(player,card)) {
                if (func_ov002_021fd65c(player,slot,card)) result |= 8;
            } else data_ov002_022cf08c.unk1d80=0xc;
            break;
        case 0x17:
            data_ov002_022cf08c.unk1d80=0xf;
            if (func_ov002_021fd65c(player,slot,card)) result |= 8;
            break;
        default:
            data_ov002_022cf08c.unk1d80=6;
            break;
        }
        break;
    }
    if (!Card_IsMonster(card)) {
        if (Ov002_SlotHasEffect(0,11,0x1407)) result &= ~0x88;
    }
    return result;
}
