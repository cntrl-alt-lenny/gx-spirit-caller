#include "game/ov002_list.h"

#include <runtime/string_compare.h>

/* Setup also uses the word immediately after the two player types. */
typedef struct {
    int randomSeed, localPlayer, playerType[2], startingPlayer;
} DuelSetup;
#define SETUP (*(DuelSetup *)&DUEL_INFO)

extern int sscanf(const char *src, const char *format, ...);
extern Ov002CardWord Ov002_MakePuzzleCard(int player, int id);
extern unsigned char data_ov002_022ca880[]; /* "[END]" */
extern unsigned char data_ov002_022ca888[]; /* "TurnPlayer" */
extern unsigned char data_ov002_022ca894[]; /* "PlayerLP" */
extern char data_ov002_022ca8a0[];          /* "%d" */
extern unsigned char data_ov002_022ca8a4[]; /* "Phase" */
extern unsigned char data_ov002_022ca8ac[]; /* "CardIn" */
extern unsigned char data_ov002_022ca8b4[]; /* "=" */
extern unsigned char data_ov002_022ca8b8[]; /* "_Face" */
extern unsigned char data_ov002_022ca8c0[]; /* "_Turn" */
extern unsigned char data_ov002_022ca8c8[]; /* "_Param" */
extern unsigned char data_ov002_022ca8d0[]; /* "EquipAct" */
extern unsigned char data_ov002_022ca8dc[]; /* "SrcPlayer" */
extern unsigned char data_ov002_022ca8e8[]; /* "SrcLocate" */
extern unsigned char data_ov002_022ca8f4[]; /* "SrcCardID" */
extern unsigned char data_ov002_022ca900[]; /* "DstPlayer" */
extern unsigned char data_ov002_022ca90c[]; /* "DstLocate" */
extern unsigned char data_ov002_022ca918[]; /* "Type" */
extern unsigned char data_ov002_022ca920[]; /* "ONLYINTURN" */
extern unsigned char data_ov002_022ca92c[]; /* "ONLYFACETURN" */
extern unsigned char data_ov002_022ca93c[]; /* "ONLYFACE" */
extern unsigned char data_ov002_022ca948[]; /* "FOREVER" */
extern unsigned char data_ov002_022ca950[]; /* "PERMANENT" */
extern unsigned char data_ov002_022ca95c[]; /* "DURINGFACE" */
extern unsigned char data_ov002_022ca968[]; /* "EQUIPMENT" */
extern unsigned char data_ov002_022ca974[]; /* "UNION" */
extern unsigned char data_ov002_022ca97c[]; /* "CAPTURED" */

