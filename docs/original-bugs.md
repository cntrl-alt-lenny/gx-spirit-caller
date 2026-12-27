# Faults in the original game

**Nothing was tried in the running game. The project keeps every fault because the
rebuilt ROM must stay byte-identical.** These 47 cases concern the EUR version.
Confirmed means the code performs a specific wrong operation. Whether a player can reach it
and see a difference is a separate question. See [how a duel runs](duel.md)
for the turn, chain and command order.

## Confirmed in the code

**1. Dimension Wall reads past the two battle cards.** After the loop,
[`Ov002_RecordBattleDamage`](../src/overlay002/Ov002_RecordBattleDamage.c) uses `events[2].side` to choose the redirected hit's slot.
That word holds the first damage amount. The receiving side still flips.
A wrong slot could affect the hit display in [`Ov002_ResolveDamageCalculation`](../src/overlay002/Ov002_ResolveDamageCalculation.c). No wrong life total is proved.

**2. Fatal Abacus credits Jade Insect Whistle.** [`Ov002_ApplyFatalAbacus`](../src/overlay002/Ov002_ApplyFatalAbacus.c) charges the expected
500 life points per monster but passes the Whistle's ID as the source.
[`Ov002_ChangeLifePoints`](../src/overlay002/Ov002_ChangeLifePoints.c) saves that ID on a lethal hit. The finishing record is wrong.
It is unclear whether the player ever sees that name.

**3. A full chain leaves a duplicate pending.** [`Ov002_StartPendingChain`](../src/overlay002/Ov002_StartPendingChain.c) copies the sixteenth
effect, then breaks before incrementing the number to remove. With 16 pending
it leaves one instead of zero. The sixteenth effect could be offered again.
Reaching 16 through replies alone bypasses this loop. No simultaneous set of
16 pending effects was established.

**4. The computer compares a slot with ATK.** For `0x1523` with the flag clear,
[`Ov002_AiGetCardPositionPreference`](../src/overlay002/Ov002_AiGetCardPositionPreference.c) compares the result of [`Ov002_AiFindWeakestMonster`](../src/overlay002/Ov002_AiFindWeakestMonster.c) with 1100 and 1900. It gets −1 or a slot from
0 to 4, so the first test always wins. The position preference cannot respond
to monster strength here. The English card index is empty for this ID.

**5. Three tributes and a free zone.** When no tribute supplies a reusable
zone, [`Ov002_HasThreeSameTypeTributes`](../src/overlay002/Ov002_HasThreeSameTypeTributes.c) rejects zero from [`Ov002_FindFreeMonsterZone`](../src/overlay002/Ov002_FindFreeMonsterZone.c). Zero is a valid slot and −1
means failure. This could hide a Victory Dragon summon with only slot 0 free,
or offer it on a full field. A legal setup for either outcome remains unproved.

**6. Missing Graveyard card.** [`Ov002_GetGravePositionByWord`](../src/overlay002/Ov002_GetGravePositionByWord.c) returns a one-based position or zero.
[`func_ov002_021d7d0c`](../src/overlay002/func_ov002_021d7d0c.c) accepts zero with `>= 0` and can announce a recovery on a miss.
[`Ov002_CommandMoveCopy`](../src/overlay002/Ov002_CommandMoveCopy.c) checks the source again, so a stale choice might trigger an effect
without moving the card. No way to force that choice was confirmed.

**7. Paging right in the friends list.** [`Ov016_UpdateRoster`](../src/overlay016/Ov016_UpdateRoster.c) draws friend
`n - 1` in row `n + 1`. Scrolling down uses matching indices. Rows 2–6 can
show friends two places earlier. The mistake is in drawing the list.

**8. OK can work without lighting up.** [`Ov005_AddDialogSprites`](../src/overlay005/Ov005_AddDialogSprites.c) uses the
button's top edge as its left edge too. [`Ov005_UpdateDialog`](../src/overlay005/Ov005_UpdateDialog.c) accepts
[x coordinates 104–151](../include/game/ov005_local.h). At a top edge of 120,
a valid tap at x = 110 can miss the highlight.

**9. Three wrong map pictures.** [`Ov011_GetPlayerPicture`](../src/overlay011/Ov011_GetPlayerPicture.c) indexes by the low
four bits of the map colour. [`Ov011_ShowPictureAt`](../src/overlay011/ov011_picture.c) first finds the place.
The script lookup gives picture zero for Light House, the Coliseum for Seven
Spirit Gates and the Haunted Dorm for Dried Well. Whether normal story scenes
use this lookup is unclear.

