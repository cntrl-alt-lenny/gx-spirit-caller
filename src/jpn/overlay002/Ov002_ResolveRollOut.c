#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct Node0223def4 { char pad[8]; u16 arr8[5]; u16 f18; };
typedef struct { u16 bit0:1; u16 rest:15; } Bits;
struct State { char pad[0x5a8]; int state; };
struct Owner { int pad, player; };
extern struct State data_ov002_022ce1a8;

extern struct Owner data_ov002_022cd65c;

extern int Ov002_GetTargetCopy(struct Node0223def4 *effect, int index);
extern int Ov002_FindFreeSpellZone(int self);
extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_CountFittingSlots(void *effect);
extern char *Card_GetName(int id);
extern void Ov002_FormatText(char *destination, int format, const char *replacement);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_QueueMoveCopyToSlot(int sourcePlayer, int area, int copy, int targetPlayer,
        int slot, int faceUp, int battlePosition);
extern void Ov002_QueueLinkSlots(int flag, int, int, int mode);
extern void Ov002_AddToDuelRecord(int id, int amount);
#define PLAYER (((Bits *)((char *)self + 2))->bit0)
int Ov002_ResolveRollOut(struct Node0223def4 *self) {
    char buf[0x100];
    int copy = Ov002_GetTargetCopy(self, 0);
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (Ov002_FindFreeSpellZone(PLAYER) < 0) return 0;
        if (Ov002_FindInGrave(PLAYER, copy) < 0) return 0;
        self->arr8[1] = copy;
        if (Ov002_CountFittingSlots(self) != 0) return 0x7f;
        return 0;
    case 0x7f:
        Ov002_FormatText(buf, 0x45, Card_GetName(data_ov002_022cf08c.records[copy].id));
        Ov002_ShowPrompt(PLAYER, (int)buf);
        Ov002_StartSlotSelection(PLAYER, 0x10d3, (int)Ov002_EffectStillFitsSlot);
        return 0x7e;
    case 0x7e:
        if (Ov002_IsTargetPicked() != 0) {
            int a = data_ov002_022cf08c.selectedPlayer;
            int sum = data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex;
            int slot = Ov002_FindFreeSpellZone(PLAYER);
            Ov002_QueueMoveCopyToSlot(PLAYER, GRAVE, copy, PLAYER, slot, 1, 0);
            Ov002_QueueLinkSlots(PLAYER, (u16)((u8)PLAYER | ((u8)slot << 8)), (u16)((u8)a | ((u8)sum << 8)), 0xb);
            if (PLAYER == data_ov002_022cd65c.player) Ov002_AddToDuelRecord(0x30, 1);
            return 0;
        }
        return 0x7f;
    }
    return 0;
}
