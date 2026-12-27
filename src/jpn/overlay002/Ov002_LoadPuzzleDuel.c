#include "../game/ov002_turn.h"
#include "../game/ov002_prompt.h"

/* Setup also uses the word immediately after the two player types. */
typedef struct {
    int randomSeed, localPlayer, playerType[2], startingPlayer;
} DuelSetup;
#define SETUP (*(DuelSetup *)&DUEL_INFO)
enum { SCREEN_LIFE_POINTS = 13, SCREEN_REFRESH_PILE = 20 };

extern u32 data_ov002_022cdb98[];
#define STAGED_COUNT data_ov002_022cdb98[3]

extern int Ov002_ReadPuzzleLine(char *line, int capacity, char **script);
extern int Ov002_ParsePuzzleLine(char *line);
extern void Ov002_QueueCommand(u16 command, u16, u16, u16);

/* Queue field placements and effects before drawing the opening hands. */
void Ov002_LoadPuzzleDuel(char *script, ...) {
    char line[256];
    Ov002Node *node;
    int side, i;
    int effectIndex;
    unsigned effectCount;
    DUEL.players[0].lifePoints = 8000;
    DUEL.players[1].lifePoints = 8000;
    DUEL.players[0].nextIndex = 1;
    DUEL.players[1].nextIndex = 1;
    Ov002_QueueCommand(DUEL_CMD_START_DUEL, 0, 0, 0);
    while (Ov002_ReadPuzzleLine(line, sizeof(line), &script)) {
        if (Ov002_ParsePuzzleLine(line)) {
            break;
        }
    }
    DUEL.players[0].lastIndex = DUEL.players[0].nextIndex - 1;
    DUEL.players[1].lastIndex = DUEL.players[1].nextIndex - 1;
    for (side = 0; side < 2; side++) {
        Ov002Slot *entry = DUEL.players[side & 1].slots;
        Ov002Player *cursor = &DUEL.players[side & 1];
        for (i = 0; i <= FIELD_SLOT; i++) {

            int id = entry->card.id;
            if (id) {
                entry->card.id = 0;

                int command = (side ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SET_UP_CARD;
                int index = (u8)i;

                Ov002_QueueCommand((u16)command, index, (u16)id,
                        (u16)(cursor->slots[0].faceUp + cursor->slots[0].battlePosition * 10));
                if (cursor->slots[0].counter) {
                    Ov002_QueueCommand((side ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SET_SLOT_COUNTER,
                            (u16)index, (u16)cursor->slots[0].counter,
                            (u16)(cursor->slots[0].counter >> 16));
                }
            }
            entry++;
            cursor = (Ov002Player *)((char *)cursor + sizeof(Ov002Slot));
        }
    }
    for (effectIndex = 0, effectCount = STAGED_COUNT; (unsigned)effectIndex < effectCount;) {
        node = &DUEL.nodes[effectIndex + 1];
        int command = (node->value & 0xff ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_ADD_SLOT_EFFECT;
        int value = (u8)(node->value >> 8) | ((u8)node->kind << 8);
        Ov002_QueueCommand((u16)command, (u16)value, node->pair, 0);
        effectCount = STAGED_COUNT;
        node->kind = 0;
        effectIndex++;
    }
    side = SETUP.startingPlayer;
    STAGED_COUNT = 0;
    DUEL.turnPlayer = side;
    Ov002_QueueCommand((SETUP.startingPlayer ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_DRAW_CARDS, 0,
            (u16)DUEL.players[SETUP.startingPlayer & 1].handCount, 0);
    side = 1 - DUEL.turnPlayer;
    Ov002_QueueCommand((side ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_DRAW_CARDS, 0,
            (u16)DUEL.players[side & 1].handCount, 0);
    DUEL.players[0].handCount = 0;
    DUEL.players[1].handCount = 0;
    if (DUEL.duelKind == PUZZLE_DUEL) {
        /* All 45 EUR puzzles specify MAIN1 (2), so this queues Standby (13).
         * The duel loop resets stepState, so turn step 3 normally starts Main 1. */
        Ov002_QueueCommand(
                (u16)((DUEL.phase + 11) | (DUEL_INFO.localPlayer ? DUEL_CMD_PLAYER_BIT : 0)), 0, 0,
                0);
        DUEL.phase = 7;
        Ov002_QueueCommand(DUEL_CMD_SHOW_PROMPT, 0, 5, 0);
    }
    Ov002_StartScreenCommand(SCREEN_LIFE_POINTS, 0, DUEL.players[0].lifePoints, 0);
    Ov002_StartScreenCommand(SCREEN_LIFE_POINTS, 1, DUEL.players[1].lifePoints, 0);
    Ov002_StartScreenCommand(SCREEN_REFRESH_PILE, 0, DECK, 0);
    Ov002_StartScreenCommand(SCREEN_REFRESH_PILE, 1, DECK, 0);
    Ov002_StartScreenCommand(SCREEN_REFRESH_PILE, 0, EXTRA_DECK, 0);
    Ov002_StartScreenCommand(SCREEN_REFRESH_PILE, 1, EXTRA_DECK, 0);
    Ov002_StartScreenCommand(SCREEN_REFRESH_PILE, 0, GRAVE, 0);
    Ov002_StartScreenCommand(SCREEN_REFRESH_PILE, 1, GRAVE, 0);
    Ov002_StartScreenCommand(SCREEN_REFRESH_PILE, 0, REMOVED, 0);
    Ov002_StartScreenCommand(SCREEN_REFRESH_PILE, 1, REMOVED, 0);
}
