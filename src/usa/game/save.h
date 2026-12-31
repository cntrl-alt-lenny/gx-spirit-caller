#ifndef GAME_SAVE_H_
#define GAME_SAVE_H_

#include "named_deck.h"
#include "../game/saved_user.h"
#include "system_work.h"

/* Scene_Push saves the caller. Scene_RecordCurrent saves the current scene at the next
 * free position without increasing the depth. */
typedef struct {
    int mode, result, choice, unk0c;
} SavedScene;
typedef struct {
    SavedScene scenes[8];
    int depth;
} SceneStack;

enum { SAVED_MAIL_COUNT = 80 };
typedef struct {
    u16 id : 8, unk0 : 8;
    u16 day;
    union {
        u16 flags;
        struct {
            u16 today : 1, read : 1, announced : 1, value : 7, : 6;
        };
    };
} SavedMail;                        /* 6 bytes */

/* Spirit 1 occupies the first slot. */
typedef struct {
    u16 level;                      /* shown from 1, saved from 0 */
    u16 rest;                       /* not 0: the spirit cannot be chosen */
    int points;
} SavedSpirit;
typedef struct {
    u8 state;                       /* 0: not on sale yet */
    u8 stock;
    u8 delivery;
    u8 luck;                        /* Pack.luck in ov008_core.h */
    u32 rarities[4];                /* two bits for each copy in stock */
    int firstDay;                   /* on sale */
    u8 percent;                     /* of the cards in this pack ever obtained */
    /* Pack_UpdateState sets this on first sale for packs 5 onwards. Pack_TakeNewMark clears it. */
    u8 newMark;
    u16 pad1a;
} SavedPack;                        /* 0x1c bytes */
typedef struct {
    u16 complete : 4, said : 4, : 8;
} SavedCompletion;

typedef union {
    u8 bytes[0x1b0c];               /* raw payload of Save_Read and Save_Write */
    struct {
        u32 playTime;               /* frames */
        /* duelLayout: bit 0 the phase bar at the right edge; bit 1 field and phase bar 16 pixels
         * higher, the card name at the bottom */
        u32 language : 3, duelLayout : 2, : 27;
        u8 listPictureBits[3];      /* deck lists, limit list, card list */
        u8 pad00b;
        SavedSystem system;         /* 0x00c */
        union {
            int scriptFlags[32];    /* Ov000_CmdGetFlag and Ov000_CmdSetFlag */
            /* StoryEvent_HandleMeeting sets flag zero when the Spirit_GetEffect(4) roll succeeds. */
            int spiritDuelPending;
        };
        SceneStack sceneStack;      /* 0x9b8 */
        u8 nameLanguage : 3, : 5;       /* 0xa3c */
        char name[0x15];
        u16 level;                  /* 0xa52: "School Lv." */
        u32 experience;
        u16 wifiLevel;
        u16 padA5a;
        u32 wifiExperience;
        u32 points;                 /* "DP" */
        u32 looks;                  /* 0xa64: LOOKS_... */
        union {                         /* one bit for each kind the player has, the same below */
            struct {
                u32 clothes : 16, disks : 16;
            };
            u32 clothesAndDisks;
        };
        u32 titles[2];              /* 0xa6c */
        union {
            u32 spirits : 16;
            u32 anySpirit;
        };
        int newTitle;               /* a title came since the last visit to the closet */
        /* linkDuels counts each completed game of a linked match. */
        u32 linkDuels : 10, wins : 10, losses : 8, draws : 4;
        SavedSpirit spiritStates[16];   /* 0xa80: spirit 1 is the first one */
        NamedDeck namedDeck;        /* 0xb00 */
        DwcUserData dwcUserData;    /* 0xc24 */
        u32 recipes[2][2];          /* 0xc64: one bit per recipe */
        u8 cardCounts[0x2f8];       /* 0xc74: two counts per byte, low half first */
        u8 cardMarks[0x5f0];        /* 0xf6c: one byte per card index */
        u32 duelBonusSeenBits[4];       /* 0x155c */
        SavedPack packs[26];        /* 0x156c: of cards, in the shop */
        int unk1844;
        int shopDay, shopTime;      /* 0x1848: when the player was last there */
        u16 timesSoldOut;           /* 0x1850: no pack was left */
        u16 pad1852;
        u32 spentAtTome, spentElsewhere;    /* 0x1854: points for packs */
        u16 shopFlags;              /* 0x185c: SHOP_FLAG_ in ov008_core.h */
        u16 passwordPointsSpent;
        u16 passwordCardsBought;
        u16 pad1862;
        /* Store_ChooseScripts marks packs at or above 80% when the shop handles them. */
        int collectedPacks;         /* bit 0 for pack 1 */
        /* One bit for each item of the tutorial's tree, then for each duel puzzle. */
        u32 tutorialShown[8];       /* 0x1868: it is in the list */
        u32 tutorialRead[8];
        u32 puzzlesShown[2];        /* 0x18a8 */
        u32 puzzlesPlayed[2];
        u32 puzzlesSolved[2];
        /* 0x18c0: one bit for each part, and one that Tutorial_TakeCompleted sets when it has said so. */
        SavedCompletion tutorial;
        /* Leaving the puzzle screen sets all four bits, then clears incomplete difficulties.
         * Only bits 0 to 2 represent difficulties. */
        SavedCompletion puzzles;
        SavedMail mail[SAVED_MAIL_COUNT];   /* 0x18c4: oldest overwritten first */
        u16 mailCount, nextMail;
        u32 openMail[4];            /* 0x1aa8: IDs which can still be added */
        u32 questionsSeen[10];      /* 0x1ab8: one bit per quiz question */
        u32 questionsSolved[10];
        u16 perfectQuizzes;         /* 0x1b08 */
        u16 pad1b0a;
    };
} Save;                             /* 0x1b0c bytes */
typedef char SaveSizeCheck[sizeof(Save) == 0x1b0c ? 1 : -1];
/* Check the structured view through its final halfword as well as the raw payload. */
#define SAVE_OFFSET(member) ((u32)&((Save *)0)->member)
#define CHECK_SAVE_OFFSET(member, offset) \
    typedef char SaveOffset_##member[SAVE_OFFSET(member) == (offset) ? 1 : -1]
