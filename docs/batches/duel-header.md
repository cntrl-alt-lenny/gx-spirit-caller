# Names in `ov002_duel.h`

What the member names from 0x10d0 on in `include/game/ov002_duel.h` rest on. Judged from all matched
code that uses a member (who writes it, which values, what follows), the card texts and the messages
(`CARD_*_E.bin`, `DLG_*_E.bin`). Words used in single files were not taken as evidence. "Files" are the
EUR files that reach the member. Functions are given by address (`func_ov002_…`).

Sure = writers and readers agree and leave no other reading. Likely = fits all users, but one side is
thin or unseen.

## The most used

| Offset | Name | Files | Evidence | How sure |
|---|---|---|---|---|
| 0x1d44 | `dialogResult` | 124 | The message box and list (022a215c, 022a28a0) store the button, line or number of cards here when they close. If the computer plays (`022cd744[player] == 1`) the caller stores its choice instead. 114 files open a box or list (021ae400 to 021ae7xx, 021af9d0) themselves | sure |
| 0x1d70 | `selectedPlayer` | 105 | 02259774 stores player, area and index of a picked card in 0x1d70 to 0x1d78 and looks the card up with them (021c93f0) | sure |
| 0x1d74 | `selectedArea` | 92 | same; 021c93f0 takes 11 hand, 12 extra, 13 deck, 14 grave, 15 removed, and slots below 11 | sure |
| 0x1d78 | `selectedIndex` | 112 | same; hand index, or added to the area to give the slot | sure |
| 0x1db0 | `replyValues[8]` | 116 | One block: 0226a730 stores dice in `[i]` and 0226a928 sends all 16 bytes to the asking console. The handlers of a request fill it in, all others send a request (0226acf8) and read it | sure; the content depends on `requestKind` (dice, coins, card ids with a count in front, slot, declared type) |
| 0x1d28 | `scanIndex` | 33 | the turn steps 02267fd4 and 022651c4 set it to 0 before each function of their tables; those count it up over several calls, mostly through slots (`% 5`, `/ 5` for the side), 022643e8 through a list of card ids | sure that it is the loop counter |
| 0x1d50 | `selectionDone` | 27 | 1 only in 02259774 (a card was picked); 0 when a selection starts and when the action on the card is over | sure |
| 0x1d2c | `battleStep` | 22 | index into the 14 functions at 022cb96c, run by 022627ac; the first one skips to the end with the message that the Battle Phase is skipped | sure |
| 0x1d30 | `battleStepState` | 22 | the `switch` of those functions; 0 whenever 0x1d2c changes | sure |

## Clear on the way

| Offset | Name | Files | Evidence | How sure |
|---|---|---|---|---|
| 0x10d0 | `flags` | 40 | command 9 (021d13e0) sets or clears bit n. Bit 0: battle steps 6 to 8; the other bits are not all known | sure that they are flags |
| 0x10d4 | `leavingSlots` | 18 | 021dbf98 marks a card and all that depend on it, 021de134 takes them off one by one; searches of the field skip marked slots | sure |
| 0x10d8 | `removeInstead` | 2 | from 021ca51c: Banisher of the Light, Macro Cosmos, Dimensional Fissure; 021dd950 then sends to area 15 | sure |
| 0x10dc | `fieldSpell` | 7 | 022537f8 takes the card in slot 10 of either side, else Umi for Maiden of the Aqua; 021bd6c8 treats A Legendary Ocean as Umi | sure |
| 0x1ce4 | `randomSeed` | 9 | state of the random number function 021b009c | sure |
| 0x1cf0 | `turnCount` | 20 | + 1 at every change of turn (021d109c); 022585dc compares it + 1 with 10 for message 0x52 (surrender from the 10th turn) | sure |
| 0x1cf4 | `timeUpTurn` | 9 | 021b0184 copies the turn here when the match timer runs out; three turns later 02269534 decides by life points | likely |
| 0x1cfc | `savedPhase` | 1 | 022663cc (Last Turn) keeps `phase` here and announces it again afterwards | sure, one user |
| 0x1d04 | `duelKind` | 13 | 3 when a puzzle script is loaded (021aea7c); then the end of the turn loses the duel. 1 in 021aea58: meaning unknown | likely |
| 0x1d08 | `lethalCard` | 2 | 021d40b0: card id of damage that is at least the life left; 022b0484 asks it for the god cards | sure |
| 0x1d0c | `linked` | 24 | 1 when a player is of kind 2; everything that sends to the other console asks it | sure |
| 0x1d10 | `linkEnded` | 2 | 021b15ec: end command, nothing more to receive, unknown command | likely |
| 0x1d14 | `idle` | 2 | 021b0930: 1 when no selection, request, action or effect is pending; only then does the turn go on | sure |
| 0x1d18 | `duelStep` | 1 | index into the table 022ca988 | sure |
| 0x1d1c | `turnStep` | 4 | index into the table 022ca998; the puzzle letters D, S, M, B, E (021aec04) give 1, 2, 3, 3, 4 | sure |
| 0x1d20 | `stepState` | 11 | the `switch` of the functions in both tables; 0 at every new step | sure |
| 0x1d34 | `endAfterBattle` | 6 | 1 when the player picks the End Phase during battle or the Battle Phase is skipped; the main step 02265d24 then ends too | likely |
| 0x1d38 | `lastTurnState` | 2 | the `switch` of 022663cc | sure |
| 0x1d3c | `recheckField` | 2 | 1 with every command (021d48f4); 0225702c looks at the lasting effects and clears it | sure |
| 0x1d40 | `recheckCount` | 3 | 021d50fc (control of a card changes) and 021d899c (the effect of a card like Jinzo or Royal Decree goes off): stops at 10 repeats; 0 when 0225702c is through | likely |
| 0x1d48 | `selectionKind` | 14 | 1 to 10, set by the functions 022592b8 to 022593a8 that start a selection; 02259420 checks a card by it | sure |
| 0x1d4c | `selectionActive` | 3 | 021b1254 sets it when it tells the screen; without it nothing can be picked | sure |
| 0x1d54 | `actionRunning` | 15 | while set, 021b141c runs the action 021b12bc until `selectionDone` is 0 | sure |
| 0x1d58 | `selectionCard` | 6 | second argument of 0225935c and 022593a8, nearly always the id of the effect's card, sometimes 1 | likely |
| 0x1d5c | `selectedId` | 7 | 02259774: id of the picked card | sure |
| 0x1d60 | `selectedCopy` | 10 | 02259774: its index * 2 + player | sure |
| 0x1d64 | `selectedAction` | 15 | 021b12bc chooses the action by it; 11 is a picked target (022593f4), 13 + phase the phase button (022598d0) | sure |
| 0x1d68 | `actionState` | 4 | the `switch` of the actions | sure |
| 0x1d6c | `selectionPlayer` | 21 | first argument of 0225935c and 022593a8, otherwise this console's player | sure |
| 0x1d7c | `actionSlot` | 1 | 022583b4: free slot from 021e25f0, packed as the slot of the placed card | sure, one user |
| 0x1d84 | `selectionFilter` | 6 | function given to the selection; 02259420 calls it for each card | sure |
| 0x1d88 | `commandState` | 1 | the `switch` of the command queue 021d4f18 | sure |
| 0x1d8c | `requestRemote` | 3 | 2 when the other console must answer, 1 once it is asked (0226a928). Also 1 on the console that answers (021b15ec, command 30); 0226a928 then sends the reply back | sure |
| 0x1d90 | `requestActive` | 2 | 1 in 0226ac94, 0 when the handler is through | sure |
| 0x1d94 | `requestPlayer` | 19 | first argument of 0226acf8, given to every handler | sure |
| 0x1d98 | `requestKind` | 3 | 1 to 23, the `switch` of 0226a928 | sure |
| 0x1d9c | `requestState` | 19 | the `switch` of the handlers | sure |
| 0x1da0 | `requestValues[8]` | 16 | One block: 0226ad24 copies up to eight values here, 0226acf8 stores its third and fourth argument in the first two, 0226a928 sends all 16 bytes; the first is mostly a card id | sure |

