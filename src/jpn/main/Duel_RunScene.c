/* Prepare the two decks, decide who starts, then run the duel.
 * A match can return through the side deck screen for another game. */
#include "game/card_files.h"
#include "../game/scene2d.h"

#define NAME_SIZE 26
#define NAME_LENGTH 24                  /* bytes; a longer name ends in two dots */

#define OFFSET_OF(member) ((int)&((SharedState *)0)->member)

/* SharedState.gameResult */
enum { GAME_WON = 1, GAME_LOST, GAME_DRAWN };

/* SharedState.duelStep */
enum {
    DUEL_PREPARE, DUEL_CHOOSE_FIRST, DUEL_PLAY, DUEL_COUNT_RESULT, DUEL_CHANGE_DECK, DUEL_NEXT_GAME
};
enum { DUEL_TIEBREAKER = 2, DUEL_PUZZLE = 3 }; /* SharedState.duelType */
#define CONTROL_COMPUTER 1              /* SharedState.controls */
enum { LINK_NONE, LINK_WIRELESS };      /* Link_GetKind; anything else is Wi-Fi */

typedef struct {
    unsigned total : 10, wins : 10, losses : 8, draws : 4;
} DuelCounts;                           /* of the duels against other consoles */

#define TEXT_RANDOM_DECK 0x8cb          /* the name of a deck that is made at random */
#define TEXT_DUELISTS 0x578             /* the names of the duelists */

/* These are parts of gSharedState, as the original addresses them. */
extern DeckCards gDuelDecks[];       /* decks */
extern char gSharedState_DeckNames[][NAME_SIZE]; /* deckNames */
extern char gSharedState_PlayerNames[][NAME_SIZE]; /* names */
extern int gDuelPlayerControls[];             /* controls */
extern int gSharedState_DuelistIds[];             /* duelists */
/* These are parts of gSave. */
extern DuelCounts gSave_DuelCounts;        /* linkDuels, wins, losses and draws */
extern struct NamedDeck data_0210596c;              /* the player's deck with its name and language */
extern u16 data_0210586c[];             /* number 0x29 is the player's level */
extern char gSave_Name[];            /* the player's name */

extern int Ov010_RunPuzzleScene(void), Ov006_RunSideExchangeScene(void);
extern int Ov004_RunWirelessScene(void), Ov004_RunWifiScene(void);
extern int Ov003_RunJankenScene(void), Ov002_RunDuelScene(void);
extern int Link_GetKind(void), Link_IsConnected(void), Deck_GetCount(void),
    Scene_ReturnToPrevious(void);
typedef int (*SceneStep)(void);
extern void Overlay_Request(int first, int second, SceneStep start);
struct NamedDeck;
extern void Duel_SetDeck(int player, const struct NamedDeck *source);
extern const char *Deck_GetFile(int index);
extern u32 Deck_GetLevel(int index);
extern void Deck_MakeRandom(DeckCards *deck, u32 seed);
extern int Deck_Load(DeckCards *deck, const char *path);
extern char *Deck_GetName(int index);
extern int Runtime_GetStringLength(const char *s);       /* length in bytes */
extern void Duelist_AddToRecord(int duelist, int result, int change);
extern void SysWork_SetDuelResult(u32 result);
extern void Duelist_CountDuel(int duelist);

