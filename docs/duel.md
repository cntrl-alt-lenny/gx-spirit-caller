# How a duel runs · EUR overlay 2

## 1. The field and a turn

[`Ov002_RunDuelFrame`](../src/overlay002/Ov002_RunDuelFrame.c) updates the dialogue, board and effects. [`Ov002_RunDuelStep`](../src/overlay002/Ov002_RunDuelStep.c)
polls any link and runs queued commands. [`Ov002_RunDuelPlayStep`](../src/overlay002/Ov002_RunDuelPlayStep.c) waits for prompts, selections,
requests, summons, actions and chains before checking for a winner.

**Where is the card?** [`Ov002_ResetDuelState`](../src/overlay002/Ov002_ResetDuelState.c) clears [`Ov002Duel`](../include/game/ov002_duel.h).
Its two `Ov002Player` records hold life points, piles and twelve slots each.
An `Ov002Slot` tracks the card, battle position, face-up state, counter, flags and list head.
The [field constants](../include/game/ov002_areas.h) distinguish monster slots
0–4, back row 5–9, Field Spell 10 and player effects 11.
For [`Ov002_GetCardWord`](../src/overlay002/Ov002_GetCardWord.c), **area** 11 means hand. Areas 12–15 are the Fusion Deck,
Deck, Graveyard and removed cards.

**Which copy?** For cards with the same `Ov002CardWord.id`,
[`Ov002_GetCardCopyAt`](../src/overlay002/Ov002_GetCardCopyAt.c) distinguishes copies by `index * 2 + player`.
[`Ov002_AppendCopyEffect`](../src/overlay002/Ov002_AppendCopyEffect.c) uses that key to find the copy's `Ov002CardRecord`.
The `chain` member of a copy or slot heads a list of lasting effects.
[`Ov002_FindEffectNode`](../src/overlay002/Ov002_FindEffectNode.c) follows `Ov002Node.next` to zero, testing effect IDs below kind 6.
For [links](../include/game/ov002_effects.h) of kind 6 upwards,
[`Ov002_RetargetSlotLinks`](../src/overlay002/Ov002_RetargetSlotLinks.c) updates the source side and slot after a move.

### Turn order

[`Ov002_RunTurnStep`](../src/overlay002/Ov002_RunTurnStep.c) calls the current step again if it returns zero. Success clears
`stepState` and advances `turnStep`. [`Ov002_RunLastTurn`](../src/overlay002/Ov002_RunLastTurn.c) takes priority when Last Turn is active.

| Step | Normal path |
|---|---|
| Start | [`Ov002_StartTurn`](../src/overlay002/Ov002_StartTurn.c) waits for the turn display, then checks Gamble and the clock. |
| Draw | [`Ov002_RunDrawPhase`](../src/overlay002/Ov002_RunDrawPhase.c) checks skips and effects, requests one card and records the draw event. |
| Standby | [`Ov002_RunStandbyPhase`](../src/overlay002/Ov002_RunStandbyPhase.c) processes effects, upkeep costs and counters. |
| Main 1 | [`Ov002_RunMainAndBattlePhases`](../src/overlay002/Ov002_RunMainAndBattlePhases.c) offers actions and a choice of Battle or End when allowed. |
| Battle | [`Ov002_RunBattleStep`](../src/overlay002/Ov002_RunBattleStep.c) runs a second step table. [`Ov002_ChooseAttacker`](../src/overlay002/Ov002_ChooseAttacker.c) and [`Ov002_ChooseAttackTarget`](../src/overlay002/Ov002_ChooseAttackTarget.c) select an attacker and a monster or direct attack. |
| Main 2 | [`Ov002_RunMainAndBattlePhases`](../src/overlay002/Ov002_RunMainAndBattlePhases.c) resumes the action loop after Battle unless `endAfterBattle` is set. |
| End | [`Ov002_RunEndPhase`](../src/overlay002/Ov002_RunEndPhase.c) processes the end event, counters and card effects. [`Ov002_EnforceEndPhaseHandLimit`](../src/overlay002/Ov002_EnforceEndPhaseHandLimit.c) requests discards above the limit, normally six. |
| Finish | [`Ov002_FinishTurn`](../src/overlay002/Ov002_FinishTurn.c) queues cleanup. Normally [`Ov002_CommandChangeTurn`](../src/overlay002/Ov002_CommandChangeTurn.c) switches sides, counts the turn and resets both step fields. |

**Inside an attack**, [`Ov002_PayMonsterAttackCost`](../src/overlay002/Ov002_PayMonsterAttackCost.c) and [`Ov002_PaySpellAttackCosts`](../src/overlay002/Ov002_PaySpellAttackCosts.c) handle costs before [`Ov002_ResolveAttackDeclaration`](../src/overlay002/Ov002_ResolveAttackDeclaration.c)
offers responses. [`Ov002_StartDamageStep`](../src/overlay002/Ov002_StartDamageStep.c) reveals a hidden defender. [`Ov002_ResolveDamageCalculation`](../src/overlay002/Ov002_ResolveDamageCalculation.c) calculates
the hits, [`Ov002_ResolveBattleDamage`](../src/overlay002/Ov002_ResolveBattleDamage.c) applies them and [`Ov002_ResolveBattleDestruction`](../src/overlay002/Ov002_ResolveBattleDestruction.c) handles destroyed monsters.
[`Ov002_FinishAttack`](../src/overlay002/Ov002_FinishAttack.c) normally returns to attacker selection.

