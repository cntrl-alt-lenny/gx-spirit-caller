/* Player data, effect accessors and command declarations for overlay 2. */
#ifndef OV002_CORE_H
#define OV002_CORE_H

typedef unsigned char  u8;
typedef unsigned short u16;
typedef unsigned int   u32;

/* The two player records are 0x868 bytes apart. */
extern int  gOv002_Duel_DeckCount[];   /* First player's deckCount, then 0x868 bytes to the next. */
extern char gOv002_HandCounts[];   /* First player's handCount. */
extern int  gOv002_Duel_ExtraCount[];   /* per-player count used by Ov002_AddToExtraDeck */
#ifdef M2C_CONTEXT_BUILD
#include "../game/ov002_duel.h"
#include "../game/ov002_chain_state.h"
#include "../game/ov002_turn_view.h"

struct Ov002022ce950 {
    u16 f_0;
    u16 f_2;
    u16 f_4;
    u16 f_6;
    char _pad0[2048];
    int f_808;
    int f_80c;
    int f_810;
    int f_814;
    int f_818;
};
extern struct Ov002022ce950 gOv002_CommandQueue;
#else
extern char gOv002_CommandQueue[];   /* Shared command queue with its active flag at +0x80c. */
#endif
extern char gOv002_Duel_SlotActive[];   /* First player's slots[0].active. */
/* M2C_CONTEXT_BUILD exposes structure declarations so type inference can see the fields behind
 * the pointer casts. */
#ifdef M2C_CONTEXT_BUILD
struct Ov002022cd3f4 {
    int f_0;
    int f_4;
    int f_8;
    int f_c;
    int f_10;
    int f_14;
    int f_18;
    int f_1c;
    int f_20;
    int f_24;
    int f_28;
    int f_2c;
    int f_30;
    int f_34;
    int f_38;
    int f_3c;
    int f_40;
    int f_44;
    int f_48;
    int f_4c;
    char _pad0[8];
    int f_58;
    int f_5c;
    int f_60;
    char _pad1[8];
    int f_6c;
    int f_70;
    int f_74;
    char _pad2[24];
    int f_90;
    char _pad3[8];
    int f_9c;
    int f_a0;
    int f_a4;
    int f_a8;
    int f_ac;
    int f_b0;
    char _pad4[8];
    int f_bc;
    char _pad5[4];
    int f_c4;
    char _pad6[6];
    u16 f_ce;
    char _pad7[8];
    int f_d8;
    char _pad8[16];
    int f_ec;
    int f_f0;
};
extern struct Ov002022cd3f4 gOv002_Battle;
#else
extern char gOv002_Battle[];
#endif
#include "../game/ov002_card_word.h"

/* Shared effect and command functions. */

#include "../game/ov002_effect.h"
#include "../game/ov002_screen_command.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_summon_rules.h"

extern int  gOv002_PlayerTypes[];   /* flags tested by Ov002_ShowPrompt */

#include "../game/ov002_prompt.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_events.h"
#include "../game/ov002_duel_link.h"

#endif /* OV002_CORE_H */
