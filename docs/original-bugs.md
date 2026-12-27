# Faults in the original game

**The project keeps every fault because the rebuilt ROM must stay byte-identical.**
Links go to the EUR code unless a case is about USA and JPN. Only case 48 was seen
in the running game, in a player's video of the US version. Everything else was read
from the code and not tried.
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

**49. Declaring a card name leaves a list too long.** For Archfiend's Oath and similar cards
[`Ov002_BuildCardListIndices`](../src/overlay002/Ov002_BuildCardListIndices.c) sets the shared list's count to the number of card names on offer,
which can pass 1,300. The list holds 256. Opening another list or prompt resets the count, but
[`Ov002_CountListableCards`](../src/overlay002/Ov002_CountListableCards.c) starts from the old one, and [`Ov002_AddToCardList`](../src/overlay002/Ov002_AddToCardList.c) writes at that index
without a limit. From 255 on, cards that need a list look unusable. From 256 on, a card is written
outside the list. With exactly 1,345 names it lands on player 0's "could not draw" mark, and
[`Ov002_EvaluatePlayerWinResult`](../src/overlay002/Ov002_EvaluatePlayerWinResult.c) gives the duel to the opponent. Players report sudden losses after
Archfiend's Oath. That this is their cause is likely, not proved.

**50. Morphing Jar #2 can wait forever.** [`Ov002_ResolveMorphingJar2`](../src/overlay002/Ov002_ResolveMorphingJar2.c) counts the monsters before it
returns them to the Deck. [`Ov002_QueueSlotDeparture`](../src/overlay002/Ov002_QueueSlotDeparture.c) removes a face-up Dark Magician of Chaos from
play instead, but it stays in the count. If the Deck runs out before that many monsters are found,
states `0x7e` and `0x7b` call each other without end. The duel stops there. Players report this
freeze.

**51. Swords of Revealing Light can stay forever.** [`Ov002_RunEndPhase`](../src/overlay002/Ov002_RunEndPhase.c) also counts a turn that is
skipped, but destroys the card only on a turn that is not. If the last count falls on a turn
skipped through Gamble, the counter is full and [`Ov002_CanIncreaseSlotCounter`](../src/overlay002/Ov002_CanIncreaseSlotCounter.c) never lets the check
run again. [`Ov002_PassesAttackRestrictions`](../src/overlay002/Ov002_PassesAttackRestrictions.c) ignores Swords with a full counter, so attacks are
possible while the card stays on the field. Players report exactly this. Nightmare's Steelcage and
Big Evolution Pill share the code. [`Ov002_RunStandbyPhase`](../src/overlay002/Ov002_RunStandbyPhase.c) has the same pattern for Different
Dimension Capsule, Dust Barrier, Swords of Concealing Light and Seismic Shockwave.

**52. A Ritual Summon can bring the wrong card.** [`Ov002_CanChooseRitualTribute`](../src/overlay002/Ov002_RitualSpellMatchesMonster.c)
allows the Ritual Monster itself as a tribute if the hand holds two copies, and does not notice that
one is already chosen. With both gone, the summon step gets −1 from [`Ov002_FindInHandById`](../src/overlay002/Ov002_FindInHandById.c) and uses
it as a position. It then reads the word before the hand, which holds the player's flags, as a card.
For Fortress Whale both copies are needed only if its Level is lowered, for example by A Legendary
Ocean. A player reports Penguin Soldier in place of Fortress Whale. That it was this case is not proved.

**53. The Winged Dragon of Ra above 65,536 life points.** [`Ov002_StartOfferEffectModesAndActivate`](../src/overlay002/Ov002_StartOfferEffectModesAndActivate.c)
keeps the payment in 16 bits, while [`Ov002_QueueLoseLifePointsAsCost`](../src/overlay002/Ov002_QueueLoseLifePointsAsCost.c) limits it to 65,535. With 70,000
life points the player pays 65,535 and Ra gains 4,463. So many life points in a real duel were not
traced, and the freeze that players report was not found.

**54. Water Dragon looks at the wrong monster.** [`Ov002_ComputeBattleStats`](../src/overlay002/Ov002_ComputeBattleStats.c) decides whether the
defender loses its ATK bonus by the type and attribute of the attacker. The lines repeat those for the
attacker without changing the player. No pair of cards that shows it was traced.

## Only in USA and JPN