<div style="page-break-before: always"></div>

## 2. From card number to chain link

[`Ov002_FindEffectRecord`](../src/overlay002/Ov002_FindEffectRecord.c) chooses a table by effect category and searches by card ID.
The tables cover [played Spells and Traps](../src/overlay002/gOv002_Category0Effects.c),
[on-field triggers](../src/overlay002/gOv002_Category1EffectRecords.c),
[off-field triggers](../src/overlay002/gOv002_Category2EffectRecords.c) and
[player-initiated effects](../src/overlay002/gOv002_PlayerStartedEffects.c).
Category 2 normally uses the third table, but event 35 sends it to the first.

### Follow Tribute to The Doomed

Find `0x12f8` in the [Spell and Trap table](../src/overlay002/gOv002_Category0Effects.c). The [`CardEffect`](../include/game/ov002_card_tables.h)
row stores Resolve first. The duel uses these callbacks at different times.

| Question | Callback for this card |
|---|---|
| Fits this slot? | [`Ov002_FitsSlotDestroyMonsterTarget`](../src/overlay002/Ov002_FitsSlotDestroyMonsterTarget.c) requires an occupied monster zone and tests targeting and destruction. |
| Can activate? | [`Ov002_CanActivateWithDiscardCost`](../src/overlay002/Ov002_CanActivateWithDiscardCost.c) checks whether the hand can pay. |
| Start | [`Ov002_StartDiscardCost`](../src/overlay002/Ov002_StartDiscardCost.c) requests one discard. Event 35 skips the cost check and payment. |
| Choose | [`Ov002_ChooseFieldTarget`](../src/overlay002/Ov002_ChooseFieldTarget.c) branches to computer or human target selection. |
| Resolve | [`Ov002_ResolveDestroyTarget`](../src/overlay002/Ov002_ResolveDestroyTarget.c) calls [`Ov002_TryDestroyFirstTarget`](../src/overlay002/Ov002_TryDestroyFirstTarget.c). It checks that the target remains and still fits before trying to destroy it. |

This separation matters when a reply changes the field. [`Ov002_EffectStillFitsSlot`](../src/overlay002/Ov002_EffectStillFitsSlot.c) can call
the same slot test again. Other cards use [`Ov002_ResolveDestroyFittingSlots`](../src/overlay002/Ov002_ResolveDestroyFittingSlots.c) to destroy
every fitting slot at resolution.

**When a choice is needed**, [`Ov002_StartPlayerRequest`](../src/overlay002/Ov002_StartPlayerRequest.c) saves the side, question kind and arguments.
[`Ov002_RunPlayerRequest`](../src/overlay002/Ov002_RunPlayerRequest.c) dispatches kinds 1–23 and waits for queued commands before clearing
the request. For kind 10, [`Ov002_RunEffectTargetRequest`](../src/overlay002/Ov002_RunEffectTargetRequest.c) filters human or computer choices
and records the chosen location and copy.

### Who can reply?

[`Ov002_RecordEvent`](../src/overlay002/Ov002_RecordEvent.c) records events and [`Ov002_RunEventReplies`](../src/overlay002/Ov002_RunEventReplies.c) offers responses.
[`Ov002_TryTriggerEffect`](../src/overlay002/Ov002_TryTriggerEffect.c) can queue a triggered effect. When no chain is running,
[`Ov002_RunChainsAndEvents`](../src/overlay002/Ov002_RunChainsAndEvents.c) checks the field and handles pending effects before event replies.

[`Ov002_StartPendingChain`](../src/overlay002/Ov002_StartPendingChain.c) copies pending effects into the active chain (see [case 3](original-bugs.md) for the full-chain fault).
[`Ov002Chain`](../include/game/ov002_chain_state.h) has room for 32 pending effects and
16 links. Each `Ov002Effect` carries the source, event, copy, targets and a value.

[`Ov002_BuildChain`](../src/overlay002/Ov002_BuildChain.c) runs Start and Choose, dropping failed links. Normally the other
side can answer the latest link first, then that link's player. A reply joins
the chain directly. Two passes, a restriction or the link limit close it.
[`Ov002_ResolveChain`](../src/overlay002/Ov002_ResolveChain.c) works backwards, checking negation and targets. It repeats Resolve
until it returns zero and rechecks the field before taking the link off.

<div style="page-break-before: always"></div>

## 3. Commands, choices and the computer

[`Ov002_QueueCommand`](../src/overlay002/Ov002_QueueCommand.c) appends four 16-bit values to a [256-entry queue](../include/game/ov002_command.h).
Bits 0–11 of the first give the command, bit 15 the side.
[`Ov002_RunCommandQueue`](../src/overlay002/Ov002_RunCommandQueue.c) takes the oldest command and calls [`Ov002_DispatchCommand`](../src/overlay002/Ov002_DispatchCommand.c) again while it stays
active. Dispatch sets `recheckField` for [`Ov002_RecheckFieldEffects`](../src/overlay002/Ov002_RecheckFieldEffects.c).

