#include "../game/ov002_duel.h"

struct State { char pad[0xd40]; u32 counter; };
extern struct State data_ov002_022d008c;
extern int Ov002_GetSlotCardId(int player, int slot);
extern void Ov002_QueueSetSlotFlag(int player,int slot,int bit,int enabled);
extern int Ov002_DestroySlotByCardId(int player, int slot, int opposing, int cardId);
extern void Ov002_QueueRemoveSlotEffect(int player,int slot,int effect,int all);
extern void Ov002_QueueUpdateEffectNodeToClear(int player, int slot, int effectId, int value);
extern void Ov002_QueueSetSlotCounter(int player,int slot,int value);
extern void Ov002_RemoveLinksToSlot(int lo,int hi);
extern void Ov002_DestroyLinkedSlotsByKind(int player,int slot,int kind);
extern void Ov002_RefreshProhibitionExceptions(int player,int slot);
extern int Card_GetMaxCounters(int card);
extern int Card_HasUncappedCounters(int x);
extern void Ov002_QueueChangeCappedCounters(int player,int slot,int change);
extern void Ov002_QueueChangeUncappedCounters(int a,int b,int c);
void Ov002_SetSlotEffectsDisabled(int a,int b,int c) {
    int id;
    if (c == ((gOv002_Duel.players[a & 1].slots[b].flags >> 6) & 1)) return;
    id = Ov002_GetSlotCardId(a,b);
    Ov002_QueueSetSlotFlag(a,b,6,c);
    if (gOv002_Duel.players[a & 1].slots[b].active == 0) return;
    if (b <= 4) {
        if (c != 0) {
            switch (id) {
            case 0x1296: case 0x15da: case 0x172e: case 0x1812: case 0x1814: case 0x1816: case 0x181a: case 0x1955:
                if (++data_ov002_022d008c.counter >= 10) {
                    data_ov002_022d008c.counter = 0;
                    Ov002_DestroySlotByCardId(a,b,0,0);
                }
                break;
            case 0x10ac: case 0x10c6: case 0x1153: case 0x1184: case 0x12ac: case 0x1337: case 0x1397: case 0x147a: case 0x147d: case 0x1482: case 0x1527: case 0x154c: case 0x154d: case 0x1644: case 0x1645: case 0x164d: case 0x172b: case 0x1737: case 0x17c9: case 0x17ed: case 0x182d: case 0x1835: case 0x183b: case 0x188f: case 0x18ae: case 0x1996: case 0x19a5: case 0x19f7: case 0x19f8:
                Ov002_QueueRemoveSlotEffect(a,b,id,1); break;
            case 0x13b2: Ov002_QueueUpdateEffectNodeToClear(a,b,id,1); break;
            case 0x1009:
                Ov002_QueueSetSlotFlag(a,b,5,0);
                Ov002_QueueRemoveSlotEffect(a,b,id,1); break;
            case 0x120e: case 0x12bb: case 0x1388: case 0x1654: case 0x1688: case 0x1838: case 0x1864: case 0x18b4: case 0x18fb: case 0x1a4e: case 0x1a79:
                Ov002_QueueSetSlotCounter(a,b,0); break;
            case 0x14fc: case 0x1957: Ov002_RemoveLinksToSlot(a,b); break;
            case 0x13ad: Ov002_QueueSetSlotFlag(a,b,5,0); break;
            case 0x1281: case 0x1284: case 0x1aae: case 0x1aaf: case 0x1ab0: case 0x1ab1:
                Ov002_DestroyLinkedSlotsByKind(a,b,13); break;
            case 0x12a6: Ov002_DestroyLinkedSlotsByKind(a,b,12); break;
            case 0x1a1d:
                Ov002_QueueRemoveSlotEffect(a,b,id,1);
                Ov002_QueueSetSlotCounter(a,b,0); break;
            }
        }
    } else {
        switch (id) {
        case 0x1302: case 0x1360: case 0x1495:
            if (++data_ov002_022d008c.counter >= 10) {
                data_ov002_022d008c.counter = 0;
                Ov002_DestroySlotByCardId(a,b,0,0);
            }
            break;
        case 0x1368:
            if (c == 0) Ov002_RefreshProhibitionExceptions(a,b);
            break;
        case 0x17ff: case 0x184a:
            if (c != 0) Ov002_RemoveLinksToSlot(a,b);
            break;
        }
    }
    if (c != 0) {
        if (Card_GetMaxCounters(id) != 0) {
            int v = gOv002_Duel.players[a & 1].slots[b].counter;
            if (v != 0) Ov002_QueueChangeCappedCounters(a,b,-v);
        } else if (Card_HasUncappedCounters(id) != 0) {
            int v = gOv002_Duel.players[a & 1].slots[b].counter;
            if (v != 0) Ov002_QueueChangeUncappedCounters(a,b,-v);
        }
    }
}