/* Return one at [END]. Other lines update the starting position and staged effects. */
int Ov002_ParsePuzzleLine(char *line) {
    switch (line[0]) {
    case '[':
        if (strncmp((u8 *)line, data_ov002_022ca880, 5) == 0) {
            return 1;
        }
        break;
    case 'T':
        if (strncmp((u8 *)line, data_ov002_022ca888, 10) == 0) {
            SETUP.startingPlayer = line[11] - '0';
        }
        break;
    case 'P':
        if (strncmp((u8 *)line, data_ov002_022ca894, 8) == 0) {
            int side = line[8] - '0';
            int number;
            sscanf(line + 10, data_ov002_022ca8a0, &number);
            DUEL.players[side & 1].lifePoints = number;
        } else if (strncmp((u8 *)line, data_ov002_022ca8a4, 5) == 0) {
            /* Only the initial letter of the phase is tested. */
            switch (line[6]) {
            case 'D':
                DUEL.phase = DRAW_PHASE;
                DUEL.turnStep = 1;
                DUEL.stepState = 1;
                break;
            case 'S':
                DUEL.phase = STANDBY_PHASE;
                DUEL.turnStep = 2;
                DUEL.stepState = 1;
                break;
            case 'M':
                DUEL.phase = MAIN_PHASE_1;
                DUEL.turnStep = 3;
                DUEL.stepState = 1;
                break;
            case 'B':
                DUEL.phase = BATTLE_PHASE;
                DUEL.turnStep = 3;
                DUEL.stepState = 22;
                DUEL.battleStep = 1;
                break;
            case 'E':
                DUEL.phase = END_PHASE;
                DUEL.turnStep = 4;
                DUEL.stepState = 1;
                break;
            }
        }
        break;
    case 'C':
        if (strncmp((u8 *)line, data_ov002_022ca8ac, 6) == 0) {
            switch (line[6]) {
            case 'H': {
                /* Opening hand cards go into the deck until the queued draws. */
                int side = line[10] - '0';
                int number;
                if (line[11] != '=') {
                    sscanf(line + 16, data_ov002_022ca8a0, &number);
                    DUEL.players[side & 1].deck[DUEL.players[side & 1].deckCount] =
                            Ov002_MakePuzzleCard(side, number);
                    DUEL.players[side & 1].deckCount++;
                    DUEL.players[side & 1].handCount++;
                }
                break;
            }
            case 'D': {
                int side = line[10] - '0';
                int number;
                if (line[11] != '=') {
                    sscanf(line + 16, data_ov002_022ca8a0, &number);
                    DUEL.players[side & 1].deck[DUEL.players[side & 1].deckCount] =
                            Ov002_MakePuzzleCard(side, number);
                    DUEL.players[side & 1].deckCount++;
                }
                break;
            }
            case 'F': {
                int side = line[12] - '0';
                int number;
                if (line[13] != '=') {
                    sscanf(line + 18, data_ov002_022ca8a0, &number);
                    DUEL.players[side & 1].extra[DUEL.players[side & 1].extraCount] =
                            Ov002_MakePuzzleCard(side, number);
                    DUEL.players[side & 1].extraCount++;
                }
                break;
            }
            case 'E': {
                int side = line[13] - '0';
                int number;
                if (line[14] != '=') {
                    sscanf(line + 19, data_ov002_022ca8a0, &number);
                    DUEL.players[side & 1].removed[DUEL.players[side & 1].removedCount] =
                            Ov002_MakePuzzleCard(side, number);
                    DUEL.players[side & 1].removedCount++;
                }
                break;
            }
            case 'G':
                if (line[7] == 'r') {
                    int side = line[11] - '0';
                    int number;
                    if (line[12] != '=') {
                        sscanf(line + 17, data_ov002_022ca8a0, &number);
                        DUEL.players[side & 1].grave[DUEL.players[side & 1].graveCount] =
                                Ov002_MakePuzzleCard(side, number);
                        DUEL.players[side & 1].graveCount++;
                    }
                } else {
                    int side = line[10] - '0';
                    int slot;
                    sscanf(line + 12, data_ov002_022ca8a0, &slot);
                    if (strncmp((u8 *)(line + 15), data_ov002_022ca8b4, 1) == 0) {
                        Ov002Slot *entry = &SLOT(side, slot);
                        int number;
                        sscanf(line + 16, data_ov002_022ca8a0, &number);
                        entry->card.id = number;
                    } else if (strncmp((u8 *)(line + 15), data_ov002_022ca8b8, 5) == 0) {
                        Ov002Slot *entry = &SLOT(side, slot);
                        int number;
                        sscanf(line + 21, data_ov002_022ca8a0, &number);
                        entry->faceUp = number;
                    } else if (strncmp((u8 *)(line + 15), data_ov002_022ca8c0, 5) == 0) {
                        Ov002Slot *entry = &SLOT(side, slot);
                        int number;
                        sscanf(line + 21, data_ov002_022ca8a0, &number);
                        entry->battlePosition = number;
                    } else if (strncmp((u8 *)(line + 15), data_ov002_022ca8c8, 6) == 0) {
                        Ov002Slot *entry = &SLOT(side, slot);
                        int number;
                        sscanf(line + 22, data_ov002_022ca8a0, &number);
                        entry->counter = number;
                    }
                }
                break;
            }
        }
        break;
    case 'E':
        /* EquipAct uses the card list count to track the last staged node. */
        if (strncmp((u8 *)line, data_ov002_022ca8d0, 8) == 0) {
            if (line[8] != '=') {
                int number;
                Ov002Node *node;
                unsigned count;
                sscanf(line + 8, data_ov002_022ca8a0, &number);
                count = CARD_LIST.count;
                node = &DUEL.nodes[number + 1];
                if (count <= (unsigned)(number + 1)) {
                    count = number + 1;
                }
                CARD_LIST.count = count;
                if (strncmp((u8 *)(line + 12), data_ov002_022ca8dc, 9) == 0) {
                    int number;
                    sscanf(line + 22, data_ov002_022ca8a0, &number);
                    node->pair = (number & 0xff) | ((u8)(node->pair >> 8) << 8);
                } else if (strncmp((u8 *)(line + 12), data_ov002_022ca8e8, 9) == 0) {
                    int number;
                    sscanf(line + 22, data_ov002_022ca8a0, &number);
                    node->pair = (node->pair & 0xff) | ((u8)number << 8);
                } else if (strncmp((u8 *)(line + 12), data_ov002_022ca8f4, 9) == 0) {
                    int number;
                    sscanf(line + 22, data_ov002_022ca8a0, &number);
                    node->pair = number;
                } else if (strncmp((u8 *)(line + 12), data_ov002_022ca900, 9) == 0) {
                    int number;
                    sscanf(line + 22, data_ov002_022ca8a0, &number);
                    node->value = (number & 0xff) | ((u8)(node->value >> 8) << 8);
                } else if (strncmp((u8 *)(line + 12), data_ov002_022ca90c, 9) == 0) {
                    int number;
                    sscanf(line + 22, data_ov002_022ca8a0, &number);
                    node->value = (node->value & 0xff) | ((u8)number << 8);
                } else if (strncmp((u8 *)(line + 12), data_ov002_022ca918, 4) == 0) {
                    if (strncmp((u8 *)(line + 17), data_ov002_022ca920, 10) == 0) {
                        node->kind = 1;
                    } else if (strncmp((u8 *)(line + 17), data_ov002_022ca92c, 12) == 0) {
                        node->kind = 2;
                    } else if (strncmp((u8 *)(line + 17), data_ov002_022ca93c, 8) == 0) {
                        node->kind = 3;
                    } else if (strncmp((u8 *)(line + 17), data_ov002_022ca948, 7) == 0) {
                        node->kind = 5;
                    } else if (strncmp((u8 *)(line + 17), data_ov002_022ca950, 9) == 0) {
                        node->kind = 6;
                    } else if (strncmp((u8 *)(line + 17), data_ov002_022ca95c, 10) == 0) {
                        node->kind = 7;
                    } else if (strncmp((u8 *)(line + 17), data_ov002_022ca968, 9) == 0) {
                        node->kind = 10;
                    } else if (strncmp((u8 *)(line + 17), data_ov002_022ca974, 5) == 0) {
                        node->kind = 11;
                    } else if (strncmp((u8 *)(line + 17), data_ov002_022ca97c, 8) == 0) {
                        node->kind = 13;
                    }
                }
            }
        }
        break;
    }
    return 0;
}