The [103 commands](../include/game/ov002_command_ids.h) cover turns and chains (1–20),
battle and life points (21–39), summons and effects (40–60), moves and materials
(61–77), hands and piles (78–91), displays, markers and prompts (92–103).

**Watch a draw.** [`Ov002_QueueDrawCards`](../src/overlay002/Ov002_QueueDrawCards.c) sends command 85. [`Ov002_CommandDrawCards`](../src/overlay002/Ov002_CommandDrawCards.c) flags
a failed draw if the Deck is empty. A successful draw uses screen 24 to move the card.
[`Ov002_StartScreenCommand`](../src/overlay002/Ov002_StartScreenCommand.c) has separate screen numbers. [`Ov002_ShowPrompt`](../src/overlay002/Ov002_ShowPrompt.c) uses 49 for a
local message. Screen 50 opens a card list. [`Ov002_UpdateDialog`](../src/overlay002/Ov002_UpdateDialog.c) handles touch or keys.
[`Ov002_IsScreenCommandBusy`](../src/overlay002/Ov002_IsScreenCommandBusy.c) checks whether the dialogue blocks play.

### How the computer chooses

[`Ov002_RunMainAndBattlePhases`](../src/overlay002/Ov002_RunMainAndBattlePhases.c) hands computer play to [`Ov002_AiRunMainAndBattleStep`](../src/overlay002/Ov002_AiRunMainAndBattleStep.c). It repeats a step until success. Resuming in Main 2 starts at 7.

| Steps | Decisions |
|---|---|
| 0–1 | [`Ov002_AiRunOpeningPlays`](../src/overlay002/Ov002_AiRunOpeningPlays.c) tries cards, sets, effects and Special Summons. [`Ov002_AiRunPreBattleSummons`](../src/overlay002/Ov002_AiRunPreBattleSummons.c) considers priority summons and trial battles. |
| 2–6 | [`Ov002_AiRunBattlePreparation`](../src/overlay002/Ov002_AiRunBattlePreparation.c) tries summons, effects and position changes. [`Ov002_AiRunBattlePhase`](../src/overlay002/Ov002_AiRunBattlePhase.c) checks whether to battle. [`Ov002_AiRunSummonOrSetStep`](../src/overlay002/Ov002_AiRunSummonOrSetStep.c) tries a summon or set before preparation and the battle check repeat. |
| 7–8 | [`Ov002_AiRunLateSummonsAndPositions`](../src/overlay002/Ov002_AiRunLateSummonsAndPositions.c) revisits summons, effects and positions. [`Ov002_AiRunClosingPlays`](../src/overlay002/Ov002_AiRunClosingPlays.c) tries closing plays and sets. |

[`Ov002_AiCompareBoards`](../src/overlay002/Ov002_AiCompareBoards.c) awards +2 if its best ATK beats both opposing ATK and DEF maxima,
−2 for the reverse. Otherwise an eligible opposing ATK of
at least 2000 gives −4, else zero. [`Ov002_AiPickSummonForBattle`](../src/overlay002/Ov002_AiPickSummonForBattle.c) favours more simulated damage.
The trial summon must attack with at least 900 ATK. Ties can favour more enemy losses if a friendly monster survives.

[`Ov002_AiEstimateCardStats`](../src/overlay002/Ov002_AiEstimateCardStats.c) reads a face-down monster's actual Level. With flag 8 clear,
usual ATK/DEF estimates are 1200/1000 through Level 4 and 2100/1800 above.
With that bit set it computes the face-up stats. For Exchange, [`Ov002_AiUsesExchange`](../src/overlay002/Ov002_AiUsesExchange.c) calls [`Ov002_AiFindExchangeCard`](../src/overlay002/Ov002_AiFindExchangeCard.c) to test the opposing hand against 25 IDs.
For Ominous Fortunetelling, [`Ov002_ResolveOminousFortunetelling`](../src/overlay002/Ov002_ResolveOminousFortunetelling.c) calls [`Ov002_AiGuessHandCardKind`](../src/overlay002/Ov002_AiGuessHandCardKind.c). It reads the
first half of a closed hand, rounded up, and guesses the rest.

**Wi-Fi duels.** [`Ov002_RunCommandQueue`](../src/overlay002/Ov002_RunCommandQueue.c) sends the eight command bytes as message 7 and
waits for acknowledgement. [`Ov002_ReceiveLinkMessage`](../src/overlay002/Ov002_ReceiveLinkMessage.c) handles commands, events and chain replies.
For a remote choice, [`Ov002_RunPlayerRequest`](../src/overlay002/Ov002_RunPlayerRequest.c) sends the question once and waits for the
answer. [Messages 30 and 31](../include/game/ov002_turn.h) carry the question
kind plus eight 16-bit values and the eight reply values respectively.
