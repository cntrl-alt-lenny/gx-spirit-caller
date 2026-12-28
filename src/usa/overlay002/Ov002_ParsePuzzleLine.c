#include "../game/ov002_list.h"
#include "../game/ov002_effects.h"

#include <runtime/string_compare.h>

/* Setup also uses the word immediately after the two player types. */
typedef struct {
    int randomSeed, localPlayer, playerType[2], startingPlayer;
} DuelSetup;
#define SETUP (*(DuelSetup *)&DUEL_INFO)

extern int sscanf(const char *src, const char *format, ...);
extern Ov002CardWord Ov002_MakePuzzleCard(int player, int id);
extern unsigned char gOv002_PuzzleEndMark[]; /* "[END]" */
extern unsigned char gOv002_PuzzleKeyTurnPlayer[]; /* "TurnPlayer" */
extern unsigned char gOv002_PuzzlePlayerLpKey[]; /* "PlayerLP" */
extern char gOv002_PuzzleNumberFormat[];          /* "%d" */
extern unsigned char gOv002_PuzzlePhaseKey[]; /* "Phase" */
extern unsigned char gOv002_PuzzleCardKey[]; /* "CardIn" */
extern unsigned char gOv002_PuzzleEqualsSign[]; /* "=" */
extern unsigned char gOv002_PuzzleFaceKey[]; /* "_Face" */
extern unsigned char gOv002_PuzzleKeyTurnSuffix[]; /* "_Turn" */
extern unsigned char gOv002_PuzzleParamKey[]; /* "_Param" */
extern unsigned char gOv002_PuzzleEquipActKey[]; /* "EquipAct" */
extern unsigned char gOv002_PuzzleSrcPlayerKey[]; /* "SrcPlayer" */
extern unsigned char gOv002_PuzzleSourceLocationKey[]; /* "SrcLocate" */
extern unsigned char gOv002_PuzzleSrcCardIdKey[]; /* "SrcCardID" */
extern unsigned char gOv002_PuzzleDstPlayerKey[]; /* "DstPlayer" */
extern unsigned char gOv002_PuzzleKeyDstLocate[]; /* "DstLocate" */
extern unsigned char gOv002_PuzzleEffectTypeKey[]; /* "Type" */
extern unsigned char gOv002_PuzzleOnlyInTurnType[]; /* "ONLYINTURN" */
extern unsigned char gOv002_PuzzleOnlyFaceTurnKey[]; /* "ONLYFACETURN" */
extern unsigned char gOv002_PuzzleTypeOnlyFace[]; /* "ONLYFACE" */
extern unsigned char gOv002_PuzzleTypeForever[]; /* "FOREVER" */
extern unsigned char gOv002_PuzzlePermanentValue[]; /* "PERMANENT" */
extern unsigned char gOv002_PuzzleDuringFaceKey[]; /* "DURINGFACE" */
extern unsigned char gOv002_PuzzleEquipmentTypeName[]; /* "EQUIPMENT" */
extern unsigned char gOv002_PuzzleUnionType[]; /* "UNION" */
extern unsigned char gOv002_PuzzleTypeCaptured[]; /* "CAPTURED" */

