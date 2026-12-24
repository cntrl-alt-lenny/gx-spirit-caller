#include "../game/ov002_duel.h"

extern unsigned int Ov002_Random(unsigned int x);
extern unsigned int Card_GetAttribute(int id);
extern unsigned int Card_GetLevel(int id);
extern int Card_IsSpecialSummonOnly(int i);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_GetSlotController(int player, int slot, int mode);
extern int func_ov002_021b2fcc(int arg0, int arg1, int arg2);
extern void func_ov002_0227afa0(int arg, int i, int b);
extern int func_ov002_02281494(int id, int flag);
extern int func_ov002_0228c474(int player, unsigned int mask, int attack, int defense);
extern int func_ov002_0228ca38(int i, unsigned int mask);
int func_ov002_0228cf9c(int player, u32 mask, int limit) {
    int list[11];
    int info[11];
    u32 excluded = 0;
    int baseShift = player << 4;
    int slot;
    u32 k;
    int i, shift, j, temp, id, result;
    int b;
    int count = 0;


    i = 0;
    shift = baseShift;
    for (; i<=10; i++) {
        if (mask & (1 << shift)) { list[count] = i; count++; }
        shift++;
    }
    for (i=count-1; i>0; i--) {
        j=Ov002_Random(i+1);
        temp=list[i]; list[i]=list[j]; list[j]=temp;
    }
    for (i=0; i<count; i++) {
        int slot=list[i];
        if (player != Ov002_GetSlotController(player,slot,1)) return slot;
    }
    for (b=0; b<count; b++) {
        slot=list[b];
        if (!((data_ov002_022cf08c.players[player & 1].slots[slot].flags >> 6)&1)) {
            switch (Ov002_GetSlotCardId(player,slot)) {
            case 0x1521: case 0x1798: case 0x17e8: case 0x17e9: case 0x1873: case 0x1874:
                for (k=0; k<data_ov002_022cf08c.players[player & 1].handCount; k++) {
                    id=data_ov002_022cf08c.players[player & 1].hand[k].id;
                    if ((int)Card_GetLevel(id)>=7 && !Card_IsSpecialSummonOnly(id)) {
                        id=Card_GetAttribute(id);
                        if ((u32)id==Card_GetAttribute(Ov002_GetSlotCardId(player,slot))) return slot;
                    }
                }
            }
        }
    }
    for (i=0; i<count; i++) {
        int slot=list[i];
        switch (data_ov002_022cf08c.players[player & 1].slots[slot].card.id) {
        case 0xfd6: case 0x11e4: case 0x14f3: case 0x163f: case 0x1a8e: return slot;
        }
    }
    for (i=0; i<count; i++) {
        int slot=list[i];
        if (func_ov002_021b2fcc(player,slot,0x149d)) return slot;
        if (func_ov002_021b2fcc(player,slot,0x1286)) return slot;
        if (func_ov002_021b2fcc(player,slot,0x13f3)) return slot;
        if (func_ov002_021b2fcc(player,slot,0x14b2)) return slot;
    }
    for (i=0; i<count; i++) {
        int slot=list[i];
        if (func_ov002_02281494(data_ov002_022cf08c.players[player & 1].slots[slot].card.id,0)) excluded |= 1 << (slot+baseShift);
    }
    result=func_ov002_0228c474(player,mask^excluded,-1,-1);
    if (limit) {
        if (result>=0) {
            func_ov002_0227afa0(player,result,(int)info);
            if ((info[5]>info[6]?info[5]:info[6]) <= 0x578) return result;
        }
        return -1;
    }
    if (result<0) result=func_ov002_0228ca38(player,mask);
    return result;
}
