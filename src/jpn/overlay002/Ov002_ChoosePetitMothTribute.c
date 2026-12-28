#include "../game/ov002_summon.h"
#include "../game/ov002_prompt.h"

enum { SCREEN_PICK_TRIBUTE = 0x28 };

extern char *Card_GetName(int id);
extern void Ov002_FormatText(char *destination, int format, const char *replacement);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_FilterPetitMothTribute(int player, int area, int index);
extern void Ov002_AiPickTarget(int player, int policy, Ov002AiFilter filter);

int Ov002_ChoosePetitMothTribute(void) {
    char message[256];
    char buffer[256];
    switch (SUMMON.phase) {
    case 0:
        if (PLAYER_TYPE[SUMMON.player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(SUMMON.player, SUMMON.card, Ov002_FilterPetitMothTribute);
        } else {
            Ov002_FormatText(buffer, 0xd1, Card_GetName(SUMMON.card));
            Ov002_FormatText(message, (int)buffer, Card_GetName(PETIT_MOTH));
            Ov002_ShowPrompt(SUMMON.player, (int)message);
            Ov002_StartKind7LocalSelection(Ov002_FilterPetitMothTribute);
        }
        gOv002_Summon_Phase.phase++;
        return 0;
    case 1: {
        int player;
        int slot;
        Ov002Slot *slots;
        if (!Ov002_IsTargetPicked()) {
            return -1;
        }
        player = DUEL.selectedPlayer;
        slot = DUEL.selectedArea + DUEL.selectedIndex;
        slots = DUEL.players[player & 1].slots;
        Ov002_StartScreenCommand(SCREEN_PICK_TRIBUTE, player, slot, COPY(slots[slot].card));
        SUMMON.count = 1;
        SUMMON.list[0] = (u8)player | ((u8)slot << 8);
        return 1;
    }
    }
    return 0;
}