**48. R in the pack shop makes the wrong pack free.** The shop keeps the ordered copies
of each pack, and a working copy of those marks for the selected pack.
[`Ov008_GetTotalPrice`](../src/usa/overlay008/func_ov008_021ad8e8.c) uses the working copy for the selected pack.
[`Ov008_OrderNone`](../src/usa/overlay008/func_ov008_021ace98.c) clears the working copy and the order of the pack
under the cursor, but does not select that pack. The pack that was opened last is
then priced at zero while its order stays, and
[`Ov008_InitOpeningPage`](../src/usa/overlay008/Ov008_OpenPack.c) hands out every ordered copy. EUR
[selects the pack first](../src/overlay008/Ov008_OrderNone.c).

To see it: order one copy of pack A, go back, open pack B, press L and go back, move
to pack C and press R, then buy with X. All copies of B cost nothing. Pack A is needed
because the shop refuses a total of zero. The stock limits the gain, and only one pack
at a time is free. The button on the touch screen is safe:
[`Ov008_TouchPackList`](../src/usa/overlay008/func_ov008_021acef4.c) deselects first.

L has the same fault: [`Ov008_OrderAll`](../src/usa/overlay008/func_ov008_021acdcc.c) also leaves the
other pack selected. With 30 copies of J ordered and one copy of I left, L on I charges for two
packs and hands out 31. With none of J ordered it charges too much. Selling out the shop restocks
it at once (case 70), so the gain can be repeated.

**55. Several duel bonuses can never be paid.** [`Ov002_GetDuelBonusCount`](../src/usa/overlay002/func_ov002_022b0348.c)
reads how the duel was won. The rewards are worked out in the last step of the duel, but
[`Ov002_RunDuelStep`](../src/overlay002/Ov002_RunDuelStep.c) stores that reason only after the last step. Exodia, Destiny Board, Yata-Garasu, Last
Turn, Final Countdown, Victory Dragon and the bonuses for a win by life points therefore count as
not reached. EUR stores the reason earlier, in [`Ov002_CommandShowDuelResult`](../src/overlay002/Ov002_CommandShowDuelResult.c), [`Ov002_CommandLoseDuel`](../src/overlay002/Ov002_CommandLoseDuel.c) and
[`Ov002_FinishTurn`](../src/overlay002/Ov002_FinishTurn.c). In USA and JPN no other instruction writes it. Also, the bonus for the largest
reflected damage uses the total instead.

**56. A duel against yourself.** With the partner spirit whose effect can offer a way out of a duel
(effect 4), the game may ask before a duel. If the player accepts, the map runs
[`Ov011_MeetPerson`](../src/usa/overlay011/func_ov011_021cf318.c) again.
[`Ov011_GetDuelistInPlace`](../src/overlay011/ov011_place_people.c) skips anyone already met, so for a duelist inside a place
it finds nobody and the opponent becomes number 0. [`Duel_RunScene`](../src/main/Duel_RunScene.c) gives number 0
the player's own name and deck. EUR clears the mark in
[`StoryEvent_HandleMeeting`](../src/main/StoryEvent_HandleMeeting.c). Duelists outdoors are not affected.

**57. Treeborn Frog against Barrier Statues.** In EUR [`Ov002_AiAnswerEffectPrompt`](../src/overlay002/Ov002_AiAnswerEffectPrompt.c) makes the computer
decline the Frog when its type or attribute may not be summoned.
[USA and JPN](../src/usa/overlay002/func_ov002_0227dd08.c) lack this check. The Frog is marked as used only when
its owner declines, so [`Ov002_TriggerUnusedStandbyGraveCard`](../src/overlay002/Ov002_TriggerUnusedStandbyGraveCard.c) would offer it again after each failed
summon. The computer's turn might never end. The missing check is certain, the endless turn is not.

**58. Dimitri's information screen names the wrong deck.** For chapters 18–23 his two decks stand in
the opposite order from EUR, and [`Deck_ChooseForPerson`](../src/usa/main/func_020117b0.c) was adapted for duels but not for
[`Ov019_DrawInfo`](../src/overlay019/Ov019_DrawInfo.c), which takes the first. It shows Immortal Magicians, while he uses
Ancient Gear Army in all but one story duel.

**59. Two packs are sold too early.** [`PackShop_GetPacksOnSale`](../src/usa/main/func_020097d4.c) offers Thirst for
Victory and Gravekeeper's Destiny from chapters 11 and 18, the numbers of the first ship's packs. The
second ship only sails from chapter 23, so both are on sale at once. EUR waits for chapters 24 and 32.

