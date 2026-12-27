/* Prepare the two decks, decide who starts, then run the duel.
 * A match can return through the side deck screen for another game. */
#include <runtime/string.h>
#include "game/deck_cards.h"

/* Keep a local view. The shared type leaves the game counters and result as padding. */
typedef struct {
    char pad00[0x38];
    u32 frame;
    char pad3c[0xb4c];
    int duelType, puzzle;
    u32 gameNumber;
    int unkb94, unkb98, duelResult, duelStep, opponentLevel;
    char padba8[0xc];
    int timeLimit, unkbb8, duelists[2], deckIds[2];
    u8 nameLanguages[2];
    char names[2][26];
    u8 deckNameLanguages[2];
    char deckNames[2][26];
    u32 random;
    int player, controls[2], firstPlayer;
    DeckCards decks[2];
    int gameResult;
} DuelState;

extern DuelState gSharedState;

typedef struct {
    char pad00[0xbe4];
    char suffix[3];
} NameTail;

typedef struct {
    unsigned total : 10, wins : 10, losses : 8, draws : 4;
} Counts;

typedef struct {
    char pad00[4];
    unsigned language : 3, : 29;
    char pad08[0xa34];
    u8 nameLanguage : 3;
    char pada3d[0x3f];
    Counts counts;
} DuelSave;

extern DuelSave gSave;
extern DeckCards data_02104cf8[];
extern char data_02104cb0[][26];
extern Counts data_021059c8;
extern char data_02104c7a[][26];    /* gSharedState.names */
extern int data_02104cec[];         /* gSharedState.controls */
extern int data_02104c68[];         /* gSharedState.duelists */
extern u8 data_02105a4c[];
extern u16 data_0210594c[];
extern char data_02105989[];       /* gSave.name */
extern int Ov010_RunPuzzleScene(void), Ov006_RunSideExchangeScene(void);
extern int Ov004_RunWirelessScene(void), Ov004_RunWifiScene(void);
extern int Ov003_RunJankenScene(void), Ov002_RunDuelScene(void);
extern int Link_GetKind(void), Link_IsConnected(void), Deck_GetCount(void),
    Scene_ReturnToPrevious(void);
extern void Overlay_Request(int first, int second, int (*start)(void));
extern void Duel_SetDeck(int player, const u8 *source);
extern const char *Deck_GetFile(int index);
extern u32 Deck_GetLevel(int index);
extern void Deck_MakeRandom(DeckCards *deck, u32 seed);
extern int Deck_Load(DeckCards *deck, const char *path);
extern char *Deck_GetName(int index);
extern int CardData_SetWork(int *files);
extern void CardData_Load(int language);
extern void CardData_Free(void);
extern char *GameText_Get(int id);
extern int func_020aaddc(const char *);
extern void Duelist_AddToRecord(int duelist, int result, int change),
        SysWork_SetDuelResult(u32 result), Duelist_CountDuel(int duelist);