**10. The rear background misses a hue change.** [`Ov000_ShiftColours`](../src/overlay000/Ov000_ShiftColours.sp1p2.c) returns
when the rear file is present, although it needs that file for the destination.
[`Ov000_UpdateBackground`](../src/overlay000/Ov000_UpdateBackground.c) can request a hue swing while scrolling. The picture
could scroll without changing colour. No particular scene was identified.

**11. The title uses the other screen's layers.** As the logo fades,
[`Ov018_RunTitle`](../src/overlay018/ov018_title.c) takes the second display's mask for both displays. Each should
retain its own unaffected layers. Main-screen sprites might flash briefly
before the graphics reload.

**12. Route cost mixes tiles and pixels.** [`Ov000_SearchRoute`](../src/overlay000/Ov000_SearchRoute.c) converts the
goal for its initial estimate, then passes the pixel goal to [`Ov011_GetStepCost`](../src/overlay011/ov011_walk_grid.c),
which compares it with tile positions. Pixel 160 is near tile 10. The search
may visit tiles in a different order. A longer walk does not follow from this alone.

**13. String length comes from an old pointer.** For a length-prefixed narrow
string, [`__wpformatter`](../src/main/__wpformatter.c) takes the count from `text` after loading the new
argument into `bytes`. It should use that argument's length. A message
could have the wrong length. No game message using this format was found.

**14. Hexadecimal overflow tests the decimal exponent.** [`__strtold`](../src/main/__strtold.c) updates
`hexexponent` but compares `exponent` with 32767. A later range check catches
many excessive values. An extreme number might be misread, with no known
player input that reaches this path.

**15. Two colour effects subtract the wrong value.** [`Ov000_ShiftColours`](../src/overlay000/Ov000_ShiftColours.sp1p2.c) and
[`Ov000_TurnHue`](../src/overlay000/Ov000_TurnHue.sp1p2.c) use the same [component expansion](../include/game/ov000_story.h).
It needs `(v << 20) - (v << 12)` before division by 31. The original EUR
instructions instead subtract one register for all three components
(`r11` at `021af910`, `r10` at `021afb9c`). Hue changes may show inaccurate
colours. The exact shades are unknown.

**41. Celestial Transformation uses a count as a hand position.** With Soitsu face up,
[`Ov002_AiPickTarget`](../src/overlay002/Ov002_AiPickTarget.c) uses the
[number of copies of Doitsu](../src/overlay002/Ov002_CountInHand.c) as a hand index.
One copy makes it test the second card, wherever Doitsu is. If Aitsu is
also face up, a [search for Koitsu](../src/overlay002/Ov002_FindInHandById.c)
overrides that choice. The target still has to pass the filter.