**60. The clerk announces the ship too early.** [`Store_ChooseScripts`](../src/usa/main/func_0201a5c0.c) does not check
the chapter. EUR requires chapter 11, when the first ship pack goes on sale. Whether a ship can come
earlier was not traced.

**61. Wrong pictures in the card list.** After the scroll bar has moved the chosen card out of view, Up or
Down jumps back to it. [`Ov006_UpdateListInput`](../src/usa/overlay006/func_ov006_021ba264.c) then loads one row of
pictures instead of all. The other rows can show the wrong cards until the next full reload.

**62. Paging left in the friends list.** [`Ov016_UpdateRoster`](../src/usa/overlay016/func_ov016_021b6534.c) redraws the
names but does not move the scroll bar, so the list returns to the old page while most rows keep the
other names. Erasing then affects the friend at that position, not the name in the row. Paging right
leaves an old name in the last row. USA and JPN do not have case 7.

**63. A puzzle can open as a Shadow Duel.** [`Duel_IsShadowDuel`](../src/usa/main/func_02011730.c) does not exclude
puzzles, so the last story opponent decides which picture [`Ov002_StartOpeningBanner`](../src/overlay002/Ov002_StartOpeningBanner.c) shows. That this
opponent is still set when a puzzle starts was not traced.

**64. An old line in the duel results.** [`Ov002_DrawResultRow`](../src/usa/overlay002/func_ov002_022b1a70.c) steps back to
the first half of a two-line entry before it checks what is already drawn. In lists of 17 lines or more,
scrolling up and down again could leave an old line. The points are not affected.

**65. A Wi-Fi message needs an extra press.** After an error about a friend,
[`Ov004_WaitThenGoToMenu`](../src/usa/overlay004/func_ov004_021d570c.c) waits for A, even if the message was closed by touch. EUR waits
until the message has closed.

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

**66. Submarineroid's direct damage.** The card says that direct damage becomes its original ATK.
[`Ov002_ComputeBattleDamage`](../src/overlay002/Ov002_ComputeBattleDamage.c) has the rule but needs a mark on the player, and [`Ov002_ChooseAttackTarget`](../src/overlay002/Ov002_ChooseAttackTarget.c) sets
such marks only for card `0x1a41` and Cyberdark Edge. No code that sets it for Submarineroid was found. With
raised ATK it would deal the raised amount.

**67. Chain Energy charges for Fusion Materials.** [`Ov002_ResolveFusionSummon`](../src/overlay002/Ov002_ResolveFusionSummon.c) calls [`Ov002_PayChainEnergyCost`](../src/overlay002/Ov002_PayChainEnergyCost.c)
for each material from the hand, after the Spell itself was charged. Polymerization with two materials from the
hand costs 1,500 instead of 500. It could be intended.

**68. Dangerous Machine TYPE-6.** The text says that a 5 destroys one card of the opponent.
[`Ov002_ResolveDangerousMachineTYPE6`](../src/overlay002/Ov002_ResolveDangerousMachineTYPE6.c) accepts only monsters. Without one, a 5 does nothing. The text may be what
is wrong.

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

**69. The daily reset goes too far.** [`SysWork_StartNewDay`](../src/main/SysWork_StartNewDay.c) clears the number of duels
for 95 duelists, but the save data holds 86. The last nine writes clear bits 4–11 of [other words](../include/game/system_work.h),
among them the flags of the pending story event. No visible effect was found.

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
- **70. New stock at once.** [`Ov008_FinishPackShop`](../src/overlay008/Ov008_FinishPackShop.c) orders and delivers new packs on any day once everything is sold out.
- **71. A long duel moves the clock.** [`Ov002_FinishDuelScene`](../src/overlay002/Ov002_FinishDuelScene.c) adds two units of time per turn. [`SysWork_AddTime`](../src/main/SysWork_AddTime.c) stops at the end of the day.
- **72. Another spirit on each visit.** [`Ov011_PlacePeople`](../src/overlay011/ov011_place_people.c) places the duelists again each time an area is entered, so leaving and returning repeats the draw.
- **73. Etoile Cyber.** [`Ov002_GetBattleStatModifier`](../src/overlay002/Ov002_GetBattleStatModifier.c) adds 500 for a direct attack, as the card says, not the reported 600.