int Duel_RunScene(void) {
    DeckCards *deck;
    char *deckName;
    u8 *bytes;
    char *playerName;
    NameTail *tail;
    int i;
    int id;
    int seedOffset;
    int cardWork[15];

    if (Link_GetKind() != 0 && Link_IsConnected() == 0) {
        gSharedState.duelStep = 0;
        if (Link_GetKind() == 1) {
            Overlay_Request(4, 1, Ov004_RunWirelessScene);
        } else {
            Overlay_Request(4, 1, Ov004_RunWifiScene);
        }
        return 0;
    }
    switch (gSharedState.duelStep) {
    case 0:
        if (Link_GetKind() == 0 && gSharedState.duelType != 3) {
            CardData_SetWork(cardWork);
            CardData_Load(0);
            deck = data_02104cf8;
            deckName = data_02104cb0[0];
            bytes = (u8 *)&gSharedState;
            playerName = data_02104c7a[0];
            for (i = 0, seedOffset = 0, tail = (NameTail *)&gSharedState; i < 2; i++) {
                char *name;

                if (gSharedState.deckIds[i] >= 0) {
                    id = gSharedState.deckIds[i];
                    if (!id) {
                        Duel_SetDeck(i, data_02105a4c);
                        gSharedState.opponentLevel = data_0210594c[0x29];
                    } else if (id < Deck_GetCount()) {
                        Deck_Load(deck, Deck_GetFile(id));
                        strcpy(deckName, Deck_GetName(id));
                        bytes[0xc02] = gSave.language;
                        gSharedState.opponentLevel = Deck_GetLevel(id);
                    } else {
                        Deck_MakeRandom(deck, gSharedState.random + seedOffset);
                        strcpy(deckName, GameText_Get(0x8cb));
                        bytes[0xc02] = gSave.language;
                        gSharedState.opponentLevel = data_0210594c[0x29];
                    }
                }
                if (gSharedState.duelists[i] == 0) {
                    strcpy(playerName, data_02105989);
                    bytes[0xbcc] = gSave.nameLanguage;
                } else {
                    if (gSharedState.duelists[i] == 0) {
                        name = data_02105989;
                    } else {
                        name = GameText_Get(gSharedState.duelists[i] + 0x578);
                    }
                    if ((u32)func_020aaddc(name) > 24) {
                        strncpy(playerName, name, 24);
                        tail->suffix[0] = '.';
                        tail->suffix[1] = '.';
                        tail->suffix[2] = 0;
                    } else {
                        strcpy(playerName, name);
                    }
                    bytes[0xbcc] = gSave.language;
                }
                deck++;
                deckName += 26;
                bytes++;
                seedOffset += 1000;
                playerName += 26;
                tail = (NameTail *)((char *)tail + 26);
            }
            if (gSharedState.random == 0) {
                gSharedState.random = (u16)gSharedState.frame;
            }
            CardData_Free();
        }
        gSharedState.gameNumber = 0;
        gSharedState.unkb98 = 0;
        gSharedState.unkb94 = 0;
        gSharedState.duelResult = 0;
        gSharedState.unkbb8 = 0;
        gSharedState.duelStep++;
    case 1:
        gSharedState.duelStep++;
        if (gSharedState.firstPlayer >= 2) {
            Overlay_Request(3, 1, Ov003_RunJankenScene);
            return 0;
        }
    case 2:
        Overlay_Request(2, -1, Ov002_RunDuelScene);
        gSharedState.duelStep++;
        return 0;
    case 3:
        if (gSharedState.duelType != 3 && data_02104cec[gSharedState.player] != 1) {
            if (Link_GetKind() == 0) {
                if (data_02104c68[1 - gSharedState.player] != 0) {
                    Duelist_AddToRecord(data_02104c68[1 - gSharedState.player],
                        gSharedState.gameResult - 1,
                        1);
                }
            } else {
                int increment;

                increment = gSave.counts.total < 0x3ff ? 1 : 0;
                data_021059c8.total += increment;
                switch (gSharedState.gameResult) {
                case 1:
                    increment = gSave.counts.wins < 0x3ff ? 1 : 0;
                    data_021059c8.wins += increment;
                    break;
                case 2:
                    increment = gSave.counts.losses < 0xff ? 1 : 0;
                    data_021059c8.losses += increment;
                    break;
                case 3:
                    increment = gSave.counts.draws < 0xf ? 1 : 0;
                    data_021059c8.draws += increment;
                    break;
                }
            }
            gSharedState.random = (u16)gSharedState.frame;
        }
        if (gSharedState.duelResult != 0) {
            gSharedState.duelStep = 0;
            if (Link_GetKind() != 0) {
                if (Link_GetKind() == 1) {
                    Overlay_Request(4, 1, Ov004_RunWirelessScene);
                } else {
                    Overlay_Request(4, 1, Ov004_RunWifiScene);
                }
                return 0;
            }
            if (gSharedState.duelType == 3) {
                Overlay_Request(5, 10, Ov010_RunPuzzleScene);
                return 0;
            }
            if (data_02104c68[1 - gSharedState.player] != 0) {
                Duelist_CountDuel(data_02104c68[1 - gSharedState.player]);
            }
            SysWork_SetDuelResult(gSharedState.duelResult - 1);
            if (Scene_ReturnToPrevious() != 0) {
                return 0;
            } else {
                return 1;
            }
        }
        gSharedState.gameNumber++;
        if (gSharedState.gameNumber >= 3 || gSharedState.timeLimit == 0) {
            gSharedState.duelType = 2;
        }
        gSharedState.duelStep++;
        return 0;
    case 4:
        Overlay_Request(5, 6, Ov006_RunSideExchangeScene);
        gSharedState.duelStep++;
        return 0;
    case 5:
        gSharedState.duelStep = 1;
        if (Link_GetKind() != 0) {
            if (Link_GetKind() == 1) {
                Overlay_Request(4, 1, Ov004_RunWirelessScene);
            } else {
                Overlay_Request(4, 1, Ov004_RunWifiScene);
            }
        }
        return 0;
    }
    return 1;
}