/* Return one at [END]. Other lines update the starting position and staged effects. */
int Ov002_ParsePuzzleLine(char *line) {
    switch (line[0]) {
    case '[':
        if (strncmp((u8 *)line, gOv002_PuzzleEndMark, 5) == 0) {
            return 1;
        }
        break;
    case 'T':
        if (strncmp((u8 *)line, gOv002_PuzzleKeyTurnPlayer, 10) == 0) {
            SETUP.startingPlayer = line[11] - '0';
        }
        break;
    case 'P':
        if (strncmp((u8 *)line, gOv002_PuzzlePlayerLpKey, 8) == 0) {
            int side = line[8] - '0';
            int number;
            sscanf(line + 10, gOv002_PuzzleNumberFormat, &number);
            DUEL.players[side & 1].lifePoints = number;
        } else if (strncmp((u8 *)line, gOv002_PuzzlePhaseKey, 5) == 0) {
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
                DUEL.battleStep = CHOOSE_ATTACKER;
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
        if (strncmp((u8 *)line, gOv002_PuzzleCardKey, 6) == 0) {
            switch (line[6]) {
            case 'H': {
                /* Opening hand cards go into the deck until the queued draws. */
                int side = line[10] - '0';
                int number;
                if (line[11] != '=') {
                    sscanf(line + 16, gOv002_PuzzleNumberFormat, &number);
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
                    sscanf(line + 16, gOv002_PuzzleNumberFormat, &number);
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
                    sscanf(line + 18, gOv002_PuzzleNumberFormat, &number);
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
                    sscanf(line + 19, gOv002_PuzzleNumberFormat, &number);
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
                        sscanf(line + 17, gOv002_PuzzleNumberFormat, &number);
                        DUEL.players[side & 1].grave[DUEL.players[side & 1].graveCount] =
                                Ov002_MakePuzzleCard(side, number);
                        DUEL.players[side & 1].graveCount++;
                    }
                } else {
                    int side = line[10] - '0';
                    int slot;
                    sscanf(line + 12, gOv002_PuzzleNumberFormat, &slot);
                    if (strncmp((u8 *)(line + 15), gOv002_PuzzleEqualsSign, 1) == 0) {
                        Ov002Slot *entry = &SLOT(side, slot);
                        int number;
                        sscanf(line + 16, gOv002_PuzzleNumberFormat, &number);
                        entry->card.id = number;
                    } else if (strncmp((u8 *)(line + 15), gOv002_PuzzleFaceKey, 5) == 0) {
                        Ov002Slot *entry = &SLOT(side, slot);
                        int number;
                        sscanf(line + 21, gOv002_PuzzleNumberFormat, &number);
                        entry->faceUp = number;
                    } else if (strncmp((u8 *)(line + 15), gOv002_PuzzleKeyTurnSuffix, 5) == 0) {
                        Ov002Slot *entry = &SLOT(side, slot);
                        int number;
                        sscanf(line + 21, gOv002_PuzzleNumberFormat, &number);
                        entry->battlePosition = number;
                    } else if (strncmp((u8 *)(line + 15), gOv002_PuzzleParamKey, 6) == 0) {
                        Ov002Slot *entry = &SLOT(side, slot);
                        int number;
                        sscanf(line + 22, gOv002_PuzzleNumberFormat, &number);
                        entry->counter = number;
                    }
                }
                break;
            }
        }
        break;
    case 'E':
        /* EquipAct uses the card list count to track the last staged node. */
        if (strncmp((u8 *)line, gOv002_PuzzleEquipActKey, 8) == 0) {
            if (line[8] != '=') {
                int number;
                Ov002Node *node;
                u32 count;
                sscanf(line + 8, gOv002_PuzzleNumberFormat, &number);
                count = CARD_LIST.count;
                node = &DUEL.nodes[number + 1];
                if (count <= (unsigned)(number + 1)) {
                    count = number + 1;
                }
                CARD_LIST.count = count;
                if (strncmp((u8 *)(line + 12), gOv002_PuzzleSrcPlayerKey, 9) == 0) {
                    int number;
                    sscanf(line + 22, gOv002_PuzzleNumberFormat, &number);
                    node->pair = (number & 0xff) | ((u8)(node->pair >> 8) << 8);
                } else if (strncmp((u8 *)(line + 12), gOv002_PuzzleSourceLocationKey, 9) == 0) {
                    int number;
                    sscanf(line + 22, gOv002_PuzzleNumberFormat, &number);
                    node->pair = (node->pair & 0xff) | ((u8)number << 8);
                } else if (strncmp((u8 *)(line + 12), gOv002_PuzzleSrcCardIdKey, 9) == 0) {
                    int number;
                    sscanf(line + 22, gOv002_PuzzleNumberFormat, &number);
                    node->pair = number;
                } else if (strncmp((u8 *)(line + 12), gOv002_PuzzleDstPlayerKey, 9) == 0) {
                    int number;
                    sscanf(line + 22, gOv002_PuzzleNumberFormat, &number);
                    node->value = (number & 0xff) | ((u8)(node->value >> 8) << 8);
                } else if (strncmp((u8 *)(line + 12), gOv002_PuzzleKeyDstLocate, 9) == 0) {
                    int number;
                    sscanf(line + 22, gOv002_PuzzleNumberFormat, &number);
                    node->value = (node->value & 0xff) | ((u8)number << 8);
                } else if (strncmp((u8 *)(line + 12), gOv002_PuzzleEffectTypeKey, 4) == 0) {
                    if (strncmp((u8 *)(line + 17), gOv002_PuzzleOnlyInTurnType, 10) == 0) {
                        node->kind = 1;
                    } else if (strncmp((u8 *)(line + 17), gOv002_PuzzleOnlyFaceTurnKey, 12) == 0) {
                        node->kind = 2;
                    } else if (strncmp((u8 *)(line + 17), gOv002_PuzzleTypeOnlyFace, 8) == 0) {
                        node->kind = 3;
                    } else if (strncmp((u8 *)(line + 17), gOv002_PuzzleTypeForever, 7) == 0) {
                        node->kind = 5;
                    } else if (strncmp((u8 *)(line + 17), gOv002_PuzzlePermanentValue, 9) == 0) {
                        node->kind = 6;
                    } else if (strncmp((u8 *)(line + 17), gOv002_PuzzleDuringFaceKey, 10) == 0) {
                        node->kind = 7;
                    } else if (strncmp((u8 *)(line + 17), gOv002_PuzzleEquipmentTypeName, 9) == 0) {
                        node->kind = 10;
                    } else if (strncmp((u8 *)(line + 17), gOv002_PuzzleUnionType, 5) == 0) {
                        node->kind = 11;
                    } else if (strncmp((u8 *)(line + 17), gOv002_PuzzleTypeCaptured, 8) == 0) {
                        node->kind = CAPTURE_LINK;
                    }
                }
            }
        }
        break;
    }
    return 0;
}