**42. Card `0x1523` compares a slot with attack values.** With `faceUp` clear,
[`Ov002_AiGetCardPositionPreference`](../src/overlay002/Ov002_AiGetCardPositionPreference.c)
tests whether the [weakest monster's slot](../src/overlay002/Ov002_AiFindWeakestMonster.c)
is at most 1100 or at least 1900. Slots 0–4 and the missing result of −1
all pass the first test. This branch always favours attack.

**43. The computer rejects Obelisk's effect.**
[`Ov002_AiUsesObeliskTheTormentor`](../src/overlay002/Ov002_AiUsesObeliskTheTormentor.c)
applies `!` to the monster count before comparing it with three.
Both possible results, zero and one, are below three. The function always
returns zero before it considers the opponent's monsters.

## Likely faults

**16. Abyss Soldier and Fusion Sword Murasame Blade.** [`Ov002_FitsSlotDestructibleCardTarget`](../src/overlay002/Ov002_FitsSlotDestructibleCardTarget.c) calls
[`func_ov002_021c2084`](../src/overlay002/func_ov002_021c2084.c) to test destruction. That excludes
the active, equipped sword. [`Ov002_ResolveReturnTargetToHand`](../src/overlay002/Ov002_ResolveReturnTargetToHand.c) rechecks before returning a card.
The sword protects against destruction. A player may be unable to
return a legal target.

**17. Next to be Lost searches the Fusion Deck.** [`Ov002_ListCardsForSameNameDeckOrExtra`](../src/overlay002/Ov002_ListCardsForSameNameDeckOrExtra.c) searches both
decks by name. [`Ov002_ResolveNextToBeLost`](../src/overlay002/Ov002_ResolveNextToBeLost.c) can send a spare Fusion to the Graveyard without
shuffling. The wording suggests the main Deck. [`Ov002_ResolveGenerationShift`](../src/overlay002/Ov002_ResolveGenerationShift.c) explicitly stops
on a Fusion, but the intended scope of the first card remains uncertain.

**18. Card `0x14fd` inspects side 1.** [`Ov002_ResolveInspectAndReorderDeckTop`](../src/overlay002/Ov002_ResolveInspectAndReorderDeckTop.c) uses the low bit of the
card ID for the computer's monster test, then reorders the acting player's
Deck. A computer on side 0 could base its choice on the opponent's top card.
That setup is unproved and the English index has no name for the card.

**19. Stopping a sound asks to play it.** For ordinary sound effects,
[`Ov000_CmdStopSE`](../src/overlay000/Ov000_CmdStopSE.c) makes the same play request as [`Ov000_CmdPlaySE`](../src/overlay000/Ov000_CmdPlaySE.c).
The script likely meant to stop the sound or let it finish. The sound could
restart, though a second request might be inaudible.

**20. Two hits can share one displayed amount.** [`Ov002_ResolveDamageCalculation`](../src/overlay002/Ov002_ResolveDamageCalculation.c) overwrites the
display amount for each hit on the same side and slot. [`Ov002_ResolveBattleDamage`](../src/overlay002/Ov002_ResolveBattleDamage.c) processes
both hits. If two hits reach the same slot after redirection, the display
could show 500 for a loss of 1000. The full sequence remains unproved.

## Open questions

**35. Spare bits in four battle events.** [`Ov002_ResolveDamageCalculation`](../src/overlay002/Ov002_ResolveDamageCalculation.c) and [`Ov002_TriggerAfterDamageEffects`](../src/overlay002/Ov002_TriggerAfterDamageEffects.c) set 18
bits of a [flip event](../include/game/ov002_battle.h). [`Ov002_ResolveBattleDamage`](../src/overlay002/Ov002_ResolveBattleDamage.c) and
[`Ov002_ApplyBattleDamage`](../src/overlay002/Ov002_ApplyBattleDamage.c) set 26 and 27 bits of damage events. Each passes a whole word.
Readers may ignore the rest. No effect or remote result depending on those
bits was found.

**36. Destruction order differs by side.** [`Ov002_ResolveBattleDestruction`](../src/overlay002/Ov002_ResolveBattleDestruction.c) posts the attacker's
departure before checking the defender's reaction. It can check the attacker's
reaction before posting the defender's departure. This could change trigger
order or implement the intended priority. No conflicting pair of effects is known.

**37. Some screen requests do nothing.** [`Ov002_StartScreenCommand`](../src/overlay002/Ov002_StartScreenCommand.c) has no display case for
15, 38, 54 or 62–74. For example, [`Ov002_CommandCancelBattleDamage`](../src/overlay002/Ov002_CommandCancelBattleDamage.c) already cancels damage before
requesting 15. A missing animation is possible, but the requests could be
unused notices. No stalled duel was established.

**38. An empty display update.** [`Ov002_UpdateDuelStatus`](../src/overlay002/Ov002_UpdateDuelStatus.c) calls [`func_ov002_022b3434`](../src/overlay002/func_ov002_022b3434.c), which tests two
fields and returns on every path without drawing. It could be an unused
hook. There is no evidence of a missing graphic.

**39. Unmapped connection errors.** [`DwcFriends_CheckBuddyResult`](../src/main/DwcFriends_CheckBuddyResult.legacy_sp3.c) and [`DwcMatch_CheckGpResult`](../src/main/DwcMatch_CheckGpResult.legacy_sp3.c) accept zero as
success and translate results 1–4. A different result could report an
unrelated error. No caller is known to exceed that range, so the mapping
may be complete.

**40. Time plus an address.** [`func_02044cb8`](../src/main/func_02044cb8.legacy_sp3.c) sometimes adds a function's address
to the seconds used for a seed. A changing tick count might have been
intended, but a fixed offset also fits. No visible problem was identified.

**44. A missing slot can give a negative shift.**
[`Ov002_AiChooseEffectTarget`](../src/overlay002/Ov002_AiChooseEffectTarget.c)
passes −1 for the slot to skip. [The mask calculation](../src/overlay002/Ov002_AiPickFittingMonsterExcept.c)
then shifts by −1 for player zero and 15 for player one. The negative shift
is undefined in C. No wrong target was established in EUR.

**45. Player bits shift into the sign bit.**
[`func_ov002_022921e0`](../src/overlay002/func_ov002_022921e0.c) and
[`Ov002_AiUsesMetamorphosis`](../src/overlay002/Ov002_AiUsesMetamorphosis.c)
shift a promoted 16-bit location left by 31 before converting to unsigned.
The matching build extracts the low bit. The C expression is unsafe to
port, with no evidence that EUR chooses the wrong player.

**46. Hidden timer digits.** [`Ov002_DrawDuelTimers`](../src/overlay002/Ov002_DrawDuelTimers.c)
reads `blink` without setting it when all four digits are hidden. It draws
none of them and resets `blink` before drawing the second timer. No visible
effect was found.

**47. Spirit number zero.** [`Ov002_UpdateDuelResults`](../src/overlay002/Ov002_UpdateDuelResults.c)
subtracts one from the five-bit spirit number before checking it. Zero
would put the index outside the array. The reward step checks for zero
before assigning spirit experience. No invalid write was established.

## Reports explained by the code · no fault found

- **21. Summon score.** [`Ov002_AiCountInfernoRecklessSummonChoices`](../src/overlay002/Ov002_AiCountInfernoRecklessSummonChoices.c) leaves the count from [`Ov002_CountListableCards`](../src/overlay002/Ov002_CountListableCards.c) in the return register despite the recovered `void` declaration.
- **22. Puzzle start.** [`Ov002_LoadPuzzleDuel`](../src/overlay002/Ov002_LoadPuzzleDuel.c) announces Standby. [`Ov002_RunDuelStep`](../src/overlay002/Ov002_RunDuelStep.c) resets the step state so [`Ov002_RunMainAndBattlePhases`](../src/overlay002/Ov002_RunMainAndBattlePhases.c) enters Main 1.
- **23. Drillroid.** [`Ov002_StartDamageStep`](../src/overlay002/Ov002_StartDamageStep.c) flips the defender before testing Drillroid's effect.
- **24. Shop sprites.** [`Ov008_FinishPackShop`](../src/overlay008/Ov008_FinishPackShop.c) frees allocation groups, including the set skipped by [`Ov008_FreeSprites`](../src/overlay008/Ov008_FreeSprites.c).
- **25. Credits.** [`Ov021_FreeTexts`](../src/overlay021/Ov021_FreeTexts.c) reclaims the group containing the list from [`Ov021_InitPairGame`](../src/overlay021/Ov021_InitPairGame.c).
- **26. Walking grid.** [`Ov011_InitGrid`](../src/overlay011/ov011_walk_grid.c) clears the pointer on the first release, making the second harmless.
- **27. Shop cursor.** [`Ov008_UpdatePackList`](../src/overlay008/Ov008_UpdatePackList.c) adds `0xffff` to a nonzero column. The eight-bit field drops the carry, moving left one place.
- **28. Named ally.** All three table IDs using [`Ov002_CanActivateSummonWithNamedAlly`](../src/overlay002/Ov002_CanActivateSummonWithNamedAlly.c) supply the required value when read.
- **29. Weaker summon.** [`Ov002_AiPickMonsterToSummonOrSet`](../src/overlay002/Ov002_AiPickMonsterToSummonOrSet.c) allows a later qualifying card to win. It need not maximise power.
- **30. Hidden information.** [`Ov002_AiEstimateCardStats`](../src/overlay002/Ov002_AiEstimateCardStats.c) and [`Ov002_AiGuessHandCardKind`](../src/overlay002/Ov002_AiGuessHandCardKind.c) explicitly use hidden levels and some hand contents in estimates.
- **31. Shared number.** [`Ov002_EndBattlePhase`](../src/overlay002/Ov002_EndBattlePhase.c) uses a shared change-to-defence marker for several monsters.
- **32. Satellite Cannon.** [`Ov002_ComputeBattleDamage`](../src/overlay002/Ov002_ComputeBattleDamage.c) checks Level 7 or below. The local name `attr` in [`Ov002_ComputeBattleStats`](../src/overlay002/Ov002_ComputeBattleStats.c) is misleading.
- **33. Blending.** [`Ov000_StopBrightnessEffect`](../src/overlay000/Ov000_StopBrightnessEffect.c) clears brightness modes 2 and 3 only.
- **34. Markers.** [`Ov002_CommandSeekMarker`](../src/overlay002/Ov002_CommandSeekMarker.c) skips its search because [`func_ov002_0229cd54`](../src/overlay002/ov002_0229cd54.c) always reports completion.
