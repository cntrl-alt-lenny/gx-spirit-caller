#include "../game/ov002_duel.h"

extern int func_ov002_021b9dec(int a,int b);
extern int func_0202f994(int a);
extern int func_ov002_021bbe70(int arg0);
extern int func_ov002_021bb82c(int player, int id);
extern int func_ov002_021bbb78(int player, int attr);
extern void func_ov002_021c4bbc(int a,int b,int *out);
extern int func_ov002_0227b084(int player,int attack,int defense);
/* Existing callee C has a conflicting void/pointer signature; this caller reads r0. */
extern int func_ov002_0227d570(int player,int arg);
extern int func_ov002_021c83ac(int a,int b);
int func_ov002_0227b28c(int player,int slot) {
    int buf[11];
    int id = func_ov002_021b9dec(player,slot);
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
            if (data_ov002_022cf08c.players[player & 1].slots[slot].active != 0 && func_ov002_021bbe70(1-player) == 0 && func_ov002_021bbe70(player) > 1) return 1;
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
            if (func_ov002_021bb82c(player,0x146f) == 0) return 1;
            break;
        case 0x19a8:
            if (func_ov002_021bbe70(1-player) == 0) return 0;
            break;
        case 0x191c:
            if (func_ov002_021bbb78(player,7) != 0) return 0;
            break;
        case 0x1855:
            n = func_ov002_0227d570(player,0);
            if(n >= 0 && func_ov002_021c83ac(n & 0xff, ((u16)n >> 8)&0xff) >= 1000) return 0;
            break;
        case 0x160a: case 0x1620: case 0x190b: case 0x1917:
            if (data_ov002_022cf08c.fieldSpell == 0x175e) return 0;
            break;
        }
        if (func_0202f994(id) != 0 && data_ov002_022cf08c.players[player&1].slots[slot].active == 0) return 1;
    }
    if (data_ov002_022cf08c.players[player&1].slots[slot].active != 0) {
        func_ov002_021c4bbc(player,slot,buf);
    } else {
        data_ov002_022cf08c.players[player&1].slots[slot].active=1;
        func_ov002_021c4bbc(player,slot,buf);
        data_ov002_022cf08c.players[player&1].slots[slot].active=0;
    }
    result=func_ov002_0227b084(player,buf[5],buf[6]);
    if(result == -1) return -1;
    return result;
}
