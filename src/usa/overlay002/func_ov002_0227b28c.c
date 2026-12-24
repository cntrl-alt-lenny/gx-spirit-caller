#include "../game/ov002_duel.h"

extern int Ov002_GetSlotCardId(int a,int b);
extern int Card_GetFlipKind(int a);
extern int Ov002_CountMonsters(int arg0);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_CountFaceUpMonstersOfType(int player, int attr);
extern void Ov002_ComputeCardStats(int a,int b,int *out);
extern int func_ov002_0227b084(int player,int attack,int defense);
extern int func_ov002_0227d570(int player,int arg);
extern int Ov002_GetSlotBaseAttack(int a,int b);
int func_ov002_0227b28c(int player,int slot) {
    int buf[11];
    int id = Ov002_GetSlotCardId(player,slot);
    int i, found, n, result;
    if (!((data_ov002_022cf08c.players[player & 1].slots[slot].flags >> 6) & 1)) {
        switch(id) {
        case 0x1286: case 0x1370: case 0x1476: case 0x19bd: case 0x19d2:
            if (data_ov002_022cf08c.players[player & 1].slots[slot].active == 0) return 1;
            break;
        case 0x129a: case 0x12a3: case 0x1439: case 0x14af: case 0x1621:
        case 0x1639: case 0x1743: case 0x18c3: case 0x1a07: case 0x1a78:
            return 0;
        case 0x1813: case 0x1815: case 0x195a: return 1;
        case 0x13ad:
            if (data_ov002_022cf08c.players[player & 1].slots[slot].active == 0) return 0;
            break;
        case 0x13a7:
            if (data_ov002_022cf08c.players[player & 1].lifePoints > 2000) return 0;
            break;
        case 0x1451:
            if (data_ov002_022cf08c.players[player & 1].slots[slot].active != 0 && Ov002_CountMonsters(1-player) == 0 && Ov002_CountMonsters(player) > 1) return 1;
            break;
        case 0x147f:
            if (data_ov002_022cf08c.players[player & 1].slots[slot].active == 0) {
                found = 0;
                for (i=0;i<=4;i++) {
                    if (data_ov002_022cf08c.players[(1-player)&1].slots[i].card.id && ((data_ov002_022cf08c.players[(1-player)&1].slots[i].flags >> 4)&1)) found=1;
                }
                if (found) {
                    for(i=0;i<=4;i++) {
                        if(data_ov002_022cf08c.players[player&1].slots[i].card.id && ((data_ov002_022cf08c.players[player&1].slots[i].flags >> 4)&1)) found=0;
                    }
                    if(found) return 0;
                }
            }
            break;
        case 0x147a:
            if (Ov002_CountFaceUpCardsOf(player,0x146f) == 0) return 1;
            break;
        case 0x19a8:
            if (Ov002_CountMonsters(1-player) == 0) return 0;
            break;
        case 0x191c:
            if (Ov002_CountFaceUpMonstersOfType(player,7) != 0) return 0;
            break;
        case 0x1855:
            n = func_ov002_0227d570(player,0);
            if(n >= 0 && Ov002_GetSlotBaseAttack(n & 0xff, ((u16)n >> 8)&0xff) >= 1000) return 0;
            break;
        case 0x160a: case 0x1620: case 0x190b: case 0x1917:
            if (data_ov002_022cf08c.fieldSpell == 0x175e) return 0;
            break;
        }
        if (Card_GetFlipKind(id) != 0 && data_ov002_022cf08c.players[player&1].slots[slot].active == 0) return 1;
    }
    if (data_ov002_022cf08c.players[player&1].slots[slot].active != 0) {
        Ov002_ComputeCardStats(player,slot,buf);
    } else {
        data_ov002_022cf08c.players[player&1].slots[slot].active=1;
        Ov002_ComputeCardStats(player,slot,buf);
        data_ov002_022cf08c.players[player&1].slots[slot].active=0;
    }
    result=func_ov002_0227b084(player,buf[5],buf[6]);
    if(result == -1) return -1;
    return result;
}