## Left without a name

- 0x1d80 (14 files): small numbers, but no reader is known. 021fc1a0, 022589c0, 02258d4c and 02258690 store it
  before a check, and it stays when the check says yes, so "reason of a refusal" is not shown.
- 0x1d24 (3 files): counts the functions of a table, but also the two sides (02267f90, 02267fd4).
- `unk` members of `Ov002CardWord`, `Ov002Player`, `Ov002CardRecord` and `Ov002Node`: not studied here.

## Signs

All reads of a member were cast to `int` and to `unsigned int` in every file whose reads do not come from a macro, and
compiled. Files that match only with `unsigned int`: `phase` 12, `battleStep` 3, `turnCount` 2, `stepState` 1, `unk1d24` 1,
`selectedArea` 1 (0223be40). None of them needs `int`. `battleStepState` matches with both; it is `u32` because
0225bd4c needs an unsigned `switch`. `dialogResult` (113 files) also matches with both and stays `int`.

## Effect nodes

Bits 4 to 7 of the second halfword are read as four bits in 12 functions, but 02264f00 and 02267fd4 read the upper three of
them alone (a count of turns for two cards), which compiles to other code. `Ov002Node` therefore has a second view, `unk2High`.

## Checked

The 17 users of `ov002_duel.h` and the 489 of `ov002_core.h` were compiled with the headers of `main`
and with these: same bytes and same relocations. The offsets of all commented members and the three sizes were read back
from a compiled table. The two headers compile in either order, but `ov002_duel.h` should come first: after
`ov002_core.h` it reaches the object through a cast, and 6 of 14 tried files then gave other bytes.

## Conversion of overlay 2

1,241 EUR files reached the duel state through inner labels, local structs or hand-made offsets. A script rewrote them
to these members and kept only results with the same bytes and relocations.

| Result | Files |
|---|---|
| Rewritten in full | 1,095 |
| Rewritten in part (an own declaration or a cast is left) | 44 |
| Unchanged: no form with the same bytes, or not understood by the script | 79 |
| Unchanged: stopped after 300 s (021dbf98, 021dcc48) | 2 |
| Put back: the partial result read no better than before | 21 |

Lines in the 1,241 files: 65,768 before, 58,649 after.

24 files had a word of their own for a member that is `unk` here (`value` and numbered names not counted):

| Member | Words before |
|---|---|
| 0x1d80 | `message` 021fc1a0, 021fc3e8, 021fc818, 021fca38; `error` 02258690, 022589c0, 02258d4c, 0226f4dc |
| 0x1d24 | `sub` 022651c4 |
| node `unk2` | `sub` 021b1f20, 021b1fe8, 021b3cb0, 021d8474; `flags` 021b2d4c, 021b3434; `mode` 021c7f48, 02259b4c; `count` 021b27f8; `param` 021de678 |
| node `unk2High` | `amount` 02264f00 |
| record `unk2` | `link` 021b1d84 |
| card `unk15`, `unk17`, `unk19`, `unk20` | `state` 0224aac0; `flag` 0220532c; `active` and `disabled` 02252240 |

All 1,139 changed files were compiled again and compared with `main`: no difference. The EUR ROM has the right SHA-1.

Not run here: the USA and JPN builds.