int Duel_RunScene(void) {
    DeckCards *deck;
    char *deckName;
    u8 *languageBase;                   /* gSharedState, moved on by one byte for each player */
    char *playerName;
    char *nameBase;                     /* gSharedState, moved on by one name for each player */
    int i;
    int deckIndex;
    int seedOffset;
    CardFiles cardWork;

    if (Link_GetKind() != LINK_NONE && Link_IsConnected() == 0) {
        gSharedState.duelStep = DUEL_PREPARE;
        if (Link_GetKind() == LINK_WIRELESS) {
            Overlay_Request(4, 1, Ov004_RunWirelessScene);
        } else {
            Overlay_Request(4, 1, Ov004_RunWifiScene);
        }
        return 0;
    }
    switch (gSharedState.duelStep) {
    case DUEL_PREPARE:
        if (Link_GetKind() == LINK_NONE && gSharedState.duelType != DUEL_PUZZLE) {
            CardData_SetWork(&cardWork);
            CardData_Load(0);
            deck = gDuelDecks;
            deckName = gSharedState_DeckNames[0];
            languageBase = (u8 *)&gSharedState;
            playerName = gSharedState_PlayerNames[0];
            for (i = 0, seedOffset = 0, nameBase = (char *)&gSharedState; i < 2; i++) {
                char *name;

                if (gSharedState.deckIds[i] >= 0) {
                    deckIndex = gSharedState.deckIds[i];
                    if (!deckIndex) {
                        /* The player's own deck. */
                        Duel_SetDeck(i, &data_0210596c);
                        gSharedState.opponentLevel = data_0210586c[0x29];
                    } else if (deckIndex < Deck_GetCount()) {
                        Deck_Load(deck, Deck_GetFile(deckIndex));
                        strcpy(deckName, Deck_GetName(deckIndex));
                        languageBase[OFFSET_OF(deckNameLanguages)] = gSave.language;
                        gSharedState.opponentLevel = Deck_GetLevel(deckIndex);
                    } else {
                        Deck_MakeRandom(deck, gSharedState.random + seedOffset);
                        strcpy(deckName, GameText_Get(TEXT_RANDOM_DECK));
                        languageBase[OFFSET_OF(deckNameLanguages)] = gSave.language;
                        gSharedState.opponentLevel = data_0210586c[0x29];
                    }
                }
                if (gSharedState.duelists[i] == 0) {
                    strcpy(playerName, gSave_Name);
                    languageBase[OFFSET_OF(nameLanguages)] = gSave.nameLanguage;
                } else {
                    if (gSharedState.duelists[i] == 0) {
                        name = gSave_Name;
                    } else {
                        name = GameText_Get(gSharedState.duelists[i] + TEXT_DUELISTS);
                    }
                    if ((u32)Runtime_GetStringLength(name) > NAME_LENGTH) {
                        strncpy(playerName, name, NAME_LENGTH);
                        nameBase[OFFSET_OF(names) + NAME_LENGTH - 2] = '.';
                        nameBase[OFFSET_OF(names) + NAME_LENGTH - 1] = '.';
                        nameBase[OFFSET_OF(names) + NAME_LENGTH] = 0;
                    } else {
                        strcpy(playerName, name);
                    }
                    languageBase[OFFSET_OF(nameLanguages)] = gSave.language;
                }
                deck++;
                deckName += NAME_SIZE;
                languageBase++;
                seedOffset += 1000;
                playerName += NAME_SIZE;
                nameBase += NAME_SIZE;
            }
            if (gSharedState.random == 0) {
                gSharedState.random = (u16)gSharedState.frame;
            }
            CardData_Free();
        }
        gSharedState.gameNumber = 0;
        gSharedState.gamesWon[1] = 0;
        gSharedState.gamesWon[0] = 0;
        gSharedState.duelResult = 0;
        gSharedState.opponentSummonedUriaHamonOrRaviel = 0;
        gSharedState.duelStep++;
    case DUEL_CHOOSE_FIRST:
        gSharedState.duelStep++;
        if (gSharedState.firstPlayer >= 2) {
            Overlay_Request(3, 1, Ov003_RunJankenScene);
            return 0;
        }
    case DUEL_PLAY:
        Overlay_Request(2, -1, Ov002_RunDuelScene);
        gSharedState.duelStep++;
        return 0;
    case DUEL_COUNT_RESULT:
        if (gSharedState.duelType != DUEL_PUZZLE &&
            gDuelPlayerControls[gSharedState.player] != CONTROL_COMPUTER) {
            if (Link_GetKind() == LINK_NONE) {
                if (gSharedState_DuelistIds[1 - gSharedState.player] != 0) {
                    Duelist_AddToRecord(gSharedState_DuelistIds[1 - gSharedState.player],
                        gSharedState.gameResult - 1, 1);
                }
            } else {
                int increment;

                increment = gSave.linkDuels < 0x3ff ? 1 : 0;
                gSave_DuelCounts.total += increment;
                switch (gSharedState.gameResult) {
                case GAME_WON:
                    increment = gSave.wins < 0x3ff ? 1 : 0;
                    gSave_DuelCounts.wins += increment;
                    break;
                case GAME_LOST:
                    increment = gSave.losses < 0xff ? 1 : 0;
                    gSave_DuelCounts.losses += increment;
                    break;
                case GAME_DRAWN:
                    increment = gSave.draws < 0xf ? 1 : 0;
                    gSave_DuelCounts.draws += increment;
                    break;
                }
            }
            gSharedState.random = (u16)gSharedState.frame;
        }
        if (gSharedState.duelResult != 0) {
            gSharedState.duelStep = DUEL_PREPARE;
            if (Link_GetKind() != LINK_NONE) {
                if (Link_GetKind() == LINK_WIRELESS) {
                    Overlay_Request(4, 1, Ov004_RunWirelessScene);
                } else {
                    Overlay_Request(4, 1, Ov004_RunWifiScene);
                }
                return 0;
            }
            if (gSharedState.duelType == DUEL_PUZZLE) {
                Overlay_Request(5, 10, Ov010_RunPuzzleScene);
                return 0;
            }
            if (gSharedState_DuelistIds[1 - gSharedState.player] != 0) {
                Duelist_CountDuel(gSharedState_DuelistIds[1 - gSharedState.player]);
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
            gSharedState.duelType = DUEL_TIEBREAKER;
        }
        gSharedState.duelStep++;
        return 0;
    case DUEL_CHANGE_DECK:
        Overlay_Request(5, 6, Ov006_RunSideExchangeScene);
        gSharedState.duelStep++;
        return 0;
    case DUEL_NEXT_GAME:
        gSharedState.duelStep = DUEL_CHOOSE_FIRST;
        if (Link_GetKind() != LINK_NONE) {
            if (Link_GetKind() == LINK_WIRELESS) {
                Overlay_Request(4, 1, Ov004_RunWirelessScene);
            } else {
                Overlay_Request(4, 1, Ov004_RunWifiScene);
            }
        }
        return 0;
    }
    return 1;
}
