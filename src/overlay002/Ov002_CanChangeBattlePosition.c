#include "game/ov002_areas.h"

struct Card { unsigned id:13; unsigned rest:19; };
struct Entry { struct Card c; char pad[16]; };
struct Player { char pad[48]; struct Entry cards[5]; char tail[2004]; };
struct Flags { unsigned f0:1; unsigned f1:1; unsigned f2:1; unsigned f3:3; unsigned f6:1; unsigned f7:14; unsigned f21:1; unsigned f22:10; };
struct G73c { int pad; int side; };
struct G16c { char pad[0xd80]; int code; };
extern char data_ov002_022cf16c[];
extern char data_ov002_022cf1ac[];
extern char data_ov002_022cf1a4[];
extern struct G73c data_ov002_022cd73c;
extern struct G16c data_ov002_022d016c;
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CountEffectiveSlotLinksById(int player, int slot, int sourceId);
extern int Ov002_CountEnabledSlotLinksById(int player, int slot, int sourceId);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountActiveCardsExceptSides(int a, int b, int c);
extern int Ov002_CountSpellTrapsBelowCounterLimit(int player, int target);
extern int Ov002_IsSlotProhibited(int a, int b);
extern int Ov002_GetSpellImmunityMask(int self, int idx);
extern int Ov002_GetTrapImmunityMask(int self, int idx);
extern int Ov002_GetSlotType(int player, int slot);

int Ov002_CanChangeBattlePosition(int arg0, int arg1) {
    int r4 = arg0 & 1;
    int r5;
    unsigned eo = arg1 * 0x14;
    int po = r4 * 0x868;
    if (!((struct Player *)(data_ov002_022cf16c + po))->cards[arg1].c.id) return 0;
    if ((*(unsigned *)(data_ov002_022cf1ac + po + eo) >> 21) & 1) {
        if (arg0 == data_ov002_022cd73c.side) data_ov002_022d016c.code = 3;
        return 0;
    }
    r4 = Ov002_GetSpellImmunityMask(arg0, arg1);
    r5 = Ov002_GetTrapImmunityMask(arg0, arg1);
    if (!Ov002_SlotHasEffect(arg0, PLAYER_EFFECTS, 0x12ce)
        && !Ov002_SlotHasEffect(arg0, PLAYER_EFFECTS, 0x131e)
        && !Ov002_SlotHasEffect(arg0, arg1, 0x17b3)
        && !Ov002_SlotHasEffect(arg0, arg1, 0x1990)
        && !Ov002_CountEffectiveSlotLinksById(arg0, arg1, 0x1103)
        && !Ov002_CountEffectiveSlotLinksById(arg0, arg1, 0x1243)
        && !Ov002_CountEffectiveSlotLinksById(arg0, arg1, 0x14b2)
        && !Ov002_CountEffectiveSlotLinksById(arg0, arg1, 0x1842)
        && !Ov002_CountEnabledSlotLinksById(arg0, arg1, 0x1743)) {
        if (Ov002_CountActiveCards(0x1284) - (Ov002_GetSlotCardId(arg0, arg1) == 0x1284) <= 0) {
            if (!(Ov002_CountActiveCardsExceptSides(0x10ef, arg0, r5) != 0 && *(unsigned short *)(&(data_ov002_022cf1a4 + po)[eo]) != 0 && Ov002_GetSlotType(arg0, arg1) == 1)) {
                if (!(Ov002_CountActiveCardsExceptSides(0x15fb, arg0, r5) != 0 && *(unsigned short *)(&(data_ov002_022cf1a4 + po)[eo]) != 0)) {
                    if (Ov002_IsSlotProhibited(arg0, arg1) != 0) {
                        if (arg0 == data_ov002_022cd73c.side) data_ov002_022d016c.code = 0x10;
                        return 0;
                    }
                    {
                        if (!((*(unsigned short *)(&(data_ov002_022cf1a4 + po)[eo]) & ~((*(unsigned *)(&(data_ov002_022cf1ac + po)[eo]) >> 6) & 1)) & ~(((*(unsigned *)(&(data_ov002_022cf1ac + po)[eo]) >> 1) | (*(unsigned *)(&(data_ov002_022cf1ac + po)[eo]) >> 2)) & 1))
                            || !Ov002_SlotHasEffect(arg0, arg1, 0x1419)) {
                            if ((r4 & 2) > 0 || (r4 = 1 - arg0, !Ov002_CountActiveCardsOf(r4, 0x165e, -1) && !Ov002_CountSpellTrapsBelowCounterLimit(r4, 0x187c))) return 1;
                        }
                    }
                }
            }
        }
    }
    if (arg0 == data_ov002_022cd73c.side) data_ov002_022d016c.code = 0x12;
    return 0;
}