CHECK_SAVE_OFFSET(system, 0xc);
CHECK_SAVE_OFFSET(scriptFlags, 0x938);
CHECK_SAVE_OFFSET(sceneStack, 0x9b8);
CHECK_SAVE_OFFSET(name, 0xa3d);
CHECK_SAVE_OFFSET(level, 0xa52);
CHECK_SAVE_OFFSET(wifiLevel, 0xa58);
CHECK_SAVE_OFFSET(spiritStates, 0xa80);
CHECK_SAVE_OFFSET(namedDeck, 0xb00);
CHECK_SAVE_OFFSET(dwcUserData, 0xc24);
CHECK_SAVE_OFFSET(recipes, 0xc64);
CHECK_SAVE_OFFSET(cardCounts, 0xc74);
CHECK_SAVE_OFFSET(cardMarks, 0xf6c);
CHECK_SAVE_OFFSET(packs, 0x156c);
CHECK_SAVE_OFFSET(shopDay, 0x1848);
CHECK_SAVE_OFFSET(collectedPacks, 0x1864);
CHECK_SAVE_OFFSET(tutorial, 0x18c0);
CHECK_SAVE_OFFSET(puzzles, 0x18c2);
CHECK_SAVE_OFFSET(mail, 0x18c4);
CHECK_SAVE_OFFSET(mailCount, 0x1aa4);
CHECK_SAVE_OFFSET(nextMail, 0x1aa6);
CHECK_SAVE_OFFSET(openMail, 0x1aa8);
CHECK_SAVE_OFFSET(questionsSeen, 0x1ab8);
CHECK_SAVE_OFFSET(perfectQuizzes, 0x1b08);
CHECK_SAVE_OFFSET(pad1b0a, 0x1b0a);
#undef CHECK_SAVE_OFFSET
extern Save gSave;

/* Compiler exception. Direct access shifts the original load base by 16 bytes.
 * A signed base and unsigned displacement preserve the load base for level, spiritStates,
 * shopDay, collectedPacks, tutorial, puzzles, mailCount and nextMail. */
#define SAVE_SPLIT_ADDRESS(offset, member) \
    ((int)&gSave.bytes[offset] + (SAVE_OFFSET(member) - (offset)))
#define SAVE_SPLIT_U16(offset, member) (*(u16 *)SAVE_SPLIT_ADDRESS(offset, member))
#define SAVE_SPLIT_INT(offset, member) (*(int *)SAVE_SPLIT_ADDRESS(offset, member))
#define SAVE_COMPLETION(member) ((SavedCompletion *)SAVE_SPLIT_ADDRESS(0x17f0, member))

#endif /* GAME_SAVE_H_ */
