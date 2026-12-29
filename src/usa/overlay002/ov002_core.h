/* Player data, effect accessors and command declarations for overlay 2. */
#ifndef OV002_CORE_H
#define OV002_CORE_H

typedef unsigned char  u8;
typedef unsigned short u16;
typedef unsigned int   u32;

#ifndef M2C_CONTEXT_BUILD   /* not part of the m2c context */
#include "../game/ov002_player_fields.h"
#endif
#include "../game/ov002_slot_flags.h"
/* Give type inference the same queue and battle fields as their callers. */
#ifdef M2C_CONTEXT_BUILD
#include "../game/ov002_duel.h"
#include "../game/ov002_chain_state.h"
#include "../game/ov002_turn_view.h"
#include "../game/ov002_command.h"
#include "../game/ov002_battle.h"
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

#include "../game/ov002_player_types.h"

#include "../game/ov002_prompt.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_events.h"
#include "../game/ov002_duel_link.h"

#endif /* OV002_CORE_H */
