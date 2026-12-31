# Faults in the original game

**The project keeps every fault because the rebuilt ROM must stay byte-identical.**
Links go to the EUR code unless a case is about USA and JPN. Only case 48 was seen
in the running game, in a player's video of the US version. Everything else was read
from the code and not tried. Where a case says that players report something, the report came from a forum,
blog or wiki, and the link to the code is our reading.
Confirmed means the code performs a specific wrong operation. Whether a player can reach it
and see a difference is a separate question. See [how a duel runs](duel.md)
for the turn, chain and command order. Cases 322 to 454, cards that
differ from their text, have [a page of their own](original-card-bugs.md).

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
[`Ov002_ReturnGraveCardToHandOrExtra`](../src/overlay002/Ov002_ReturnGraveCardToHandOrExtra.c) accepts zero with `>= 0` and can announce a recovery on a miss.
[`Ov002_CommandMoveCopy`](../src/overlay002/Ov002_CommandMoveCopy.c) checks the source again, so a stale choice might trigger an effect
without moving the card. No way to force that choice was confirmed.

**7. Paging right in the friends list.** [`Ov016_UpdateRoster`](../src/overlay016/Ov016_UpdateRoster.c) draws friend
`n - 1` in row `n + 1`. Scrolling down uses matching indices. Rows 2–6 can
show friends two places earlier. The mistake is in drawing the list.

**8. OK can work without lighting up.** [`Ov005_AddDialogSprites`](../src/overlay005/Ov005_AddDialogSprites.c) uses the
button's top edge as its left edge too. [`Ov005_UpdateDialog`](../src/overlay005/Ov005_UpdateDialog.c) accepts
[x coordinates 104–151](../include/game/ov005_local.h). At a top edge of 120,
a valid tap at x = 110 can miss the highlight.

**9. Three wrong map pictures.** [`Ov011_GetMapLocationPicture`](../src/overlay011/Ov011_GetMapLocationPicture.c) indexes by the low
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
goal for its initial estimate, then passes the pixel goal to [`Ov011_GetStepCost`](../src/overlay011/ov011_grid.cpp),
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
also face up, a [search for Koitsu](../src/overlay002/Ov002_FindInHandByName.c)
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
[`Ov002_BuildCardListIndices`](../src/overlay002/Ov002_BuildCardListIndices.c) sets the shared list's count to
the number of card names on offer, which can pass 1,300. The list holds 256. Opening another list or prompt
resets the count, but [`Ov002_CountListableCards`](../src/overlay002/Ov002_CountListableCards.c) starts from the
old one, and [`Ov002_AddToCardList`](../src/overlay002/Ov002_AddToCardList.c) writes at that index without a
limit. From 255 on, cards that need a list look unusable. From 256 on, a card is written outside the list.
Archfiend's Oath offers one name for each card obtained that is not a Fusion Monster. With exactly 1,345 names
it lands on player 0's "could not draw" mark, and
[`Ov002_EvaluatePlayerWinResult`](../src/overlay002/Ov002_EvaluatePlayerWinResult.c) gives the duel to the
opponent. Players report sudden losses after Archfiend's Oath. That this is their cause is likely, not proved. A
bigger collection reaches the fourth Spell & Trap Zone of the same player: with 1,389 names, the most without
trades or cards given out over wireless, it is the card itself, and with all 1,393 its marks for being switched
off. Players also report that Convulsion of Nature does nothing beside the Oath and that Giant Trunade cannot
return it. A stray mark would explain both, but that depends on the card written and was not proved either.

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

**52. A Ritual Summon can bring the wrong card.**
[`Ov002_CanChooseRitualTribute`](../src/overlay002/Ov002_RitualSpellMatchesMonster.c) allows the Ritual Monster
itself as a tribute if the hand holds two copies, and does not notice that one is already chosen. With both
gone, the summon step gets −1 from [`Ov002_FindInHandByName`](../src/overlay002/Ov002_FindInHandByName.c) and uses
it as a position. It then reads the word before the hand, which holds the player's flags, as a card. For
Fortress Whale both copies are needed only if its Level is lowered, for example by A Legendary Ocean. A player
reports Penguin Soldier in place of Fortress Whale. That it was this case is not proved. The same function
compares a face-down monster with the wrong player. With Soul Exchange, the opponent's monster can then only be
chosen after the player's own face-down one.

**53. The Winged Dragon of Ra above 65,536 life points.** [`Ov002_StartOfferEffectModesAndActivate`](../src/overlay002/Ov002_StartOfferEffectModesAndActivate.c)
keeps the payment in 16 bits, while [`Ov002_QueueLoseLifePointsAsCost`](../src/overlay002/Ov002_QueueLoseLifePointsAsCost.c) limits it to 65,535. With 70,000
life points the player pays 65,535 and Ra gains 4,463. So many life points in a real duel were not
traced, and the freeze that players report was not found.

**54. Water Dragon looks at the wrong monster.** [`Ov002_ComputeBattleStats`](../src/overlay002/Ov002_ComputeBattleStats.c) decides whether the
defender loses its ATK bonus by the type and attribute of the attacker. The lines repeat those for the
attacker without changing the player. No pair of cards that shows it was traced.

**74. Pineapple Blast can ask for ever.**
[`Ov002_ResolvePineappleBlast`](../src/overlay002/Ov002_ResolvePineappleBlast.c) asks the opponent for monsters
until both sides have the same number.
[`Ov002_FilterRequestPlayerMonster`](../src/overlay002/Ov002_FilterRequestPlayerMonster.c) accepts any monster,
also a face-up Elemental Hero Wildheart, which Trap Cards cannot destroy. The computer leaves out a list of
special monsters and gives the one whose higher value of ATK and DEF is lowest
([`Ov002_AiPickWeakNonPrioritySlot`](../src/overlay002/Ov002_AiPickWeakNonPrioritySlot.c)). If that is Wildheart
and another monster can still be destroyed, the same request repeats without end. A human opponent can pick
another monster.

**75. Samsara puts Tokens and Fusion Monsters into the main Deck.**
[`Ov002_QueueSlotDeparture`](../src/overlay002/Ov002_QueueSlotDeparture.c) sends, while Samsara is active, every
monster tributed from the field for a Ritual Summon to the Deck.
[`Ov002_TributeHandCard`](../src/overlay002/Ov002_TributeHandCard.c) does make an exception for Fusion Monsters.
When such a card is drawn, [`Ov002_AddToHand`](../src/overlay002/Ov002_AddToHand.c) refuses a Token and moves a
Fusion Monster to the Fusion Deck, so the draw is lost.

**76. Monster Gate and Reasoning check one player and summon for another.**
[`Ov002_ResolveMonsterGate`](../src/overlay002/Ov002_ResolveMonsterGate.c) and
[`Ov002_ResolveReasoning`](../src/overlay002/Ov002_ResolveReasoning.c) test the zones and summons of the player
who used the card, then summon to the side of the card's owner. The two differ for a Parasite Paracide that the
opponent put into the Deck. If the owner has no free zone, nobody gets the monster. The choice of side alone
could be intended.

**77. Bubble Crash looks at the wrong player's cards.** Once a player's hand is empty,
[`Ov002_ResolveBubbleCrash`](../src/overlay002/Ov002_ResolveBubbleCrash.c) asks
[`Ov002_FitsSlotOtherOwnAffectedCard`](../src/overlay002/Ov002_FitsSlotOtherOwnAffectedCard.c) whether there is
a card on the field to send. It counts only cards of the player who used the trap. If the trap is that player's
only card on the field, the opponent can keep more than five.
[`Ov002_ResolveSpatialCollapse`](../src/overlay002/Ov002_ResolveSpatialCollapse.c) has the same test, but needs
another card in the chain to get above five. That was not traced in full.

**78. Major Riot ignores a ban on Special Summons.**
[`Ov002_ResolveMajorRiot`](../src/overlay002/Ov002_ResolveMajorRiot.c) joins two permissions with "or". The
second, [`Ov002_LacksSetBlockingPlayerEffect`](../src/overlay002/Ov002_LacksSetBlockingPlayerEffect.c), is true unless one
certain effect is on the player, so the first hardly matters. A player whose own Jam Breeding Machine forbids it
can still Special Summon from the hand.

**79. Judgment of Anubis deals damage for a monster that stays.**
[`Ov002_ResolveJudgmentOfAnubis`](../src/overlay002/Ov002_ResolveJudgmentOfAnubis.c) does not look at the result
of the destruction and always deals damage equal to the target's ATK. Exodia Necross can be chosen, although
Trap Cards cannot destroy it.
[`Ov002_ResolveDestroyAndDamageBoth`](../src/overlay002/Ov002_ResolveDestroyAndDamageBoth.c), for Ring of
Destruction, does look at the result.

**80. A skipped Standby Phase loses a card for good.** The marks of Sealed Gold Coffer and Lightforce Sword run
out in the turn in which the card is due. [`Ov002_RunStandbyPhase`](../src/overlay002/Ov002_RunStandbyPhase.c)
returns the card only if the phase is not skipped, and
[`Ov002_ExpireTurnEffects`](../src/overlay002/Ov002_ExpireTurnEffects.c) then deletes the mark.
[`Ov002_CanActivateFutureFusion`](../src/overlay002/Ov002_CanActivateFutureFusion.c) needs such a mark too, so
the Fusion Monster never comes. The player who is due the card can skip the phase with Solomon's Lawbook.
[`Ov002_UpdateViserDes`](../src/overlay002/Ov002_UpdateViserDes.c) lets go of its target without destroying it
if the third count falls on a skipped phase, and [`Ov002_RunEndPhase`](../src/overlay002/Ov002_RunEndPhase.c)
does not destroy the monster marked by Steel Scorpion if the last count falls on a skipped turn. This is the
family of case 51.

**81. Time Machine looks for room on the wrong side.**
[`Ov002_CanActivateTimeMachine`](../src/overlay002/Ov002_CanActivateTimeMachine.c) needs a free zone on the side
of the destroyed monster, while [`Ov002_ResolveTimeMachine`](../src/overlay002/Ov002_ResolveTimeMachine.c) also
needs one on the side of the player who used the card. A player with five monsters can use it for a monster of
the opponent and gets nothing.

**82. Beast Soul Swap forgets the owner.**
[`Ov002_ResolveBeastSoulSwap`](../src/overlay002/Ov002_ResolveBeastSoulSwap.c) looks for the returned monster
only in the hand of the player who used the card. A borrowed monster goes back to its owner, who should then
summon by the text. Nobody does.

**83. Level Down!? tests a card in the wrong Graveyard.**
[`Ov002_ListCardsForLevelDown`](../src/overlay002/Ov002_ListCardsForLevelDown.c) goes through the Graveyard of
the monster's owner, but takes the test for a proper earlier summon from the same place in the user's own
Graveyard. For a monster owned by the opponent it can refuse a valid card or offer a wrong one.
[`Ov002_ListCardsForLevelModulation`](../src/overlay002/Ov002_ListCardsForLevelModulation.c) uses one Graveyard
for both.

**84. The Puppet Magic of Dark Ruler accepts too few Levels.**
[`Ov002_FitsSlotOwnLevelSumOrGroupExclusion`](../src/overlay002/Ov002_FitsSlotOwnLevelSumOrGroupExclusion.c)
also counts monsters that are already chosen when it asks whether the sum can still be reached.
[`Ov002_ResolveThePuppetMagicOfDarkRuler`](../src/overlay002/Ov002_ResolveThePuppetMagicOfDarkRuler.c) then
stops when nothing fits and summons without a check that the sum is complete. With monsters of Level 2, 4 and 6,
choosing first the 2 and then the 4 is enough for a Level 8 Fiend.

**85. Big Burn ignores Kycoo the Ghost Destroyer.** Neither
[`Ov002_CanActivateBigBurn`](../src/overlay002/Ov002_CanActivateBigBurn.c) nor
[`Ov002_ResolveBigBurn`](../src/overlay002/Ov002_ResolveBigBurn.c) calls
[`Ov002_CanRemoveFromGrave`](../src/overlay002/Ov002_CanRemoveFromGrave.c), where the ban on removing cards from
a Graveyard is tested. Many other cards do.

**86. Mucus Yolk counts two hits as one.** Every hit leaves a mark, but
[`Ov002_StandbyMucusYolk`](../src/overlay002/Ov002_StandbyMucusYolk.c) only asks whether there is one and adds
1000 ATK once. Two hits before the same Standby Phase should give 2000.

**87. Riryoku drops the last digit.** [`Ov002_ResolveRiryoku`](../src/overlay002/Ov002_ResolveRiryoku.c) divides
the halved ATK by 10 to store it. Half of 1950 becomes 970 instead of 975.

**88. Two Fusion Monsters cannot be Fusion Summoned.** Both materials of Crimson Sunbird and of Fiend Skull
Dragon are missing from the game.
[`Ov002_MatchFusionMaterialCard`](../src/overlay002/Ov002_MatchFusionMaterialCard.c) accepts one substitute at
most, and [`Card_AllowsFusionSubstitute`](../src/main/Card_AllowsFusionSubstitute.c) allows none for Fiend Skull Dragon. Packs contain both
monsters. Labyrinth Tank and The Last Warrior from Another Planet lack one material and need a substitute. Cards
that bring out a Fusion Monster in another way were not checked.

**89. A tenth copy is paid for and lost.** [`Card_Give`](../src/main/Card_Give.c) stops at nine copies without
telling the caller. [`Ov009_UpdateDialog`](../src/overlay009/Ov009_UpdateDialog.c) takes the price of the
password machine first, [`Ov004_FinishTrade`](../src/overlay004/Ov004_FinishTrade.c) the player's own card in a
trade, and [`Ov004_FinishOldGameTrade`](../src/overlay004/Ov004_FinishOldGameTrade.c) the price of a card from
the older game. No earlier check was found.

**90. The mail after 30 duels can be missed.** [`Mail_CheckThirtyDuels`](../src/main/Mail_CheckThirtyDuels.c)
sends it at exactly 30 duels with a duelist. Its only caller,
[`Story_PrepareScript`](../src/main/Story_PrepareScript.c), runs it after ordinary duels, but story duels count
too. If the thirtieth is a story duel, the mail never comes. [`Mail_Add`](../src/main/Mail_Add.c) gives title 10
only when every mail has arrived.

**91. With two presents due, the clerk does not announce the first.**
[`Store_ChooseScripts`](../src/main/Store_ChooseScripts.c) gives a card for each 5,000 points spent with the
same clerk (clerks 2 and 3 share one total). [`Ov013_UpdateAcademy`](../src/overlay013/Ov013_UpdateAcademy.c)
calls it again before each message. With one present due the message is right. With 10,000 points saved up, the
second call gives the second card before the first message, so the player gets both cards but hears the second
name twice.

**92. Removing a mark can hide a card in the deck editor.**
[`Ov006_RunListRequest`](../src/overlay006/Ov006_RunListRequest.c) rebuilds a list that is filtered by mark, but
keeps the scroll position. [`Ov006_UpdateListInput`](../src/overlay006/Ov006_UpdateListInput.c) corrects it only
while the list still scrolls. If five rows become four at the bottom of the list, the first row is out of reach
until the list is sorted, filtered, jumped through, switched with SELECT or opened again.

**99. The rarity of a pack is known before it is bought.**
[`Pack_DrawRarities`](../src/main/Pack_DrawRarities.c) decides on the first visit of a day which copy holds
which rarity: in each ten, seven rare, two super rare and one ultra rare fifth card (other shares with one of
the spirits). [`Ov008_LoadPacks`](../src/overlay008/Ov008_LoadPacks.c) keeps them for that day,
[`Ov008_FinishPackShop`](../src/overlay008/Ov008_FinishPackShop.c) puts them into the saved game, and
[`Ov008_TakeCopyRarity`](../src/overlay008/Ov008_TakeCopyRarity.c) goes by the place on the page. The bed can
save without ending the day. So a player can visit the shop, save, buy ten copies, note the places of the best
ones, switch off without saving and buy only those. Which card of that rarity comes out is drawn again each time
([`Ov008_DealCards`](../src/overlay008/Ov008_DealCards.c)). The code is the same in EUR, USA and JPN.

**101. A "%" in the name of a deck or recipe.**
[`Ov006_CloseDeckNameEntry`](../src/overlay006/ov006_deck_edit.c) and `Ov006_CloseRecipeNameEntry` hand the
typed name to [`sprintf`](../src/main/sprintf.c) as the pattern, with no values for it. The keyboard's page of
signs has "%" in every language but Japanese, whose own sign is harmless. "100% dark" becomes "100 2ark",
because "% d" asks for a number. "100% spell" asks for a text and reads it from address 2, which lies outside
the memory the game opens, so the game should stop with the changes unsaved. A width such as "%40d" writes 40
characters into a name of 25, over the number of cards behind it. [`Recipe_Save`](../src/main/Recipe_Save.c)
stores that at once, and the next start throws the recipe away
([`Save_ReadRecipe`](../src/main/Save_ReadRecipe.c)). "100%", "100%!" and "100% Deck" stay right. The same calls
are in USA and JPN.

**102. A sleeping spirit can be worn.** In the closet, the entry under the cursor is put on at once
([`Ov017_TryChoice`](../src/overlay017/Ov017_TryChoice.c)), but not while the scroll bar is held. On B,
[`Ov017_PressListButton`](../src/overlay017/Ov017_PressListButton.c) puts the old spirit back only if the entry
under the cursor is a different one, and does not look at what is worn. Only OK checks that a spirit is awake
and sends the old one to rest. That needs six spirits or more, and the two not further apart in the list than
their number less five. Touch the sleeping spirit, lift the stylus, hold the scroll bar and move the list until
the spirit worn before is under the cursor, and press B while still holding. The sleeping spirit stays on and is
saved, and the old one needs no rest.

**103. "Reset Deck" forgets the first deck.** Opening a list of recipes packs the changed deck
([`Ov006_KeepDeck`](../src/overlay006/Ov006_KeepDeck.c)). Leaving the list writes that pack over the deck as it
was at the start ([`Ov006_RestoreDeck`](../src/overlay006/Ov006_RestoreDeck.c)), the only copy used by
[`Ov006_RunRecipeRequest`](../src/overlay006/Ov006_RunRecipeRequest.c) for a reset. The saved game still has the
first deck, but it is not read. So after a look at the recipes, "Reset Deck" keeps the changes, and after
loading a recipe it gives that recipe.

**104. Taking a card out of a list that is not shown.**
[`Ov006_MoveSelectedCard`](../src/overlay006/Ov006_MoveSelectedCard.c) asks how many copies are left at the
place the card came from, but looks at that place in the list on the page instead of the list the card leaves.
Unless that number is one, the scroll position is not corrected. If the deck shrinks from 41 cards to 40 that
way, from the trunk's page and with the deck shown as pictures and scrolled to the end, its first row is out of
reach, as in case 92. Another tab does not help, putting a card back does.

**105. Most attack traps cannot answer a second attack in a row.** For Black Luster Soldier - Envoy of the
Beginning, Element Dragon and Ruin, Queen of Oblivion,
[`Ov002_FinishAttack`](../src/overlay002/Ov002_FinishAttack.c) starts the second attack with the mark of a
repeated one, meant for an attack that has to choose again.
[`Ov002_ResolveAttackDeclaration`](../src/overlay002/Ov002_ResolveAttackDeclaration.c) then reports it with the
value 0, which [`Ov002_CanActivateOnOpposingAttack`](../src/overlay002/Ov002_CanActivateOnOpposingAttack.c) and
[`Ov002_CanActivateTargetAttacker`](../src/overlay002/Ov002_CanActivateTargetAttacker.c) refuse. Mirror Force,
Sakuretsu Armor, Magic Cylinder, Negate Attack, Draining Shield, Dimension Wall and others cannot be played.
[`Ov002_PaySpellAttackCosts`](../src/overlay002/Ov002_PaySpellAttackCosts.c) also treats the attack as paid, so
Toll and Gravekeeper's Servant take nothing. This holds for both players.

**106. Two upkeep cards look at the same life points.** Skull Archfiend of Lightning and Degenerate Circuit each
cost 500 life points in the Standby Phase, or are destroyed.
[`Ov002_RunStandbyPhase`](../src/overlay002/Ov002_RunStandbyPhase.c) tests all of them in one go, and the
payments are only carried out afterwards. With two of them and 500 to 999 life points both tests pass, both are
paid, and the player loses the duel instead of one card. At exactly 500 one card is enough. Pandemonium lifts
the cost of the Archfiend only. Cards such as Messenger of Peace are paid one after the other, and only with
life points to spare.

**107. Last Turn can start with an old mark.**
[`Ov002_ChooseAttacker`](../src/overlay002/Ov002_ChooseAttacker.c) clears the mark of a repeated attack for
ordinary attacks, but not for the battle of Last Turn. If the last attack before it had the mark,
[`Ov002_ChooseAttackTarget`](../src/overlay002/Ov002_ChooseAttackTarget.c) asks whether to go on. If the
attacker, the opponent of the player of Last Turn, says no, both monsters stay and the duel is a draw. This
needs a rare order of events.

**108. Rows that cannot be chosen in a list of consoles.** The lists of consoles and of Wi-Fi friends keep five
rows in memory, at the row number modulo 5 ([`Ov004_DrawConsole`](../src/overlay004/Ov004_DrawConsole.c),
[`Ov004_DrawFriend`](../src/overlay004/Ov004_DrawFriend.c)). The test whether a row is free uses modulo 4
([`Ov004_ReadConsoles`](../src/overlay004/Ov004_ReadConsoles.c),
[`Ov004_ReadFriends`](../src/overlay004/Ov004_ReadFriends.c)). With five entries, the last is judged by an empty
place and the A Button does nothing. The stylus works only on the top of the row, before the list is scrolled
down to it, and only if the first entry is free. The last of six, seven or eight entries has the same trouble.
In longer lists another row decides whether the last can be chosen.

**109. The deciding duel of a Wi-Fi match is lost.** A Wi-Fi match against an opponent found by the search has
40 minutes. If it is level after that, or after three duels, [`Duel_RunScene`](../src/main/Duel_RunScene.c) asks
for a short extra duel. On the way it passes through the Wi-Fi menu again, where
[`Ov004_CloseWifiScene`](../src/overlay004/Ov004_CloseWifiScene.c) sets the kind of duel anew and knows only
single duel and match. A match between friends has no limit and ends in a draw instead. A normal duel follows,
and if the time had run out it has no limit any more. After three duels
[`Ov002_StartRoundBanner`](../src/overlay002/Ov002_StartRoundBanner.c) also wants a picture "round 4", which no
region has. What that does on a console was not established. The time can also run out unnoticed:
[`Ov002_UpdateDuelTimers`](../src/overlay002/Ov002_UpdateDuelTimers.c) reports it once, and
[`Ov002_MarkDuelTimeUp`](../src/overlay002/Ov002_MarkDuelTimeUp.c) drops the report while a message between the
consoles is on its way. If that happens on both, the match goes on without a limit.

**110. The name of a Wi-Fi friend is not always saved.** When a friend added by code is seen for the first time,
[`Ov004_GetFriendEntry`](../src/overlay004/Ov004_GetFriendEntry.c) takes over the name and marks the list for
saving. In the next frame the name is known and the same line takes the mark away. Without a connection to that
friend or another change to the list, the saved list keeps showing the code.

**111. Three small slips in the menus.** In the lists of friends and duelists and in the closet, the scroll bar
is not told when the stylus is lifted while a button is held, so the next touch anywhere goes on dragging
([`Ov005_UpdateScrollBar`](../src/overlay005/Ov005_UpdateScrollBar.c)). After the cards of a recipe have been
shown, "Change Deck Name" ends in the list of recipes instead of the menu (`Ov006_CloseDeckEditRecipePage` in
[`ov006_deck_edit.c`](../src/overlay006/ov006_deck_edit.c)). In the tutorials, a tap on the return button while
the pictures fade repeats its sound in every frame ([`ov010_tutorial_scene.cpp`](../src/overlay010/ov010_tutorial_scene.cpp)).

**112. Two interrupted saves can block all later ones.** The game has eight places and writes each save twice,
with a number that goes up. [`Save_CheckBackup`](../src/main/Save_CheckBackup.c) takes the last place with the
highest number, even if that block is broken. [`Save_Read`](../src/main/Save_Read.c) goes back from there to a
good block and takes its older number. The save command
([`Ov000_CmdSaveGame`](../src/overlay000/Ov000_CmdSaveGame.c)) runs the check again and moves on from the broken
block, but keeps the older number. So the next save gets the number of the broken block and does not write over
it. If that one lies in the last place, it wins the tie each time and the old save is loaded. That needs two
power cuts at certain points. A second save in the same session cures it. In a model of these functions, one cut
never lost a good save, and 16 of 1,024 combinations of two cuts gave this fault.

**113. More than 255 wins against one friend.** The [record of a friend](../include/game/friend.h) has one byte
each for wins, losses and draws. [`Ov004_OpenWifiScene`](../src/overlay004/Ov004_OpenWifiScene.c) and
[`Ov004_InitWirelessScene`](../src/overlay004/Ov004_DrawSignalAndLinkAnimations.c) count on without a limit, so the 256th win
gives 0. The list shows 99 at most.

**114. One French answer is not split (EUR).** When Professor Banner asks for a duel, `U72_S4501_BEBTL.bysc`
offers text 914. In French that is `Oui\Non`, with a backslash where 169 other questions have a new line. Both
answers stand on one line, although the menu has two.

**115. Two wrong numbers in Spanish card texts (EUR).** Senri Eye asks for 1000 life points in Spanish and 100
in the other languages, which is what [`Ov002_GetLifePointCost`](../src/overlay002/Ov002_GetLifePointCost.c)
takes. Helios Tris Megistus promises 200 points for each monster removed from play and 300 in the other
languages, which is what [`Ov002_ComputeCardStats`](../src/overlay002/Ov002_ComputeCardStats.c) gives.

**122. The computer can hang on Magical Mallet.** While the card resolves, the computer puts back only cards it
finds of little use ([`Ov002_AiPickTarget`](../src/overlay002/Ov002_AiPickTarget.c)). If it chooses none,
[`Ov002_ResolveMagicalMallet`](../src/overlay002/Ov002_ResolveMagicalMallet.c) starts the choice again, with the
same hand and the same answer, for ever. It plays the card only with two suitable cards in hand
([`Ov002_AiUsesMagicalMallet`](../src/overlay002/Ov002_AiUsesMagicalMallet.c)), but a card chained by the player
can take them away, such as Crush Card Virus. If only cards it wants to keep are left, the duel stops. An empty
hand is safe.

**123. The computer takes back a Fusion Monster.** For The Warrior Returning Alive, Monster Reincarnation and
Wroughtweiler, [`Ov002_AiShouldAvoidListCard`](../src/overlay002/Ov002_AiShouldAvoidListCard.c) asks whether the
card being played is a Fusion Monster, not the one in the list. So it never avoids one. The strongest Warrior or
monster in the Graveyard may be a Fusion Monster, which goes to the Fusion Deck instead of the hand, and the
card is wasted. Wroughtweiler's list holds the Elemental Hero Fusion Monsters too, but it still brings back
Polymerization.

**124. The computer sets Hero Ring but does not use it.**
[`Ov002_AiTestAttackDeclarationReply`](../src/overlay002/Ov002_AiTestAttackDeclarationReply.c) hands the
defender's ATK or DEF to [`Ov002_EffectFitsSlot`](../src/overlay002/Ov002_EffectFitsSlot.c) where the number of
its place belongs. The test then reads far away from the monster and practically always fails.

**125. The computer misjudges D.D. Assailant.**
[`Ov002_AiPredictAttack`](../src/overlay002/Ov002_AiPredictAttack.c) asks whether a monster will be destroyed
before the result of the battle has been put in, so the answer is always no. An attack by a stronger monster on
a D.D. Assailant counts as a plain win, although both are removed from play. That changes its choice only if the
attack does no damage, as against a monster in Defense Position, since any damage makes an attack good enough.
The computer also does not see that its own D.D. Assailant or D.D. Warrior Lady would take the other monster
along.

**126. The computer defends with the wrong monster in mind.** In
[`Ov002_AiTestDamageStepReply`](../src/overlay002/Ov002_AiTestDamageStepReply.c), Limiter Removal is tested on
the attacker, which is never a monster of its own, when the player attacks. So the computer does not use it
then, even if it would win the duel. For Shrink it halves the ATK of its own monster in the sum, while the card
would go on the attacker. A monster with 1500 attacked by one with 2800 could be saved, but the sum says no.
Bark of Dark Ruler looks at the wrong monster too.

**127. The computer's Ring of Destruction changes its target.**
[`Ov002_AiRepliesWithRingOfDestruction`](../src/overlay002/Ov002_AiRepliesWithRingOfDestruction.c) also says yes
if the computer's own strongest monster has enough ATK to finish the player and not itself. The target is chosen
later, and [`Ov002_AiChooseEffectTarget`](../src/overlay002/Ov002_AiChooseEffectTarget.c) takes the player's
strongest monster first. So the computer can miss its win, or destroy a monster whose ATK is enough to bring
itself to zero as well.

**128. Two wrong sums for the last life points.**
[`Ov002_AiShouldUseBurnCard`](../src/overlay002/Ov002_AiShouldUseBurnCard.c) compares the player's life points
with the damage, but damage is a negative number here. The test for a winning Ookazi never succeeds, and with a
Dark Room of Nightmare still in its hand or Deck the computer keeps the card. For Mass Driver,
[`Ov002_AiShouldTributeForFixedDamage`](../src/overlay002/Ov002_AiShouldTributeForFixedDamage.c) counts 500 for
each monster, but the card gives 400. At 900 life points the computer tributes two monsters and the player
survives with 100.

**129. The French exam marks right answers as wrong (EUR).** In 15 of the 256 exam questions that can be asked,
the French text does not fit the answers, which are those of the other languages.
[`ov020_quiz.c`](../src/overlay020/ov020_quiz.c) only knows which file an answer came from. Seven name another
card: question 45 (Imperial Order for Jinzo), 80 (Dark Hole for Graceful Charity), 89 (United We Stand for Mage
Power), 94 (Metamorphosis for Lightning Vortex), 105 (Mirror Force for Magic Cylinder), 155 (Rush Recklessly for
Human-Wave Tactics) and 210 (Divine Sword - Phoenix Blade for Insect Armor with Laser Cannon). Six ask for the
opposite: 95, 96, 110, 125, 140 and 203. For example, 203 asks for the highest Level and takes the lowest.
Question 86 asks how many cards were put into the Deck instead of how many more it has afterwards. Question 173
says Limited for Semi-Limited and takes 2. In question 90, a right and a wrong answer have the same text. One
such question can spoil an exam with ten right answers.

**130. One Italian and one German exam question lost their "not" (EUR).** Italian question 56 asks which card
can stop Exiled Force, and German question 68 from where a monster can be Special Summoned. Both take the one
answer that cannot, and mark the three that can as wrong. No such fault was found in English and Spanish. The
Japanese questions were not read for sense.

**131. A touch held past the end of the time in the exam.** Touching an answer sets a mark that
[`ov020_quiz.c`](../src/overlay020/ov020_quiz.c) only clears when the stylus is lifted while an answer can be
chosen, or on A. If the time runs out first, the mark goes into the next question. There the page button does
not react to touch, and lifting the stylus anywhere takes the answer under the cursor. The USA and JPN files
have the same lines.

**133. Jaden has nothing to say in chapter 25.** In the first part of chapter 25 the schedule puts Jaden on the
map from time 160, but [`Story_HandleChapter25`](../src/main/Story_HandleChapter25.c) has the scene only from
192. In between, [`StoryEvent_HandleMeeting`](../src/main/StoryEvent_HandleMeeting.c) asks for an ordinary
meeting script. The first of these for Jaden belongs to chapter 45, so nothing is loaded and nothing is said.
The scene comes later in the evening.

**135. A hidden corner of the deck editor makes cards.** Small marks at the bottom show how many copies of the
chosen card each list has, and they can be dragged. The list of related cards has no such mark, so its place is
0, 0 ([`gOv006_CopyMarksDeckEdit`](../src/overlay006/gOv006_CopyMarksDeckEdit.c)).
[`Ov006_FindTouchedInList`](../src/overlay006/Ov006_FindTouchedInList.c) tests it all the same, before
everything else. So the top left corner of the touch screen, about 7 by 8 pixels, is an invisible handle. With
the cursor on a related card, a drag from there to the tab of the main deck, side deck or Fusion Deck adds a
copy. [`Ov006_FindRelatedCards`](../src/overlay006/Ov006_FindRelatedCards.c) fills that list out of nothing, and
[`Ov006_MoveSelectedCard`](../src/overlay006/Ov006_MoveSelectedCard.c) looks for three copies only if the card
comes from the trunk. An ordinary drag of a related card is refused. The player must have obtained the card
once, but need not own it any more, and opening the list again allows the next copy.
[`Ov006_AskToFinishDeck`](../src/overlay006/Ov006_AskToFinishDeck.c) checks the minimum of 40 cards and the card
limits, but not what the player owns. No duel checks it either. About 380 of the 1,305 cards are in such a list,
among them Cyber Dragon, Jinzo and all parts of Exodia. The next visit to the deck editor takes the extra copies
out again ([`Ov006_InitStoreForDeckEdit`](../src/overlay006/Ov006_InitStoreForDeckEdit.c)). USA and JPN have the
same table and code.

**136. The same corner between two duels of a match.** On the page for the side deck, the trunk's mark is at 0,
0 too ([`gOv006_CopyMarksSideExchange`](../src/overlay006/gOv006_CopyMarksSideExchange.c)). With the cursor on a
card of the deck or side deck, a drag from the corner brings in a spare copy from the trunk, which this page
does not offer. [`Ov006_AskToFinishSideExchange`](../src/overlay006/Ov006_AskToFinishSideExchange.c) only checks
that the main deck has as many cards as before, not the card limits. So the next duel of the match can be played
with three copies of a card that is limited to one. This needs spare copies that the player owns. Matches exist
in wireless and Wi-Fi play, and three story scripts ask for one.

**137. A deck name can copy cards.** This is what case 101 can do on purpose. The name "Deck%23dz" becomes 28
characters. The last one, "z", lands on the number of cards in the main deck, which is then 122
([`Ov006_CloseDeckNameEntry`](../src/overlay006/ov006_deck_edit.c)). "Reset Deck" builds the lists from that
([`Ov006_TakeDeckFromTrunk`](../src/overlay006/Ov006_TakeDeckFromTrunk.c)): it reads past the 80 places of the
main deck and also puts the side deck and the Fusion Deck into it. If the main deck now has more than 80 cards,
each look at a list of recipes copies cards. [`Ov006_PackDeck`](../src/overlay006/Ov006_PackDeck.c) writes all
of them over the places of the side deck, then the side deck over those, and
[`Ov006_RestoreDeck`](../src/overlay006/Ov006_RestoreDeck.c) takes them back without asking what the player
owns. One owned card, alone in the side deck, gives one more copy in the main deck each time.
[`Ov006_AskToFinishDeck`](../src/overlay006/Ov006_AskToFinishDeck.c) only looks at the minimum of 40 cards and
the card limits. The deck is saved and used in duels like that. The next visit to the deck editor takes the
extra copies out. A deck of more than 80 cards is also accepted, and the duel would write it past its own 80
places. The code is the same in USA and JPN.

**138. All packs in the shop hide their best cards in the same places.** On the first visit of a day,
[`Ov008_LoadPacks`](../src/overlay008/Ov008_LoadPacks.c) has the rarities of all packs drawn within one frame,
and [`Pack_DrawRarities`](../src/main/Pack_DrawRarities.c) starts the random numbers again from the frame
counter for each. So every kind of pack has the ultra rares and super rares at the same places. After some
copies of one pack, the player knows where they are in the others. Buying moves the places only within the same
pack. The draw is also uneven: it takes one of the three rarities with equal chance and only leaves out those
that are used up. The first copy of each ten (the left one in rows 1, 3, 5, 7 and 9) is an ultra rare in 33% of
all cases, the tenth in less than 1%. The average is 10%. Unlike case 99 this needs no reset. USA and JPN are
the same.

**139. The coin game shows how the duel will go.** Without a link, the only source of luck in a duel is the
number of frames since power-on. [`Duel_RunScene`](../src/main/Duel_RunScene.c) keeps its lower 16 bits, and
[`Ov002_InitDuel`](../src/overlay002/Ov002_InitDuel.c) shuffles both decks from that. So there are 65,536
possible deals for each choice of who starts. One frame later
[`Ov003_InitJanken`](../src/overlay003/Ov003_InitJanken.c) starts the coin game from the same counter. The red
cursor of the computer jumps by these numbers every half second
([`Ov003_AddCoins`](../src/overlay003/Ov003_AddCoins.c)), its hand is simply the next one
([`Ov003_PlayJanken`](../src/overlay003/Ov003_PlayJanken.c)), and there is no time limit. With a small program
outside the game, about 13 jumps are enough to work out the winning hand and the order of both decks. The deck
editor also stores a deck by card number. In a deck of 40 with one of each part of Exodia and no card with a
lower number, the parts are always places 1 to 5. A player who starts first then has all five after the draw of
the first turn if the duel begins exactly 9,472 or 27,863 frames after power-on, about 2:38 or 7:46. That
repeats every 18 minutes, but one frame earlier or later gives another hand.

**140. The computer never names a high Level for Reasoning.**
[`Ov002_RunNumberRequest`](../src/overlay002/Ov002_RunNumberRequest.c) lets a person choose a Level from 1 to
12, but the computer always takes a random one from 4 to 7. If all monsters in the Deck that can be Normal
Summoned have another Level, [`Ov002_ResolveReasoning`](../src/overlay002/Ov002_ResolveReasoning.c) always
summons one, if there is a free zone and nothing forbids it. With three Blue-Eyes White Dragons as the only
monsters that is 3,000 ATK for free each time, also on the first turn.

**141. The computer does not see Patrician of Darkness.** With this card the other player chooses what is
attacked. [`Ov002_AiChooseAttacker`](../src/overlay002/Ov002_AiChooseAttacker.c) picks an attack as if the
computer could choose the target, and [`Ov002_ChooseAttackTarget`](../src/overlay002/Ov002_ChooseAttackTarget.c)
declares it on the monster that the player picks, with no second look. A weak monster as bait and a Labyrinth
Wall in Defense Position are enough: strong attackers run into 3,000 DEF. The test against an attack that would
cost the last life points ([`Ov002_AiPredictAttack`](../src/overlay002/Ov002_AiPredictAttack.c)) also looks at
the bait. Weaker monsters usually stay in Defense Position.

**142. The computer attacks although it will lose life points.**
[`Ov002_AiPredictAttack`](../src/overlay002/Ov002_AiPredictAttack.c) counts the damage that the attacker's side
will take, but only refuses an attack if that is deadly. Monsters with more than 1,700 ATK attack a Reflect
Bounder in Attack Position and pay their own ATK in life points. For a face-down Guardian Sphinx there is a rule
of its own, which knows the hidden card: above 1,000 life points the computer attacks it even if that only costs
up to 1,000. It takes the hidden DEF for 1,800 instead of 2,400, so with 1,600 life points or less this attack
can be its last.

**147. Stopping a stream leaves refills queued.** [`Sound_StopStream`](../src/main/Sound_StopStream.c)
moves a waiting refill to the end of the free list and then follows its link, which is now
empty. A player can have three requests, so two can remain. [`Sound_RunStreamThread`](../src/main/Sound_RunStreamThread.c)
skips them if the player is still idle. No audible effect is known.

**148. A failed read counts bytes it missed.** When a read crosses a 512-byte boundary,
[`File_Read`](../src/main/File_Read.c) counts the whole first part even if that part read nothing.
This needs a failed card lock. [`Overlay_LoadAndStart`](../src/main/Overlay_LoadAndStart.c) still
rejects the short total. No visible effect is known.

**149. Three routines misread a lock.** [`__exit`](../src/main/__exit.c), [`printf`](../src/main/printf.c)
and [`Runtime_RaiseSignal`](../src/main/Runtime_RaiseSignal.c) go on as the owner when
[`OS_TryLockMutex`](../src/main/OS_TryLockMutex.legacy.c) says that another thread has the lock.
When it succeeds they can lock twice and unlock once. No visible effect is known.

**150. An extra sign of life after a report.** [`GsReport_UpdateReportTimers`](../src/main/GsReport_UpdateReportTimers.legacy_sp3.c)
reads the clock before [`GsReport_SendServerReport`](../src/main/GsReport_SendServerReport.legacy_sp3.c)
stores the time of sending. If the clock has moved on by then, the difference wraps round and passes
the 20-second limit, so another message follows at once. No visible effect is known.

**151. A search that timed out still looks open.** After 2,500 ms
[`GsQuery_ExpireQueries`](../src/main/GsQuery_ExpireQueries.legacy_sp3.c) takes a query off its list but
changes the byte after the one that holds its state. The query stays marked as waiting, and
[`GsBrowser_HandleListEvent`](../src/main/GsBrowser_HandleListEvent.legacy_sp3.c) skips waiting entries.
No missed opponent was established.

**152. A zone on the other side can be chosen.** [`Ov002_FitsZoneBesideFirstTarget`](../src/overlay002/Ov002_FitsZoneBesideFirstTarget.c)
accepts a free neighbouring zone on either side. [`Ov002_ResolveMoveTargetToAdjacentZone`](../src/overlay002/Ov002_ResolveMoveTargetToAdjacentZone.c)
uses only its number, on the monster's own side. If that zone is taken, the monster stays where it
is. The one card that uses this, `0x1afd`, has no entry in the EUR card index.

**153. Download Play loses a label the second time.** [`Mb_InitWork`](../src/main/Mb_InitWork.legacy.c)
moves the shared pointer to the word `multiboot` along while it copies it, and nothing sets it back.
The next start in the same run copies nothing. No visible effect is known.

**154. Download Play accepts one piece too many.** A child sends its request in numbered pieces,
from 0. [`Mb_DecodeChildPacket`](../src/main/Mb_DecodeChildPacket.legacy.c) and
[`Mb_StoreChildPiece`](../src/main/Mb_StoreChildPiece.legacy.c) refuse a number above the count of
pieces, but not the count itself, which is already one too high. No case where
one arrives was established.

**155. The back button overwrites the start of the icon file.**
[`Ov000_LoadMenuGraphics`](../src/overlay000/Ov000_LoadMenuGraphics.c) and
[`Ov000_LoadMenuGraphicsOnBg0`](../src/overlay000/Ov000_LoadMenuGraphicsOnBg0.c) pass the icon file itself as
space for two pointers. [`SpriteSet_Load`](../src/main/SpriteSet_Load.c) writes the addresses of the button
files over the first eight bytes and replaces the window's bank pointers. The sprites are already set up, and
a change of overlays frees the files. No visible effect is known.

**156. A grey can take on a tint.** [`Ov000_HsvToRgb`](../src/overlay000/Ov000_HsvToRgb.c) multiplies one
component by 255 and the other two by 256 even at zero saturation. With hue zero and brightness 2114 out of
4096, [`JOIN_COLOUR`](../include/game/ov000_story.h) gives red 15, green 16 and blue 16. At full brightness
all three come out as 31. No scene showing the tint was identified.

**157. The sixth console takes its game from a menu flag.**
[`Ov004_ChooseConsole`](../src/overlay004/Ov004_ChooseConsole.c) uses the full row number to look up one of
five flags. [`Ov004_DrawConsole`](../src/overlay004/Ov004_DrawConsole.c) keeps the sixth row's flag in slot
zero, but the choice reads `isOpponentReady` instead. A free seventh row can let the sixth pass the test in
case 108. The game could then read the other player's name in the wrong format. No failed connection was
verified.

**158. Merging friends can hide the rest of the list.**
[`Ov004_MergeFriends`](../src/overlay004/Ov004_MergeFriends.c) shifts all later records up one place when it
finds an unused one. With two gaps together, it steps past the second gap now in the first one's place.
[`Ov004_SaveWifiData`](../src/overlay004/Ov004_SaveWifiData.c) can save that gap, and
[`Ov016_OpenRoster`](../src/overlay016/Ov016_OpenRoster.c) stops counting there. A later merge can close it.
No such pair of removals was verified in play.

**159. The name check reads past the last letter.** Outside Japanese,
[`Ov005_IsTextAllowed`](../src/overlay005/Ov005_IsTextAllowed.c) copies the letters to a local array without
the final zero. The search for the next space reads at least one unwritten byte after a word that passes, and
a longer banned word can be compared with those bytes. In EUR, `dra` followed by a leftover `g` would match
`drag`. No wrong refusal was observed.

**160. Dark pixels in the tutorial card pictures.**
[`Ov010_UnpackCardPicture`](../src/overlay010/Ov010_UnpackCardPicture.c) mixes the first two colours in parts
of five and three for colour 2. For colour 3 it takes three and four instead of three and five, still dividing
by eight. This darkens some pixels in all 51 card pictures in the tutorial list in each region. How easy it is
to see on screen is unknown.

**161. A model frees another model's animation file.**
[`Script_LoadModelAnimation`](../src/main/Script_LoadModelAnimation.c) can keep the file of a source model in
the borrowing model's slot 0 or 1. Loading that slot again frees the file without asking who owns it, while
the source model may still use it. No game script was found that does this, and no visible effect is known.

**66. Submarineroid's direct damage.** The card says that direct damage becomes its original ATK.
[`Ov002_ComputeBattleDamage`](../src/overlay002/Ov002_ComputeBattleDamage.c) has the rule but needs a mark on
the player, and [`Ov002_ChooseAttackTarget`](../src/overlay002/Ov002_ChooseAttackTarget.c) sets such marks only
for card `0x1a41` and Cyberdark Edge. Nothing in the three versions sets it for Submarineroid, so the rule never
works and the damage is its present ATK. Players report this.

**162. The text of Rampart Blaster leaves out a condition.** The English text in the game says that the card can
attack directly from face-up Defense Position, and names no other condition.
[`Ov002_CanAttack`](../src/overlay002/Ov002_CanAttack.c) refuses the attack as soon as the opponent has
any monster, even a face-down one. The current official card text has the same condition, so the code follows the
card and the fault is in the game's text.

**163. Thunder Nyan Nyan destroys the monster that took its place.** It is destroyed if its player has a
non-LIGHT monster. After a battle
[`Ov002_ResolveBattleDestruction`](../src/overlay002/Ov002_ResolveBattleDestruction.c) looks again at the card
that fought, but only by its saved number, and then destroys whatever stands in that zone. Example: with only
Nyan Nyan, in the centre zone, attack a face-down Cyber Jar. It clears the field and both players summon anew,
the centre zone first. If one of the new monsters is face-up and not LIGHT, the one in the centre is destroyed.

**164. Gravekeeper's Servant can be paid without the Graveyard.** An attacker has to send the top card of the
Deck to the Graveyard. [`Ov002_PassesAttackRestrictions`](../src/overlay002/Ov002_PassesAttackRestrictions.c)
only counts the Deck. With Banisher of the Light or Macro Cosmos on the field the card is removed from play and
the attack goes ahead. For cards from the hand,
[`Ov002_HasSendableHandCost`](../src/overlay002/Ov002_HasSendableHandCost.c) makes the missing test.

**165. "Original ATK" is read from the printed card.**
[`Ov002_ResolveEctoplasmer`](../src/overlay002/Ov002_ResolveEctoplasmer.c),
[`Ov002_ResolveEdgeHammer`](../src/overlay002/Ov002_ResolveEdgeHammer.c), Linear Accelerator Cannon and Altar
for Tribute use [`Card_GetAttack`](../src/main/Card_GetAttack.c), which does not know the field.
[`Ov002_GetSlotBaseAttack`](../src/overlay002/Ov002_GetSlotBaseAttack.legacy_sp3.c) would give the right number.
Fusilier Dragon summoned without a Tribute has an original ATK of 1,400, but Ectoplasmer deals 1,400 for it
instead of 700. Chimeratech Overdragon, UFOroid Fighter, King of the Skull Servants and Embodiment of Apophis
count as 0.

**166. Time Wizard also charges for the survivors.** After a wrong call the player loses half the ATK of the
monsters that were destroyed. [`Ov002_ResolveTimeWizard`](../src/overlay002/Ov002_ResolveTimeWizard.c) adds up
all of the player's monsters before it destroys them, and does not look at which of them went. With Time Wizard
and a Cyber Dragon that wears Heavy Mech Support Platform, the Platform goes instead of the Dragon, but the loss
is 1,550 instead of 250. [`Ov002_ResolveJigenBakudan`](../src/overlay002/Ov002_ResolveJigenBakudan.c) does the
same.

**167. Cards that lock Spells and Traps keep a removed monster away for good.** Dimensionhole and
Interdimensional Matter Transporter bring their monster back with an effect of their own. If Spells or Traps are
locked at that moment ([`Ov002_IsActivationProhibited`](../src/overlay002/Ov002_IsActivationProhibited.c)), the
effect is refused. [`Ov002_StandbyDimensionhole`](../src/overlay002/Ov002_StandbyDimensionhole.c) and
[`Ov002_EndInterdimensionalMatterTransporter`](../src/overlay002/Ov002_EndInterdimensionalMatterTransporter.c)
do not look at the answer, and the mark is deleted. Cold Wave, played by the opponent in the turn after
Dimensionhole, is enough. The monster stays out, and its zone stays closed as long as it does. For the
Transporter it can also be Sasuke Samurai #2 or Judgment of Pharaoh later in the same turn.
[`Ov002_StandbyFutureFusion`](../src/overlay002/Ov002_StandbyFutureFusion.c) has the same gap: its Fusion
Monster never comes. Case 80 has the same result in another way, and it also happens to Dimensionhole.

**168. The player answers for the computer's Dreadmaster.** Destiny Hero - Dreadmaster asks whether to Special
Summon up to two Destiny Heroes.
[`Ov002_ResolveDestinyHeroDreadmaster`](../src/overlay002/Ov002_ResolveDestinyHeroDreadmaster.c) shows the
question without testing who controls the card. [`Ov002_ResolveAgido`](../src/overlay002/Ov002_ResolveAgido.c)
and others answer it themselves for the computer. Two of the computer's decks have Dreadmaster and Clock Tower
Prison. If the player says no, the computer's other monsters are gone and it summons nothing. A Japanese player
reported this.

**169. Blast Held by a Tribute without a Tribute.** The trap answers an attack by a Tribute Summoned monster.
[`Ov002_CanActivateBlastHeldByATribute`](../src/overlay002/Ov002_CanActivateBlastHeldByATribute.c) looks at the
mark "summoned properly", which
[`Ov002_CommandUpdateSummonFlags`](../src/overlay002/Ov002_CommandUpdateSummonFlags.c) also gives to monsters
that were Flip Summoned or that Special Summoned themselves, such as Cyber Dragon. A monster that was Set with a
Tribute and turned up by an attack does not have it, although the English text names Set monsters. A Japanese
player reported the first half.

**170. Two-Man Cell Battle depends on the wrong player's hand.** Each player may Special Summon a Level 4 Normal
Monster in their own End Phase.
[`Ov002_CanActivateWithHandAndSummonPermission`](../src/overlay002/Ov002_CanActivateWithHandAndSummonPermission.c)
always looks at the hand of the card's owner. An owner with an empty hand keeps the opponent from being asked at
all. [`Ov002_StartOptionalSummonFromHand`](../src/overlay002/Ov002_StartOptionalSummonFromHand.c), the next
step, has the right player.

**171. Sword of the Soul-Eater ignores Mask of Restrict.** The Mask forbids every Tribute, and the test is in
[`Ov002_CanTribute`](../src/overlay002/Ov002_CanTribute.c).
[`Ov002_ChooseSwordOfTheSoulEater`](../src/overlay002/Ov002_ChooseSwordOfTheSoulEater.c) never calls it, so the
other Normal Monsters are Tributed and the Sword gets its ATK.

**172. Pandemonium asks and then does nothing.** When an opposing effect destroys an Archfiend of the other
player, that player may take an Archfiend from the Deck.
[`Ov002_ResolveAddDeckChoiceToHand`](../src/overlay002/Ov002_ResolveAddDeckChoiceToHand.c) tests the Deck of the
player who controls Pandemonium instead. If that Deck is empty, the other player says yes and gets no card.

**173. Monster Relief and Dramatic Rescue refuse a full field.** Both return a monster to the hand and then
Special Summon another. [`Ov002_CanActivateMonsterRelief`](../src/overlay002/Ov002_CanActivateMonsterRelief.c)
and [`Ov002_CanActivateDramaticRescue`](../src/overlay002/Ov002_CanActivateDramaticRescue.c) already want a free
Monster Zone before that
([`Ov002_CanActivateSpecialSummonWithFreeZone`](../src/overlay002/Ov002_CanActivateSpecialSummonWithFreeZone.c)).
With five monsters the card is not offered, though it would free a zone itself. Beast Soul Swap has no such test
and works. For Dramatic Rescue this holds if the Amazoness is the player's own.

**174. Despair from the Dark stays in the Graveyard.** It comes to the field when an opposing effect sends it
from the hand. [`Ov002_QueueHandCardDeparture`](../src/overlay002/Ov002_QueueHandCardDeparture.c) has to be told
that the effect is an opposing one. [`Ov002_ResolveBubbleCrash`](../src/overlay002/Ov002_ResolveBubbleCrash.c)
and [`Ov002_ResolveAnte`](../src/overlay002/Ov002_ResolveAnte.c) do not do so for the opponent's hand, and nor
do Last Turn and Chaos Emperor Dragon, which are forbidden. No opponent's deck in EUR holds Despair or one of
these cards, so this needs a duel between two consoles.

**175. Royal Writ of Taxation fines its own player.** The player looks at a card in the opponent's hand and
loses 1,000 life points if a card of that name is played in time.
[`Ov002_ResolveChain`](../src/overlay002/Ov002_ResolveChain.c) looks for the name of the card that has just
taken effect ([`Ov002_ApplyRoyalWritOfTaxation`](../src/overlay002/Ov002_ApplyRoyalWritOfTaxation.c)), and that
is the Writ itself. If the card in the hand is a Royal Writ too, the player pays at once. No opponent's deck in
EUR holds the card.

**177. The second player's coins repeat the first player's (duel between two consoles).** The console of the
player who tosses draws one random number for each coin in
[`Ov002_RunCoinTossRequest`](../src/overlay002/Ov002_RunCoinTossRequest.c), and one more when
[`Ov002_CommandShowCoinTosses`](../src/overlay002/Ov002_CommandShowCoinTosses.c) runs on both. The other console
draws only that one, and only shuffles bring the two together again. After three coins of Barrel Dragon or
Blowback Dragon, the next three coins of the opponent begin with the last two of these. If both were heads, the
opponent's effect works; if both were tails, it fails. Dice draw from the same row of numbers. Any search of a
Deck breaks the link.

**178. The last to leave the results page loses the duel for the titles (Wi-Fi).** After a duel with a stranger
the first console to leave the results page ends the match
([`Ov004_OpenWifiScene`](../src/overlay004/Ov004_OpenWifiScene.c)).
[`Duel_RunScene`](../src/main/Duel_RunScene.c) on the other console sees no connection and skips the count. The
rewards are safe. Only the titles for 100 duels, 500 wins and 100 losses miss the duel.

**179. A new Wi-Fi level comes one duel late.** Every Wi-Fi duel starts with a deposit of 100 EXP, in case the
player pulls the plug. [`Ov004_CloseWifiScene`](../src/overlay004/Ov004_CloseWifiScene.c) gives it back after
the level has been checked, and the level does not look again. With 70 EXP a win and 372 needed for level 2, six
wins give 420, but the player is still at level 1. [`Ov017_ShowStatus`](../src/overlay017/Ov017_ShowStatus.c)
then shows "-48 EXP." until the next level. The seventh win puts it right.

**180. Yesterday's duelists wait until tomorrow.** [`SysWork_StartNewDay`](../src/main/SysWork_StartNewDay.c)
does not remove the duelists from the area that was visited last. The list of duelists still shows them there.
If the player presses "Go" in it on the next morning,
[`Ov011_PlacePeople`](../src/overlay011/ov011_place_people.c) leaves everyone where they were, because the
player has a goal. So a duelist who only comes in the evening can be met before lessons. It needs a known place,
thus five duels or more. A player reported duelists in the wrong place.

**181. One frame can hang the room.** In [`Ov012_UpdateRoom`](../src/overlay012/ov012_room.c) the A Button opens
the chosen object, and the opening waits for its outline to fade. If the stylus lands on an empty spot in the
same frame, or slides off the object, nothing is chosen any more, and `Ov012_DrawOutline` returns before it
counts. Nothing in this step reads a button, so only switching the console off helps. One frame is a sixtieth of
a second.

**182. The puzzle list opens the wrong row.** A tap is read again when the list has closed
([`Ov010_OnPuzzleTouched`](../src/overlay010/ov010_puzzle_scene.cpp)). If the player scrolls up from the top row and
taps that row within the eight frames of the movement, the puzzle above it opens. If that row is the heading of
a difficulty, the page looks for a text far in front of its table and gets an address outside the memory. A
garbled page or a freeze is likely, but was not proved.

**183. A puzzle that starts by itself.** Leaving a puzzle and touching OK within the next quarter of a second
sets `flags.start` in [`Ov010_UpdateStartButton`](../src/overlay010/ov010_puzzle_scene.cpp). Only a new visit to the
list clears it. The next puzzle that is opened starts at once.

**184. The Walk button refuses for no reason.** While the D-pad moves the ring on the map, a counter keeps the
player from walking. If A opens a place or person before it has run down,
[`Ov011_ReadInput`](../src/overlay011/ov011_input.c) stops it, and `Ov011_ConfirmChoice` refuses "Walk" every
time until the player presses B or touches the screen.

**185. The headmaster's mail promises too much.** After the school tournament a mail says "Among all the
Forbidden Cards, you are now allowed to have 1 of each type in your deck". The English text is the same in all
three games, and the other European languages agree.
[`Ov006_FindCardOverLimit`](../src/overlay006/Ov006_FindCardOverLimit.c) allows one Forbidden Card in all, and
so does the game's own tutorial.

**186. Texts that say the opposite (EUR).** The duel calls heads "Pile" in French. Barrel Dragon and Blowback
Dragon ask for "face", which is tails, while the game counts heads. The French Dandylion says that its Tokens
can be Tributed in the same turn, where the others say that they cannot. In Spanish, Jaden's mail about spirits
begins "¡Puedes tener contigo múltiples espíritus de duelo al mismo tiempo!", where he should say that this is
not possible, and Toon cards cannot attack "unless you do not pay". The Italian Monster Relief wants a DARK
monster of Level 4. Some questions in a duel are wrong as well. In German, message 99 speaks of destroying the
monster that will be absorbed, and messages 115 and 117 of the opponent's hand instead of the owner's. In
French, message 233 asks for a Tribute Summon instead of a Tribute. In Italian and Spanish, message 110 says
"your hand".

**194. The computer ignores DNA Surgery for The Regulation of Tribe.**
[`Ov002_AiChooseMonsterType`](../src/overlay002/Ov002_AiChooseMonsterType.c) declares the printed type of the
opponent's strongest monster via [`Card_GetType`](../src/main/Card_GetType.c), and
[`Ov002_ChooseMonsterType`](../src/overlay002/Ov002_ChooseMonsterType.c) stores that value as is.
[`Ov002_PassesAttackRestrictions`](../src/overlay002/Ov002_PassesAttackRestrictions.c) tests the monster's
current type from [`Ov002_ComputeCardStats`](../src/overlay002/Ov002_ComputeCardStats.c), which includes DNA
Surgery. With only a Dragon changed to Insect, the computer names Dragon and the Insect can still attack. For
Tribe-Infecting Virus the same function uses [`Ov002_GetSlotType`](../src/overlay002/Ov002_GetSlotType.c).

**195. The computer misses a threatened trap when it is the second target.**
[`Ov002_AiIsFirstTargetOrBroadThreat`](../src/overlay002/Ov002_AiIsFirstTargetOrBroadThreat.c) loops over the
targets of the previous chain link, but always reads target 0 and returns at once.
[`Ov002_ChooseOptionalDistinctTargets`](../src/overlay002/Ov002_ChooseOptionalDistinctTargets.c) records both
picks of Mobius the Frost Monarch in order, and
[`gOv002_AiChainReplyRules`](../src/overlay002/gOv002_AiChainReplyRules.c) uses this test for Waboku and
several other chainable cards. In Main Phase 1, with no other reply, the computer chains a usable Waboku when
picked first but lets it be destroyed when picked second.

**196. Cyber-Stein's rule for choosing Cyber End Dragon against a defender is unreachable.** Without Limiter
Removal, [`Ov002_AiPickListIndex`](../src/overlay002/Ov002_AiPickListIndex.c) checks
[`Ov002_CountMonsters`](../src/overlay002/Ov002_CountMonsters.c) for any opposing monster and looks for Cyber
Twin Dragon first. Its next branch uses
[`Ov002_CountMonstersByPosition`](../src/overlay002/Ov002_CountMonstersByPosition.c) to look for a defender
only when there are no opposing monsters.
[`Ov002_AiUsesCyberStein`](../src/overlay002/Ov002_AiUsesCyberStein.c) permits one ordinary opposing defender,
so with both Dragons available the computer picks Cyber Twin Dragon. Cyber End Dragon can still win the
general selection. With Limiter Removal in hand or on the field, the computer explicitly looks for Cyber End
Dragon if it cannot find Cyber Twin Dragon.

**197. Level Up! reads before its array for two LV monsters.**
[`Ov002_AiFindLevelUpCard`](../src/overlay002/Ov002_AiFindLevelUpCard.c) subtracts one from
[`Card_ListNamedSummonTargets`](../src/main/Card_ListNamedSummonTargets.c) without checking for zero and
indexes `levels[last]`. Mystic Swordsman LV6 and Winged Kuriboh LV10 pass
[`Card_IsLvMonster`](../src/main/Card_IsLvMonster.c) but have zero targets, so `last` is −1 and an unrelated
stack word is compared with the card ID. [`Ov002_AiUsesLevelUp`](../src/overlay002/Ov002_AiUsesLevelUp.c)
checks each occupied zone in order without
[`Ov002_FitsSlotLevelUp`](../src/overlay002/Ov002_FitsSlotLevelUp.c)'s zero check, so placing either monster
before a legal LV monster reaches this read. No visible effect is proved.

**198. The computer can waste Earthshaker after an Attribute change.**
[`Ov002_AiRepliesWithEarthshaker`](../src/overlay002/Ov002_AiRepliesWithEarthshaker.c) and
[`Ov002_AiChooseAttributes`](../src/overlay002/Ov002_AiChooseAttributes.c) use printed Attributes. Suppose the
only monsters are your face-up LIGHT and DARK monsters and DNA Transplant makes both WATER. The computer can
activate Earthshaker and offer LIGHT and DARK.
[`Ov002_ResolveEarthshaker`](../src/overlay002/Ov002_ResolveEarthshaker.c) uses
[`Ov002_SlotHasAttribute`](../src/overlay002/Ov002_SlotHasAttribute.c), which accounts for DNA Transplant and
Scroll of Bewitchment. Either answer destroys nothing.

**199. Empty opposing monster zones count as face-down monsters.**
[`Ov002_AiEstimateCardStats`](../src/overlay002/Ov002_AiEstimateCardStats.c) treats any slot with `faceUp`
clear and flag 8 unset as a hidden monster, giving even an empty zone at least 1,200 ATK and 1,000 DEF.
[`Ov002_AiSumMonsterAttack`](../src/overlay002/Ov002_AiSumMonsterAttack.c) and
[`Ov002_AiPickListIndex`](../src/overlay002/Ov002_AiPickListIndex.c) call it on all five opposing zones
without skipping empty ones. With no monsters or set cards of its own, the computer can give the player Lava
Golem for two weak monsters because three empty zones alone pass the 3,000 ATK test in
[`Ov002_AiTrySpecialSummon`](../src/overlay002/Ov002_AiTrySpecialSummon.c). The inflated opposing sum also
raises the bar for Giant Trunade in
[`Ov002_AiUsesGiantTrunade`](../src/overlay002/Ov002_AiUsesGiantTrunade.c).

**200. Dark Spirit of the Silent can force a stronger attacker.**
[`Ov002_AiTestAttackDeclarationReply`](../src/overlay002/Ov002_AiTestAttackDeclarationReply.c) approves the
trap when an opposing monster attacks a monster, its ATK at least matches the defender's battle stat and
another face-up opposing monster has lower ATK than that stat.
[`Ov002_AiChooseEffectTarget`](../src/overlay002/Ov002_AiChooseEffectTarget.c) passes -1 and +1 to
[`Ov002_AiPickFittingMonsterExcept`](../src/overlay002/Ov002_AiPickFittingMonsterExcept.c).
[`Ov002_AiPickMaskedMonsterByStats`](../src/overlay002/Ov002_AiPickMaskedMonsterByStats.c) shuffles the legal
targets, scores each by the higher of ATK and DEF and replaces the pick for either a lower or a higher score.
With two legal targets of different scores the second after the shuffle wins. Against 1,500 DEF, the trap can
stop a 1,600 ATK attacker and force a 2,000 ATK monster to attack instead of a 1,000 ATK one.

**201. Mustering of the Dark Scorpions checks for the wrong failure value.**
[`Ov002_AiUsesMusteringOfTheDarkScorpions`](../src/overlay002/Ov002_AiUsesMusteringOfTheDarkScorpions.c)
refuses the card when [`Ov002_FindFreeSpellZone`](../src/overlay002/Ov002_FindFreeSpellZone.c) returns zero.
That function returns −1 on failure and 5 to 9 for a free zone, so the test never triggers.
[`Ov002_AiTryActivateCard`](../src/overlay002/Ov002_AiTryActivateCard.c) already tests card legality first,
including zone space in [`Ov002_CanPlayHandOrSetCard`](../src/overlay002/Ov002_CanPlayHandOrSetCard.c) and
[`Ov002_CanActivateSummonWithNamedAlly`](../src/overlay002/Ov002_CanActivateSummonWithNamedAlly.c). No visible
effect is known.

**202. The computer reads before the slot array for Megamorph.** When the computer has fewer life points and
[`Ov002_AiPickEquipTarget`](../src/overlay002/Ov002_AiPickEquipTarget.c) finds no suitable monster of its own,
it returns −1. [`Ov002_AiUsesMegamorph`](../src/overlay002/Ov002_AiUsesMegamorph.c) passes −1 to
[`Ov002_CountSlotLinksById`](../src/overlay002/Ov002_CountSlotLinksById.c) before checking `targetSlot >= 0`,
reading two unused bytes before `slots[0]` at offset `0x26` of `Ov002Player`. Those bytes are normally zero
and the later `targetSlot >= 0` check still rejects the card, so no visible effect is known.

**203. Two direct-attack rules test a Spell & Trap Zone as a defender.** For a direct attack
[`Ov002_AiEvaluateAttackTargets`](../src/overlay002/Ov002_AiEvaluateAttackTargets.c) passes target 5, which is
the first Spell & Trap Zone. Unlike Goblin Attack Force,
[`Ov002_AiShouldAttemptAttack`](../src/overlay002/Ov002_AiShouldAttemptAttack.c) skips the `!direct` check for
Injection Fairy Lily and card `0x14d7` and reads `slots[5].battlePosition`.
[`Ov002_InitSpellOrTrapSlot`](../src/overlay002/Ov002_InitSpellOrTrapSlot.legacy_sp3.c) and
[`Ov002_CommandMoveSlot`](../src/overlay002/Ov002_CommandMoveSlot.c) keep that field at zero for back-row
zones, and `0x14d7` has no entry in the EUR card index. No visible effect is known.

**204. Card of Sanctity depends on the order of monsters on the field.**
[`Ov002_CanActivateCardOfSanctity`](../src/overlay002/Ov002_CanActivateCardOfSanctity.c) stops at the first
other card on the field and returns
[`Ov002_CanRemoveSlotFromPlay`](../src/overlay002/Ov002_CanRemoveSlotFromPlay.c) for that slot alone. Only a
face-up, active Miracle Jurassic Egg fails that test. With the Egg in an earlier zone than another monster,
Card of Sanctity is refused; with the other monster in an earlier zone, it is allowed.
[`Ov002_StartCardOfSanctity`](../src/overlay002/Ov002_StartCardOfSanctity.c) then removes the other cards,
[`Ov002_FilterMovableSlots`](../src/overlay002/Ov002_FilterMovableSlots.c) leaves the Egg on the field, and
[`Ov002_ResolveDrawCards`](../src/overlay002/Ov002_ResolveDrawCards.c) draws to two cards.

**205. Miracle Jurassic Egg refuses a full field.**
[`Ov002_CanActivateMiracleJurassicEgg`](../src/overlay002/Ov002_CanActivateMiracleJurassicEgg.c) calls
[`Ov002_CanActivateSpecialSummonWithFreeZone`](../src/overlay002/Ov002_CanActivateSpecialSummonWithFreeZone.c),
which demands an already empty Monster Zone from
[`Ov002_CountFreeMonsterZones`](../src/overlay002/Ov002_CountFreeMonsterZones.c). Yet
[`Ov002_StartMiracleJurassicEgg`](../src/overlay002/Ov002_StartMiracleJurassicEgg.c) tributes the Egg before
[`Ov002_ResolveSummonFilteredDeckChoice`](../src/overlay002/Ov002_ResolveSummonFilteredDeckChoice.c) checks
for space, and
[`Ov002_CanActivateTributeSelfToSpecialSummon`](../src/overlay002/Ov002_CanActivateTributeSelfToSpecialSummon.c)
counts a usable zone freed that way. With five monsters on the field, the Egg's effect cannot be used even
though tributing it would free a zone. Neither the English nor the Japanese card text requires a free zone
beforehand.

**206. King Tiger Wanghu can destroy a different monster in the summoned card's zone.**
[`Ov002_RunSummon`](../src/overlay002/Ov002_RunSummon.c) records the summoned copy, side and slot.
[`Ov002_ResolveDestroyOnActivationRecheck`](../src/overlay002/Ov002_ResolveDestroyOnActivationRecheck.c)
checks Wanghu itself, then runs
[`Ov002_CanActivateKingTigerWanghu`](../src/overlay002/Ov002_CanActivateKingTigerWanghu.c) again and destroys
the monster in the recorded slot. The test accepts any face-up monster there with 1,400 ATK or less. It
ignores the saved copy, unlike
[`Ov002_CanActivateInfernoRecklessSummon`](../src/overlay002/Ov002_CanActivateInfernoRecklessSummon.c). With
all five Monster Zones occupied after the summon, chain Enemy Controller to tribute the summoned monster and
take an opposing face-up monster with 1,400 ATK or less. The borrowed monster takes the only free Monster Zone
and Wanghu destroys it even though it was never summoned. Chaining Beast Soul Swap to replace a summoned Beast
with another Beast of the same Level and 1,400 ATK or less in that zone also lets the first link destroy the
replacement. [`Ov002_CanActivateSliferTheSkyDragon`](../src/overlay002/Ov002_CanActivateSliferTheSkyDragon.c)
omits the same copy check.

**207. The Shallow Grave and The Grave of Enkindling ignore the opponent's summon lock.**
[`Ov002_CanActivateSummonFromBothGraves`](../src/overlay002/Ov002_CanActivateSummonFromBothGraves.c) (also
called by
[`Ov002_CanActivateTheGraveOfEnkindling`](../src/overlay002/Ov002_CanActivateTheGraveOfEnkindling.c)) checks
[`Ov002_CanSpecialSummon`](../src/overlay002/Ov002_CanSpecialSummon.c) only for the activating player, while
checking free zones and Graveyard targets for both sides. If the opponent has a free zone and a revivable
monster in the Graveyard but cannot Special Summon (for example under Jam Breeding Machine), the card still
activates.
[`Ov002_ChooseGraveTargetsForBothPlayers`](../src/overlay002/Ov002_ChooseGraveTargetsForBothPlayers.c) then
skips the opponent and
[`Ov002_ResolveReviveForBothPlayers`](../src/overlay002/Ov002_ResolveReviveForBothPlayers.c) revives only the
user's monster, face-down for The Shallow Grave and face-up for The Grave of Enkindling, though both the
English and Japanese texts require both players to summon.

**208. Leaving the pack opening page before opening the packs.** Leaving the copies page by touching Back
keeps `backTouched` set ([`ov008_copies_page.c`](../src/overlay008/ov008_copies_page.c)). Buying with X skips
[`Ov008_TouchPackList`](../src/overlay008/Ov008_TouchPackList.c), and
[`Ov008_TouchOpeningPage`](../src/overlay008/Ov008_TouchOpeningPage.c) clears `backTouched` only after every
pack is open. Tapping Open All then exits in
[`Ov008_UpdateOpeningPage`](../src/overlay008/Ov008_UpdateOpeningPage.c) before dealing any cards, because
Back is tested first. Points are spent, stock is reduced, and
[`Ov008_FinishOpeningPage`](../src/overlay008/Ov008_FinishOpeningPage.c) calls
[`Card_Give`](../src/main/Card_Give.c) on uninitialized memory; the exact cards or writes that result were not
tested. USA and JPN have the same code.

**209. A one-frame tap on All or None opens the pack's copies page (EUR).** On the first frame of a touch,
[`Ov008_TouchPackList`](../src/overlay008/Ov008_TouchPackList.c) clears `selected` and then calls
[`Ov008_OrderAll`](../src/overlay008/Ov008_OrderAll.c) or
[`Ov008_OrderNone`](../src/overlay008/Ov008_OrderNone.c), which set `selected` back to the current pack. If
the stylus lifts on the next frame, [`Ov008_UpdatePackList`](../src/overlay008/Ov008_UpdatePackList.c) reads
that as a tap on the pack and opens its copies page. Holding for a second frame clears `selected` again and
stays on the list. USA and JPN are unaffected because their order functions do not set `selected`.

**210. Opening short mail reads past its tile buffer.** [`Ov015_OpenMail`](../src/overlay015/ov015_mail.cpp)
allocates 1,664 bytes per measured tile row for the message picture, but copies 53,248 bytes (32 rows) into
video memory regardless of height. For a short message such as English mail 1, this reads past the allocated
buffer. Only the tile map clamps to the smaller height, so the extra rows are never shown. No visible effect
is known; USA and JPN do the same.

**211. The limit list reads one card past the property table.**
[`Ov006_InitStoreForLimitList`](../src/overlay006/Ov006_InitStoreForLimitList.c) loops up to and including
`gCardTableLength` (1,460), while `CARD_Prop.bin` holds 1,460 eight-byte records (indices 0 to 1,459) in all
three regions. [`Card_GetId`](../src/main/Card_GetId.c) therefore reads one record past the end of the table,
where [`Ov006_ResetListsAndFillTrunk`](../src/overlay006/Ov006_ResetListsAndFillTrunk.c) and
[`Ov006_LoadCardLimits`](../src/overlay006/Ov006_LoadCardLimits.c) stop at 1,459. An extra entry would only be
added if the stray 13-bit ID matched one of the 98 cards in
[`Card_GetDeckLimit`](../src/main/Card_GetDeckLimit.c). No visible effect is known.

**212. A recipe preview misses a shortage split across main and side deck.**
[`Ov006_UpdateRecipeCards`](../src/overlay006/Ov006_UpdateRecipeCards.c) counts copies of a card only while
consecutive slots hold the same ID across the main, side and fusion lists. Empty slots up to 80 (or any other
card in between) reset `lastCard`, so a card with one copy in the main deck and one in the side deck is tested
as the first copy twice. If only one copy is owned,
[`Deck_RemoveMissingCards`](../src/main/Deck_RemoveMissingCards.c) counts both together and lowers the
recipe's percentage, but neither preview picture gets the missing flag (`OBJECT_OFF`). The exact on-screen
look was not checked; USA and JPN have the same code.

**213. Captain Tenacious forgets a borrowed Destiny Hero.** When a Destiny Hero is destroyed by battle and
sent to the Graveyard,
[`Ov002_HandleSlotDepartureEffects`](../src/overlay002/Ov002_HandleSlotDepartureEffects.c) sets the mark on
the controller's Destiny Hero - Captain Tenacious according to whose turn it is and who owns the destroyed
card. If you take an opposing Destiny Hero with Brain Control and lose it in battle on your turn, the count
starts at 1 instead of 2. [`Ov002_ExpireTurnEffects`](../src/overlay002/Ov002_ExpireTurnEffects.c) reduces it
to zero at the end of your turn and deletes it at the end of the opponent's turn. At your next Standby Phase,
[`Ov002_ListCardsForDestinyHeroCaptainTenacious`](../src/overlay002/Ov002_ListCardsForDestinyHeroCaptainTenacious.c)
misses that card even though it accepts either Graveyard and the card text in every language requires only
control. If you control an opposing Destiny Hero during the opponent's turn and lose it in battle then, the
count starts at 2 instead of 1. If unused, the mark lasts one extra turn and expires before your second
Standby Phase.

**214. Life Absorbing Machine splits the gain into one per payment.**
[`Ov002_ChangeLifePoints`](../src/overlay002/Ov002_ChangeLifePoints.c) stores each life point cost paid during
a player's turn in its own effect node. On the next Standby Phase,
[`Ov002_QueueHalfLifePointCostRefund`](../src/overlay002/Ov002_QueueHalfLifePointCostRefund.c) calls
[`Ov002_QueueGainLifePoints`](../src/overlay002/Ov002_QueueGainLifePoints.c) separately for every node with
half of that payment, instead of once for half the total as the card texts state (English, German, Italian,
Spanish, French and Japanese). Two 500-point payments from two copies of Chain Energy give two separate gains
of 250 instead of one gain of 500, and each call adds a counter to Fire Princess so
[`Ov002_ApplyFirePrincess`](../src/overlay002/Ov002_ApplyFirePrincess.c) deals 1,000 damage instead of 500.
Two odd payments also lose one point to separate halving.

**215. Manticore of Darkness takes a hand card on a full field.** Neither
[`Ov002_CanActivateManticoreOfDarkness`](../src/overlay002/Ov002_CanActivateManticoreOfDarkness.c) nor
[`Ov002_FilterManticoreOfDarknessCost`](../src/overlay002/Ov002_FilterManticoreOfDarknessCost.c) checks for a
free Monster Zone before accepting a Beast, Beast-Warrior or Winged Beast from the hand.
[`Ov002_StartManticoreOfDarkness`](../src/overlay002/Ov002_StartManticoreOfDarkness.c) sends the chosen hand
card to the Graveyard as the cost, which frees no zone.
[`Ov002_ResolveReviveSelf`](../src/overlay002/Ov002_ResolveReviveSelf.c) then checks for a free zone and
stops, so the hand card is lost and Manticore of Darkness stays in the Graveyard. Sending a monster from the
field frees a zone and still revives it.

**216. A defending Timeater activates twice.** When a weaker attacker is destroyed by an opposing Timeater in
Attack Position, battle step 8 ([`Ov002_ResolveBattleDamage`](../src/overlay002/Ov002_ResolveBattleDamage.c))
queues Timeater's effect, and [`Ov002_RunDuelPlayStep`](../src/overlay002/Ov002_RunDuelPlayStep.c) resolves
that chain before battle step 9 begins. Battle step 9
([`Ov002_TriggerAfterDamageEffects`](../src/overlay002/Ov002_TriggerAfterDamageEffects.c)) runs the same test
for a defending Timeater and queues it a second time, because its effect record has no activation guard and
battle destruction only runs in step 10. Timeater visibly triggers twice for one destroyed monster and
[`Ov002_ResolveApplyOpposingPlayerEffectByTurn`](../src/overlay002/Ov002_ResolveApplyOpposingPlayerEffectByTurn.c) adds two identical marks, though both expire
together so only one Main Phase 1 is skipped.

**217. Chthonian Polymer reads past the field slots.**
[`Ov002_ResolveChthonianPolymer`](../src/overlay002/Ov002_ResolveChthonianPolymer.c) looks up the opponent's
Fusion Monster with [`Ov002_FindCard`](../src/overlay002/Ov002_FindCard.c) and uses the returned area directly
as an index into the 12-element `slots` array. If a chained trap such as Ring of Destruction or Bottomless
Trap Hole moves the monster to the Graveyard (`14`) or removes it from play (`15`),
[`Ov002_CanResolveLink`](../src/overlay002/Ov002_CanResolveLink.c) still runs the effect and it reads into the
opponent's hand array (`hand[10]` or `hand[15]`). Because a Fusion Monster's copy number never appears in the
hand, the copy check fails and no visible effect is known.

**218. Damage Polylizer reads past the field slots.** When Giant Germ triggers in the Graveyard after battle,
[`Ov002_HandleSlotDepartureEffects`](../src/overlay002/Ov002_HandleSlotDepartureEffects.c) packs area 14 (`GRAVE`) as its slot, and
Damage Polylizer can chain to it when both Decks have cards.
[`Ov002_ResolveDamagePolylizer`](../src/overlay002/Ov002_ResolveDamagePolylizer.c) reads `slots[14].card` past
the twelve-entry field array (landing on `hand[10]`) to match the copy before calling
[`Ov002_DisableSlotCopyAndShowNegation`](../src/overlay002/Ov002_DisableSlotCopyAndShowNegation.c), even
though that callee already checks `area <= FIELD_SLOT`. Because the Graveyard copy does not match `hand[10]`,
the negation animation (`SCREEN_NEGATION`) is skipped, while the negation flags are still set and both players
still draw a card.

**219. Three monsters credit Rod of Silence - Kay'est with destroying a Trap.** When a Trap Card targets
Tyrant Dragon, Fiend Skull Dragon or Ancient Gear Engineer,
[`Ov002_ResolveChain`](../src/overlay002/Ov002_ResolveChain.c) shows the monster activating but passes the
Equip Spell's ID to [`Ov002_DestroySlotBySourceId`](../src/overlay002/Ov002_DestroySlotBySourceId.c) instead of
the monster's ID. [`Ov002_CanMoveSlotByEffect`](../src/overlay002/Ov002_CanMoveSlotByEffect.c) and
[`Ov002_MarkLeavingSlots`](../src/overlay002/Ov002_MarkLeavingSlots.c) then treat the destruction as a Spell
effect rather than a monster effect, whereas the Archfiend branches pass the monster's own ID. Because
[`Ov002_GetSpellImmunityMask`](../src/overlay002/Ov002_GetSpellImmunityMask.c) returns zero for back-row zones
and no Trap in [`Ov002_HandleSlotDepartureEffects`](../src/overlay002/Ov002_HandleSlotDepartureEffects.c) distinguishes that ID while
face-up, no visible effect is known.

**220. Enchanting Fitting Room can show the same card more than once.** Activation needs at least four cards
in the Deck
([`Ov002_CanActivateEnchantingFittingRoom`](../src/overlay002/Ov002_CanActivateEnchantingFittingRoom.c)), but
a chained draw such as Reckless Greed can leave fewer at resolution.
[`Ov002_ResolveEnchantingFittingRoom`](../src/overlay002/Ov002_ResolveEnchantingFittingRoom.c) saves only the
remaining copies and leaves the later target words at zero, which never matches any card in
[`Ov002_CommandReorderDeckCard`](../src/overlay002/Ov002_CommandReorderDeckCard.c), yet still runs all four
passes as long as the Deck is not empty. With two Spells left, the top card is flipped and queued for display
again on the third and fourth passes. The live on-screen display was not tested.

**221. Enchanting Fitting Room ignores Barrier Statues.**
[`Ov002_ResolveEnchantingFittingRoom`](../src/overlay002/Ov002_ResolveEnchantingFittingRoom.c) checks only
[`Ov002_CanSpecialSummon`](../src/overlay002/Ov002_CanSpecialSummon.c) and free zones before calling
[`Ov002_StartSpecialSummonAskPosition`](../src/overlay002/Ov002_StartSpecialSummonAskPosition.c), unlike
[`Ov002_ResolveMonsterGate`](../src/overlay002/Ov002_ResolveMonsterGate.c), which also checks
[`Ov002_CanSpecialSummonCard`](../src/overlay002/Ov002_CanSpecialSummonCard.c). Neither
[`Ov002_CanActivateEnchantingFittingRoom`](../src/overlay002/Ov002_CanActivateEnchantingFittingRoom.c) nor
[`Ov002_StartSpecialSummon`](../src/overlay002/Ov002_StartSpecialSummon.c) reaches
[`Ov002_IsSummonAttributeValueAllowed`](../src/overlay002/Ov002_IsSummonAttributeValueAllowed.c). A picked-up
Level 3 or lower Normal Monster of a forbidden Attribute is therefore Special Summoned despite an active
Barrier Statue.

**222. Parasite Paracide ignores Barrier Statues.** When a player draws a marked Parasite Paracide (EARTH),
[`Ov002_ResolveParasiteParacide`](../src/overlay002/Ov002_ResolveParasiteParacide.c) destroys it in hand only
if no Monster Zone is free or [`Ov002_CanSpecialSummon`](../src/overlay002/Ov002_CanSpecialSummon.c) forbids
summons in general. It never calls
[`Ov002_IsSummonAttributeValueAllowed`](../src/overlay002/Ov002_IsSummonAttributeValueAllowed.c), and neither
[`Ov002_StartSpecialSummon`](../src/overlay002/Ov002_StartSpecialSummon.c) nor
[`Ov002_RunSpecialSummonPlacement`](../src/overlay002/Ov002_RunSpecialSummonPlacement.c) makes that test
either. With any of the five non-EARTH Barrier Statues active, Parasite Paracide is still Special Summoned in
face-up Defense Position and deals 1,000 damage, contrary to the English texts of the Statues.

**223. The First Sarcophagus can overwrite five cards in its own Deck.**
[`Ov002_ResolveTheFirstSarcophagus`](../src/overlay002/Ov002_ResolveTheFirstSarcophagus.c) does not check
whether [`Ov002_FindFreeSpellZone`](../src/overlay002/Ov002_FindFreeSpellZone.c) returned −1 before queuing
the move. If both players have at most five cards on the field, the Sarcophagus controller has five with an
empty Spell & Trap Zone, and Spatial Collapse is chained to the End Phase effect, no usable zone remains at
resolution. [`Ov002_QueueMoveCopyToSlot`](../src/overlay002/Ov002_QueueMoveCopyToSlot.c) packs −1 as area 31,
and [`Ov002_InitSpellOrTrapSlot`](../src/overlay002/Ov002_InitSpellOrTrapSlot.legacy_sp3.c) clears and writes
20 bytes at offset `0x29c` of [`Ov002Player`](../include/game/ov002_duel.h), overwriting `deck[15]` to
`deck[19]`. The chosen Sarcophagus leaves the hand or Deck without appearing on the field, the Deck is
shuffled with the overwritten entries, and the counter still advances; the move animation for area 31 was not
tested.

**224. Unequipping a Union onto a full field can write through slot 255.** If Call of the Haunted fills the
last Monster Zone in response, [`Ov002_FindFreeMonsterZone`](../src/overlay002/Ov002_FindFreeMonsterZone.c)
returns −1. With Special Summons still allowed,
[`Ov002_ResolveUnionEquipOrSummon`](../src/overlay002/Ov002_ResolveUnionEquipOrSummon.c) destroys the Union
but advances to step `0x7f`. It counts the action in duel record `0x31` only for the local player.
[`Ov002_QueueAddSlotEffect`](../src/overlay002/Ov002_QueueAddSlotEffect.c) packs −1 as 255.
[`Ov002_AppendSlotEffect`](../src/overlay002/Ov002_AppendSlotEffect.c) reads `slots[255].chain` at
`DUEL.records[208].chain` on side 0 or the second halfword of `DUEL.nodes[245]` on side 1. If zero, it writes
the new index there. Otherwise it follows the links and writes to the last node’s `next` field if it reaches
the end. No visible consequence is proved.

**225. Equipped Union monsters ignore Barrier Statues.**
[`Ov002_CanActivateUnionEquipOrSummon`](../src/overlay002/Ov002_CanActivateUnionEquipOrSummon.c) checks the
once-per-turn limit. [`Ov002_ResolveUnionEquipOrSummon`](../src/overlay002/Ov002_ResolveUnionEquipOrSummon.c)
checks that the same card is still in its zone. Both require a free Monster Zone and permission from
[`Ov002_CanSpecialSummon`](../src/overlay002/Ov002_CanSpecialSummon.c) to Special Summon from the Spell and
Trap Zone. Neither checks the monster's Attribute, and
[`Ov002_StartSpecialSummon`](../src/overlay002/Ov002_StartSpecialSummon.c) skips that check too. On a later
turn, a LIGHT Y-Dragon Head equipped to X-Head Cannon can Special Summon itself in Attack Position even with
Barrier Statue of the Abyss active.

**226. Self-flipping monsters can turn a replacement monster face down.**
[`Ov002_ResolveSetSelfFaceDownDefence`](../src/overlay002/Ov002_ResolveSetSelfFaceDownDefence.c) passes the
activating slot straight to [`Ov002_TrySetFaceDownDefence`](../src/overlay002/Ov002_TrySetFaceDownDefence.c)
without checking whether the original copy is still there, unlike
[`Ov002_ResolveTurnSelfToDefence`](../src/overlay002/Ov002_ResolveTurnSelfToDefence.c), and
[`Ov002_CanResolveLink`](../src/overlay002/Ov002_CanResolveLink.c) does not require the same copy for
monsters. With five monsters on the field, activating Guardian Sphinx and chaining Spiritual Earth Art -
Kurogane to Tribute the Sphinx and revive an EARTH monster such as Gemini Elf puts the new monster in the
Sphinx's old zone, where the Sphinx's effect turns it face down. Swarm of Scarabs, Swarm of Locusts, Stealth
Bird and Moai Interceptor Cannons share this function.

**227. Spell Vanishing misses A Legendary Ocean in the hand when negating Umi, and vice versa.** All six EUR
card texts (English, Japanese, French, German, Italian and Spanish) state that A Legendary Ocean's name is
treated as Umi and that Spell Vanishing sends all Spell Cards of the same name from the opponent's hand and
Deck to the Graveyard. [`Ov002_ResolveSpellVanishing`](../src/overlay002/Ov002_ResolveSpellVanishing.c)
compares exact card IDs in its hand loop, whereas
[`Ov002_SendDeckCardsToGraveOrRemoveByName`](../src/overlay002/Ov002_SendDeckCardsToGraveOrRemoveByName.c) uses
[`Card_HasSameName`](../src/main/Card_HasSameName.c), which groups Umi and A Legendary Ocean. Negating one
sends copies of the other from the Deck to the Graveyard but leaves copies in the hand untouched.

**228. Royal Command marks itself negated when chained to a Flip Effect.** When chained to a Flip Effect
monster, [`Ov002_ResolveRoyalCommand`](../src/overlay002/Ov002_ResolveRoyalCommand.c) sets `activationNegated`
and `effectNegated` on Royal Command itself (`p`) instead of the previous link (`q`).
[`Ov002_IsCardEffectNegated`](../src/overlay002/Ov002_IsCardEffectNegated.c) still checks for an active Royal Command and
negates the Flip Effect, because the Continuous Trap stays on the field. In
[`Ov002_ResolveChain`](../src/overlay002/Ov002_ResolveChain.c), however, the `activationNegated` flag skips
post-resolution activation triggers, so an active Chain Burst does not deal its 1,000 damage to Royal
Command's user.

**229. The Hex-Sealed Fusion monsters ignore a chained Barrier Statue.**
[`Ov002_ListCardsForSameAttributeTributeFusion`](../src/overlay002/Ov002_ListCardsForSameAttributeTributeFusion.c)
checks [`Ov002_IsSummonTypeAndAttributeAllowed`](../src/overlay002/Ov002_IsSummonTypeAndAttributeAllowed.c) on
activation, but [`Ov002_ResolveSummonStoredFusion`](../src/overlay002/Ov002_ResolveSummonStoredFusion.c)
rechecks only [`Ov002_CanSpecialSummon`](../src/overlay002/Ov002_CanSpecialSummon.c) and free zones before
calling [`Ov002_StartSpecialSummonAskPosition`](../src/overlay002/Ov002_StartSpecialSummonAskPosition.c). If a player tributes Thunder Dragon
and The Light - Hex-Sealed Fusion for Twin-Headed Thunder Dragon and the opponent chains Call of the Haunted
to revive Barrier Statue of the Abyss, the LIGHT Fusion Monster is still Special Summoned. The same applies to
the Dark and Earth Hex-Sealed Fusion monsters.

**230. Return Soul can shuffle a Deck even when its target left the Graveyard.**
[`Ov002_ResolveShuffleGraveTargetsIntoDeck`](../src/overlay002/Ov002_ResolveShuffleGraveTargetsIntoDeck.c)
takes an unsigned halfword from [`Ov002_FindCard`](../src/overlay002/Ov002_FindCard.c), so `index >= 0` always
passes. It ignores a zero return from
[`Ov002_QueueMoveCopyGraveToDeck`](../src/overlay002/Ov002_QueueMoveCopyGraveToDeck.c) and marks the player
found for each non-Fusion target. It calls
[`Ov002_QueueDeckShuffle`](../src/overlay002/Ov002_QueueDeckShuffle.c) once per marked player. If Return Soul
targets one non-Fusion monster destroyed this turn and Call of the Haunted revives it in response, that
player’s Deck still shuffles if it contains at least two cards. This can change a known top card. Hidden Book
of Spell, Ray of Hope and The Graveyard in the Fourth Dimension share the function.

**231. Success Probability 0% reads a stale Fusion Monster when the Fusion Deck is emptied first.**
[`Ov002_CanActivateSuccessProbability0`](../src/overlay002/Ov002_CanActivateSuccessProbability0.c) checks for
at least two Fusion Monsters only at activation, and
[`Ov002_ResolveSuccessProbability0`](../src/overlay002/Ov002_ResolveSuccessProbability0.c) never checks
whether any remain at resolution. If two copies are chained against two Fusion Monsters, the later one empties
the Fusion Deck and [`Ov002_RemoveExtraDeckCardByWord`](../src/overlay002/Ov002_RemoveExtraDeckCardByWord.c)
leaves the old entry in `extra[0]`. The earlier copy then calls
[`Ov002_Random`](../src/overlay002/Ov002_Random.c) with zero twice, advancing `randomSeed` and returning zero
each time, and passes the stale `extra[0].id` to
[`Ov002_SendDeckCardsToGraveOrRemoveByName`](../src/overlay002/Ov002_SendDeckCardsToGraveOrRemoveByName.c). No
extra card is sent because the Fusion Deck count is zero, so no direct on-screen fault is known beyond the two
extra random draws shifting later randomness.

**232. Dust Tornado can Set a Field Spell as a sixth card under Spatial Collapse.** All six EUR texts of
Spatial Collapse limit each player to five cards on the field, and
[`Ov002_HasSpellZoneForCard`](../src/overlay002/Ov002_HasSpellZoneForCard.c) blocks a Field Spell when the
Field Zone is empty at five cards.
[`Ov002_ListCardsForDustTornado`](../src/overlay002/Ov002_ListCardsForDustTornado.c) instead checks
[`Ov002_FindFreeSpellZone`](../src/overlay002/Ov002_FindFreeSpellZone.c) and exempts `ICON_FIELD`
unconditionally. With five cards including Dust Tornado and an empty Field Zone,
[`Ov002_ResolveDustTornado`](../src/overlay002/Ov002_ResolveDustTornado.c) and
[`Ov002_FilterRequestedHandCard`](../src/overlay002/Ov002_FilterRequestedHandCard.c) offer a Field Spell from
hand and [`Ov002_QueuePlaceSpellOrTrap`](../src/overlay002/Ov002_QueuePlaceSpellOrTrap.c) places it in slot
10, leaving six cards on the field until Dust Tornado goes to the Graveyard at the end of the chain.

**233. Ancient Gear Drill can Set a Field Spell past Spatial Collapse.**
[`Ov002_ListCardsForAncientGearDrill`](../src/overlay002/Ov002_ListCardsForAncientGearDrill.c) lists any Field
Spell (`icon == 2`) even when [`Ov002_FindFreeSpellZone`](../src/overlay002/Ov002_FindFreeSpellZone.c) refuses
at five cards under Spatial Collapse, instead of calling
[`Ov002_HasSpellZoneForCard`](../src/overlay002/Ov002_HasSpellZoneForCard.c), which requires an existing Field
Spell to replace. With Ancient Gear Drill itself as the fifth card on the field and an empty Field Zone, it
still offers Field Spells while refusing all other Spells, and
[`Ov002_ResolveSetSpellFromDeck`](../src/overlay002/Ov002_ResolveSetSpellFromDeck.c) Sets the choice into slot
10 as a sixth card during resolution before Drill leaves at the end of the chain.

**234. A turn skipped by Gamble can leave the duel stuck in the End Phase.**
[`Ov002_BuildChain`](../src/overlay002/Ov002_BuildChain.c) stores `EFFECTS.chainLength`, while
[`Ov002_ResolveChain`](../src/overlay002/Ov002_ResolveChain.c) decrements only `EFFECTS.count`, so an End
Phase trigger after step 2 (such as
[`Ov002_EndPhaseSpiritMonsters`](../src/overlay002/Ov002_EndPhaseSpiritMonsters.c) returning Asura Priest)
leaves `chainLength` nonzero when the turn ends. On the next turn, if a lost Gamble causes
[`Ov002_StartTurn`](../src/overlay002/Ov002_StartTurn.c) to set the skip-turn flag,
[`Ov002_RunDrawPhase`](../src/overlay002/Ov002_RunDrawPhase.c) and
[`Ov002_RunStandbyPhase`](../src/overlay002/Ov002_RunStandbyPhase.c) exit before their `chainLength` resets.
[`Ov002_RunEndPhase`](../src/overlay002/Ov002_RunEndPhase.c) step 1 then skips its reset because `skipTurn` is
set, and step 2 sees `chainLength != 0` and steps back to step 1 without end. The skipped turn never finishes.

**235. Removing an earlier pile card clears the next card's lasting effects.** For both the Graveyard and
removed cards, [`Ov002_RemoveCardAt`](../src/overlay002/Ov002_RemoveCardAt.c) takes a pointer `p` into the
pile, deletes the card there via [`Ov002_RemoveGraveCardAt`](../src/overlay002/Ov002_RemoveGraveCardAt.c) or
[`Ov002_DeleteRemovedCardAt`](../src/overlay002/Ov002_DeleteRemovedCardAt.c) (shifting the next card into
`*p`) and only then calls
[`Ov002_ClearEffectsReferringToCopy`](../src/overlay002/Ov002_ClearEffectsReferringToCopy.c) on `p`. When
Dimension Fusion summons an earlier removed monster in place through
[`Ov002_CommandMoveCopyAndSetSummonFlags`](../src/overlay002/Ov002_CommandMoveCopyAndSetSummonFlags.c), a card
hidden right behind it by Different Dimension Capsule slides into `*p` and loses its link. On the second
Standby Phase [`Ov002_RunStandbyPhase`](../src/overlay002/Ov002_RunStandbyPhase.c) reads −1 (packed as copy
1023), destroys Capsule, and [`Ov002_CommandMoveCopy`](../src/overlay002/Ov002_CommandMoveCopy.c) leaves the
card removed from play. The Graveyard path has the same fault for Graveyard-copy effects.

**236. A wrong-Level Normal Summon uses up Dora of Fate.** In
[`Ov002_RunSummon`](../src/overlay002/Ov002_RunSummon.c),
[`Ov002_QueueRemoveSlotEffect`](../src/overlay002/Ov002_QueueRemoveSlotEffect.c) removes all `DORA_OF_FATE`
effects from the player after every face-up Normal Summon on their turn, even when the summoned Level does not
match and `count` is zero. All six European texts of Dora of Fate (English, French, German, Italian, Spanish
and Japanese) inflict damage when a monster one Level lower is Normal Summoned during the next turn, with no
limit to the first Normal Summon. If a player targets a Level 4 monster, Normal Summons a Level 4 next turn,
and then Normal Summons a Level 3 with Ultimate Offering, the opponent takes no damage instead of 2,000.

**237. A removed card can appear face down because the second removed card is hidden.** When a card is sent to
the removed pile, [`Ov002_CommandDestroyCard`](../src/overlay002/Ov002_CommandDestroyCard.c),
[`Ov002_CommandDestroyInBattle`](../src/overlay002/Ov002_CommandDestroyInBattle.c) and
[`Ov002_CommandTributeCard`](../src/overlay002/Ov002_CommandTributeCard.c) set `to.index` to 1 instead of the
new top index, unlike [`Ov002_CommandRemoveFromPlay`](../src/overlay002/Ov002_CommandRemoveFromPlay.c). After
[`Ov002_AddToRemoved`](../src/overlay002/Ov002_AddToRemoved.c) appends the card face up,
[`Ov002_IsCardVisible`](../src/overlay002/Ov002_IsCardVisible.c) therefore checks `removedValues[1]` (the
second removed card). If one card is already removed, a second is removed face down by Different Dimension
Capsule (`0x80`), and a third is then destroyed or Tributed under Macro Cosmos,
[`Ov002_MoveBoardCardImmediately`](../src/overlay002/Ov002_MoveBoardCardImmediately.c) shows the third card
face down on top of the pile even though it counts as face up in the rules.

**238. Closing duel results writes into sound memory.**
[`Ov002_DrawResultRow`](../src/overlay002/Ov002_DrawResultRow.c) always uses two rows for player EXP, so
[`Ov002_UpdateDuelResults`](../src/overlay002/ov002_duelResults.c) stores `0x8001` as the continuation
entry in `rows[1]` (and similar `0x8000`-flagged values for spirit EXP or wrapped bonus names). When the
results close, [`Ov002_UpdateDialog`](../src/overlay002/Ov002_UpdateDialog.c) calls
[`Ov002_MarkDuelBonusSeen`](../src/overlay002/Ov002_MarkDuelBonusSeen.c) with `ids[i] - 4` for every row, and
unlike [`Ov002_IsNewDuelBonus`](../src/overlay002/Ov002_IsNewDuelBonus.c) it has no upper limit. For `0x8001`,
bonus 32,765 sets bit 29 of word 1,023 past the four-word table `gSave_DuelBonusSeenBits`, landing at
`gSoundWorkMemory + 0xa4c` (`0x021074a4` in EUR, `0x021073c4` in USA and JPN). No audible or visible effect is
known.

**239. Removing a hand card drops reveal marks at positions 33 and 65.**
[`Ov002_UpdateHandView`](../src/overlay002/Ov002_UpdateHandView.c) stores one reveal bit per hand card across
four 32-bit words in `hand->revealed`. When a card leaves the hand,
[`Ov002_RemoveCardFromHandView`](../src/overlay002/Ov002_RemoveCardFromHandView.c) shifts each word on its own
without carrying bit 0 of word `i` into bit 31 of word `i - 1`, then calls
[`Ov002_RefreshHandView`](../src/overlay002/Ov002_RefreshHandView.c). Removing an earlier card clears the
reveal mark of the 33rd or 65th card in a closed opposing hand before any shuffle, though no 33-card sequence
showing this in play was traced.

**240. Title 9 comes one duel late.** In [`Story_PrepareScript`](../src/main/Story_PrepareScript.c),
[`PlayerTitle_CheckRecipes`](../src/main/PlayerTitle_CheckRecipes.c) runs before
[`StoryEvent_HandleDuelEnd`](../src/main/StoryEvent_HandleDuelEnd.c) grants the duelist's recipe through
[`Recipe_UnlockOfDuelist`](../src/main/Recipe_UnlockOfDuelist.c), which sets the bit without rechecking. All
30 required recipes (1 to 22 and 25 to 32) are unlocked this way, and nothing else calls
`PlayerTitle_CheckRecipes`. After winning the last required recipe, title 9 stays locked until another
ordinary duel ends. USA and JPN have the same code.

**241. Both daily pack-shop sales repeat the same counts when they run together.**
[`PackShop_SellSome`](../src/main/PackShop_SellSome.c) restarts the random generator from
`gSharedState.frame`, which advances once per frame in [`Main_RunLoop`](../src/main/Main_RunLoop.c), and
leaves every pack's state unchanged. On a first shop visit from time slot 11
([`Ov008_LoadPacks`](../src/overlay008/Ov008_LoadPacks.c)), or at day's end when neither sale has run yet
([`SysWork_StartNewDay`](../src/main/SysWork_StartNewDay.c)), both sales execute in the same frame and draw
the exact same quantities. Without purchases or restocking, a pack in state 1 starting at 50 always ends at
50, 48, 46 or 44 rather than an odd stock. This is the same re-seeding pattern as case 138.

**242. After day 65,535 every new day is Monday and day-based waits stop.**
[`SysWork_AddDays`](../src/main/SysWork_AddDays.c) clamps the 16-bit `day` at 65,535, while
[`SysWork_StartDayAtTimeZero`](../src/main/SysWork_StartDayAtTimeZero.c) still resets the clock. Because
65,535 modulo 7 is 1, [`SysWork_GetWeekday`](../src/main/SysWork_GetWeekday.c) stays on Monday:
[`SysWork_StartNewDay`](../src/main/SysWork_StartNewDay.c) keeps running
[`PackShop_PlanDelivery`](../src/main/PackShop_PlanDelivery.c) and never reaches Tuesday's
[`PackShop_TakeDelivery`](../src/main/PackShop_TakeDelivery.c) or the weekend ship schedule. Any story wait
comparing `SysWork_GetDay()` with `system->storyDay + N` (such as
[`Story_HandleChapter5`](../src/main/Story_HandleChapter5.c) waiting three days after
[`Story_HandleChapter4`](../src/main/Story_HandleChapter4.c) marks the day) also cannot trigger once
`storyDay` is 65,535. Reaching day 65,535 from day 1 takes 65,534 day changes and was not tested in play.

**243. The building check in duelist placement is always zero.**
[`Ov011_PlacePeople`](../src/overlay011/ov011_place_people.c) masks the colour returned by
[`Ov011_GetHitMapColour`](../src/overlay011/ov011_hit_map.c) to its low four bits (`& 0xf`) and then tests
`(colour & 0xf0) != 0` to reject building tiles, so that test never fires. Checking all five area walk grids
against the hit maps in EUR (which match USA and JPN) shows that
[`Ov011_GetRandomFreeTile`](../src/overlay011/ov011_grid.cpp) already excludes every tile whose centre has
a nonzero high nibble (0 of 135 pass). No visible effect is known.

**244. Island hit-map reads include the next pixel at even x.** In
[`Ov011_GetHitMapColour`](../src/overlay011/ov011_hit_map.c), the `VIEW_ISLAND` branch masks `entry` with
`0x3ff` and then `0xf000`, making the palette always zero, and shifts the 4-bit tile byte without `& 0xf`. At
even `x` the whole byte is returned, putting the adjacent odd pixel in the high four bits: at `(120, 100)` the
EUR island hit map returns `85` instead of `5`, while `(121, 100)` returns `5`. Because every caller on the
island view ([`Ov011_ChooseSpot`](../src/overlay011/ov011_choice.c) and `Ov011_GetTouchedSpot`) keeps only the
low four bits and the island map uses palette zero throughout, no visible effect is known.

**245. Blend-weight updates never take their fast path.** When only the alpha weights change,
[`Ov000_UpdateScreens`](../src/overlay000/Ov000_UpdateScreens.c) masks `REG_BLDCNT` and `REG_DB_BLDCNT` with
`~BLDCNT_BLEND` (`~0x40`) and then tests `effect != BLDCNT_BLEND`. Because bit `0x40` was just cleared, the
test always succeeds and the `else` branch that writes only `REG_BLDALPHA` or `REG_DB_BLDALPHA` can never run.
Every weight-only update, such as [`Ov000_UpdateMenu`](../src/overlay000/Ov000_UpdateMenu.c) opening a menu,
instead calls [`G2x_SetBlendAlpha_`](../src/main/G2x_SetBlendAlpha_.c) to rewrite both registers with the
stored planes and weights. No visible effect is known.

**246. The story loader checks for an unformatted packed text filename.**
[`Ov000_LoadScriptTexts`](../src/overlay000/Ov000_LoadScriptTexts.c) calls
[`File_Exists`](../src/main/Memory_Init.c) on `gOv000_PackedTextsFormat` (`"BSC/SCR_Text%s.LZ.bin"`) before
inserting the language suffix with `OS_SPrintf` inside the `if` branch. Because `File_Exists` opens the path
unchanged, it checks for a literal `%s` filename and cannot detect a language-specific packed file. All three
regions ship only unpacked `BSC/SCR_Text*.bin` files, so the fallback loads them normally and no visible
effect is known.

**247. A long wait can stop spirits appearing.**
[`Area_GetSpecialDuelistChance`](../src/main/Area_GetSpecialDuelistChance.c) multiplies the wait in 32 bits
before dividing. At school level 10 with no intervening duels and the usual spirit factor, the score falls
from 10,485 to zero at 10,483 days. Every map roll that day skips spirits. The long wait was checked in the
code only.

**248. Wi-Fi setup accepts a broadcast address.**
[`DWC_BACKUPlCheckIp`](../src/main/DWC_BACKUPlCheckIp.legacy_sp3.c) accepts 192.168.1.255 with a 255.255.255.0
mask. Both the settings menu and the saved-record check use it. The menu can save the subnet's broadcast
address as the console's own address. No connection was tried.

**249. The code entry screen can add a confirmed friend again.**
[`DWC_GetFriendKey`](../src/main/DWC_GetFriendKey.c) returns zero once the code has been replaced by a profile
ID. [`Ov016_PressCodeKey`](../src/overlay016/Ov016_PressCodeKey.sp1p2.c) uses that return value to check for
duplicates. If a slot is free, the menu says the code was recorded and adds another entry. How long the
duplicate stays depends on the next sync.

**250. A puzzle can inherit the Wi-Fi turn clock.** [`Duel_SetUpPuzzle`](../src/main/Duel_SetUpPuzzle.c) leaves the
timer switch set by a duel with a stranger. The puzzle's start command loads 10,800 ticks. The countdown can
appear and waiting too long at a choice can cost the puzzle. The sequence was traced in the code.

**251. Automatic IP ignores a lone secondary DNS server.** The settings menu accepts and saves a secondary server
on its own. [`DwcAp_ApplyDnsServers`](../src/main/DwcAp_ApplyDnsServers.legacy_sp3.c) returns if the primary
address is zero. The saved secondary server is never applied on the automatic IP path. No name lookup failure
was verified.

**252. Merging duplicates can wipe the next friend's key.**
[`DwcFriends_DeleteEntry`](../src/main/DwcFriends_DeleteEntry.legacy_sp3.c) clears the removed key in place.
When the second of two copies is removed, [`Ov004_MergeFriends`](../src/overlay004/Ov004_MergeFriends.c) skips
that roster row and reads the cleared key into the next one. The next friend can keep their name and lose
their Wi-Fi link.

**253. An existing buddy can stop a new confirmation being saved.**
[`DwcFriends_HandleAuthorisedProfile`](../src/main/DwcFriends_HandleAuthorisedProfile.legacy_sp3.c) suppresses
the notification if it finds any confirmed friend. After the initial sync, the skipped callback leaves the
game's save flag unset unless another change sets it. Disconnecting can leave the new confirmation out of the
save. A later sync can confirm the friend again.

**254. A failed friend lookup can leave the update waiting.**
[`DwcFriends_ReconcileBuddyList`](../src/main/DwcFriends_ReconcileBuddyList.legacy_sp3.c) goes into its
waiting phase even if it runs out of memory before a lookup starts. No result can come back to move it on. The
updating message can stay on screen with no buttons. Memory exhaustion was not reproduced in play.

**255. Retrying a failed server lookup loses memory.**
[`DwcMatch_InitServerReporting`](../src/main/DwcMatch_InitServerReporting.legacy_sp3.c) retries a failed
lookup by starting a new report over the old pointer. One call can lose up to four allocated blocks. No
visible effect is known.

**256. Matchmaking mistakes 16 for 10 in the local address.** When a peer's listing has no private address,
[`DwcMatch_StartPeerConnection`](../src/main/DwcMatch_StartPeerConnection.legacy_sp3.c) chooses address
negotiation for 16.x.x.x. It skips negotiation for 10.x.x.x and sends that local address to the other player.
This can stop a connection if the other console cannot reach the local address. No match was tried.

**257. A closed server list can leave the opponent search waiting.**
[`DwcMatch_UpdateMatch`](../src/main/DwcMatch_UpdateMatch.legacy_sp3.c) drops the error when the server list
connection closes. If it closes before the first result and the other services keep working, the search can
sit without a retry. The 30-second option needs a peer before it can help. Cancel is still available.

**258. Wi-Fi matchmaking reports the old local address after reconnecting.**
[`GsReport_InitReporting`](../src/main/GsReport_InitReporting.legacy_sp3.c) reads the local address only while
its global count is zero. It keeps sending the saved address after a reconnect changes it. Whether that
prevents two consoles on the same network from connecting is unproved.

**259. A failed sound read counts as complete.** [`Sound_ReadArchiveFile`](../src/main/Sound_ReadArchiveFile.c)
reports the byte count even if the ROM read fails for lack of a free lock ID. The load queue can then mark
unread data as ready. Lock exhaustion during play is unproved, and no audible effect is known.

**261. Unsent deck fragments can carry over to the next local wireless connection.**
[`Wireless_SendNext`](../src/main/Wireless_OnSent.c) keeps unsent packets when the consoles disconnect. On
reconnect it sends the old fragments first. The next console could get stuck waiting for a channel 2 message
behind an old channel 3 deck message.

**262. A rejected local wireless send stops the send queue.** [`Wireless_SendNext`](../src/main/Wireless_OnSent.c)
discards the packet and leaves the sender busy even if the send never starts. The callback never arrives, so
later packets wait until wireless is reinitialised. A duel or trade could stall, but how often the send fails
is unknown.

**263. Mirror Wall halves Skyscraper's bonus on Wildheart.**
[`Ov002_ComputeBattleStats`](../src/overlay002/Ov002_ComputeBattleStats.c) counts Mirror Wall when it halves
the bonus on Elemental Hero Wildheart, who is immune to Traps. Against Cyber Dragon in Attack Position,
Wildheart gets 2,000 ATK instead of 2,500. Wildheart loses the battle by 100 instead of winning by 400.

**264. Metalmorph takes ATK from an attacker facing a 0 ATK monster.**
[`Ov002_ComputeBattleStats`](../src/overlay002/Ov002_ComputeBattleStats.c) uses Kinetic Soldier's raw −650 ATK
under Reverse Trap before setting the value to zero. Metalmorph then subtracts 325 ATK from Celtic Guardian.
Against Kinetic Soldier in Attack Position, that leaves 775 damage instead of 1,100.

**265. A direct-attack prediction reads past a row of monster stats.**
[`Ov002_ComputeBattleStats`](../src/overlay002/Ov002_ComputeBattleStats.c) copies the defender's cached stats
for slot 5, beyond the five monster slots. Direct damage uses the attacker's ATK and the predictor restores
the battle state. No visible effect is known.

**266. Prohibition in hand can show another card's name.**
[`Ov002_DrawCardInfo`](../src/overlay002/Ov002_DrawCardInfo.c) checks for a declared name even when
Prohibition is in the hand. For the second card in player 0's opening hand, that lookup reads the fourth card.
The panel can alternate between the two names while the cursor stays on Prohibition.

**267. End of the World can refuse a valid pair of Tributes.**
[`Ov002_CanChooseRitualTribute`](../src/overlay002/Ov002_RitualSpellMatchesMonster.c) fills its 42 places from
the hand first. With Infinite Cards active, 42 Level 5 or 6 monsters beside Demise, King of Armageddon can
crowd out the other Level 4 field monster. The spell cannot be activated even though the two Level 4 monsters
make the required total of 8.

**268. The transfer sender can wait after the download.**
[`Ov004_BootMbChildren`](../src/overlay004/Ov004_BootMbChildren.legacy_sp3.c) moves the sender to multiboot
state 4 as soon as it queues a start request. If the only receiving console leaves before its next finished
packet, the sender removes it and stays in state 4. The sending screen has no timeout or Cancel input for this
case.

**269. A search setting can skip the friend duel menu.**
[`Ov004_CloseSearch`](../src/overlay004/Ov004_CloseSearch.c) carries Match into Friends, where opening the
list only clears the menu setting. On a fresh start the random handshake can treat the first connection as a
match in progress. One console can go on towards the match while the other is still choosing.

**270. A full access point list can keep old icons.**
[`Ov004_CollectNetworks`](../src/overlay004/Ov004_CollectNetworks.legacy_sp3.c) stops reading the whole report
when an unfamiliar address cannot fit in the 20 slots. A later entry for an already listed network can miss
its update. The list can show the old signal or security icon if another scan does not replace it first.

**271. WARP can mistake a longer name for its setup network.**
[`Ov004_CompareWarpScans`](../src/overlay004/Ov004_CompareWarpScans.thumb.c) checks for the exact name
`******` in the new scan, but accepts any name starting with it in the old scan. A longer open name can make
the newly opened `******` look as if it was already there. Setup could time out if the other search path finds
no match.

**272. The access point list reads a name past the end.** At the bottom of a full list,
[`Ov004_DrawAccessPointName`](../src/overlay004/Ov004_DrawAccessPointName.legacy_sp3.c) looks for a name in
slot 20 before checking that there are only 20 slots. The bytes come from the scan request that follows the
list. No visible effect is known because the function leaves before drawing that row.

**273. Receive Recipe never uses its pressed picture.** [`Ov004_DrawMenu`](../src/overlay004/Ov004_DrawMenu.c)
compares the four row numbers with the choice number to draw a pressed button. Receive Recipe is choice 4 on
row 3, so holding the stylus on it leaves the button picture unchanged. The arrow still points to the right
row.

**274. Closing a top message clears tiles for the bottom screen.**
[`Ov004_FreeCanvas`](../src/overlay004/Ov004_FreeCanvas.legacy_sp3.c) clears the main engine's tiles even when
freeing the top message, whose tiles were sent to the sub engine. This clears tiles in the bottom screen's
background instead. No visible effect is known.

**275. AOSS ignores Cancel during its final wait (EUR).** After the search succeeds,
[`Ov004_HandleAossSearchAnswer`](../src/overlay004/Ov004_HandleAossSearchAnswer.legacy_sp3.c) ignores Cancel
because the search task has been cleared. The game still reads input during a wait of 1,080 frames. Pressing
B, tapping Cancel or closing the lid during that wait cannot prevent the save.

**276. A transfer can count the same reply twice.**
[`Ov004_HandleMovePackets`](../src/overlay004/Ov004_HandleMovePackets.legacy_sp3.c) counts the last NEXT again
when the wireless share has no new set. If the count was odd, the sender moves to the next block without a
fresh reply. No visible transfer failure is known.

**277. Finding a console can override Cancel.**
[`Ov004_HandleMoveWaitAnswer`](../src/overlay004/Ov004_HandleMoveWaitAnswer.legacy_sp3.c) requests the Back
sound and schedules the close while the transfer task can still report a console. If it finds one on that
frame, the result sends the player to the transfer question anyway.

**278. WARP can carry on after Cancel.**
[`Ov004_HandleWarpStep1Answer`](../src/overlay004/Ov004_HandleWarpStep1Answer.legacy_sp3.c) plays Back but
keeps the success result if the first scan finished on that frame. The game opens step 2 anyway. The same
timing can carry the player from step 2 to step 3.

**279. A failed wireless reset loses its error number.**
[`Ov004_HandleWhReset`](../src/overlay004/Ov004_HandleWhReset.legacy_sp3.c) changes to phase 9 before trying
to store the error. The error setter ignores writes in phase 9, so the old value stays. No visible effect is
known.

**280. The fourth Wi-Fi friend opens the deck editor.**
[`Ov004_LeaveForDuelOrDeck`](../src/overlay004/Ov004_LeaveForDuelOrDeck.c) reads the selected friend row as a menu choice.
When the joining player picks the fourth row and both players agree to duel, that row's number sends the
joining console to the deck editor. The waiting console takes the duel path.

**281. A failed AOSS search can show success.**
[`Ov004_OpenAossSearch`](../src/overlay004/Ov004_OpenAossSearch.legacy_sp3.c) starts another search without
clearing the previous success flag. If the next search finds several AOSS networks, dismissing the error leads
to the success message and sound. The game saves the current profile and discards the failed search's
settings.

**282. A scroll arrow can select a wireless opponent.**
[`Ov004_ReadConsoles`](../src/overlay004/Ov004_ReadConsoles.c) and
[`Ov004_ReadFriends`](../src/overlay004/Ov004_ReadFriends.c) treat the left eight pixels of the scroll bar as
part of the list too. At the top of a four-entry list, tapping the down arrow there can start a connection to
a free fourth entry.

**283. The bottom of the console list reads past its timers.**
[`Ov004_ReadConsoles`](../src/overlay004/Ov004_ReadConsoles.c) asks for five rows at the bottom of a 32-row
list. The fifth lookup reads the first word of the send queue as a timer. No visible effect is known.

**284. The Wi-Fi friend cursor can disappear.** [`Ov004_ReadFriends`](../src/overlay004/Ov004_ReadFriends.c) leaves
the cursor hidden after a touch in the last two pixels of a row or after entry through the search settings
shortcut. The direction buttons still move the selection without a visible cursor.

**285. The Wi-Fi list can miss a waiting friend.** [`Ov004_ReadFriends`](../src/overlay004/Ov004_ReadFriends.c)
counts the first 32 watch entries in a session that can hold 60 friends. Offline friends keep their slots, so
the list can keep showing its searching status when the only waiting friend is in slot 32 or later.

**286. One press of B cancels a choice and drops the link.** In the local wireless menu,
[`Ov004_ReadMenuReturn`](../src/overlay004/Ov004_ReadMenuReturn.c) sees B again after it has taken back a
choice. In the older game's purchase prompt,
[`Ov004_ReadOldGameTradeReturn`](../src/overlay004/Ov004_ReadOldGameTradeReturn.c) sees B again after the
prompt has chosen No. Both return handlers request a link reset and send the player to the console list.

**287. The Search button changes a text width.**
[`Ov004_ReadSearchSettings`](../src/overlay004/Ov004_ReadSearchSettings.c) treats Left or Right on Search as a
change to a fifth setting. This flips the low bit of the first stored text width, plays the cursor sound and
flashes the button. No change to the drawn text was established.

**288. Refusing a trade can leave the cursor on a missing button.**
[`Ov004_ReadTrade`](../src/overlay004/Ov004_ReadTrade.c) selects No when the player presses B or taps No. The
game removes the Yes and No buttons and keeps the old row selected. The cursor disappears and A does nothing
until the player moves to a valid row.

**289. The right edge of the tenth trade slot ignores taps.**
[`Ov004_ReadTrade`](../src/overlay004/Ov004_ReadTrade.c) stops accepting card touches at x = 239. The tenth
slot's cursor area runs from x = 222 to 241 in both rows. A tap on its last three pixels leaves the selection
where it was.

**290. Cancel can lose to the last frame of an access point search.**
[`Ov004_RunAccessPointSearch`](../src/overlay004/Ov004_RunAccessPointSearch.legacy_sp3.c) checks the results
after accepting Cancel. On frame 300 of the search, it can still open the access point list or show an error.

**291. Settings Saved requests the same sound twice.**
[`Ov004_RunSettingsSaved`](../src/overlay004/Ov004_RunSettingsSaved.legacy_sp3.c) sends two confirmation sound
requests on one OK, in the same frame. Whether they produce an audible difference is unknown.

**292. Cancelling WARP can leave the error box open.**
[`Ov004_RunWarpStep1`](../src/overlay004/Ov004_RunWarpStep1.legacy_sp3.c) opens the error box before it checks
B and the lid. Either can still answer the locked bar and send the game back to the slot menu without closing
the box. The menu takes input behind it. Steps 2 and 3 do the same.

**293. The game tries to join a friend without a new choice.**
[`Ov004_ShowFriendError`](../src/overlay004/Ov004_ShowFriendError.c) leaves the old row selected after a
failed join. If the friend has gone offline and a waiting friend takes that row in the rebuilt list, the game
tries to join the new friend. When Friends first opens,
[`Ov004_WaitForFriendChoice`](../src/overlay004/Ov004_WaitForFriendChoice.c) can also read the menu's choice
of 2 as the third row before the fade clears it. Both attempts require a waiting friend with room in the first
group checked.

**294. The Friends list can keep the search menu instruction.**
[`Ov004_ShowFriendsStatus`](../src/overlay004/Ov004_ShowFriendsStatus.c) redraws only when its saved status
changes. The search menu replaces the instruction, and opening Friends again keeps the saved status. If the
list still has the same status, the search menu instruction stays until the status changes.

**295. Cancelling a settings transfer can still open the transfer question.**
[`Ov004_StepMove`](../src/overlay004/Ov004_StepMove.legacy_sp3.c) can find a console in the frame that queues
the cancellation. The game records the console before the cancel task runs. It begins to close the link and
still asks whether to transfer the settings.

**296. A successful settings transfer frees work the radio still uses.**
[`Ov004_StopMove`](../src/overlay004/Ov004_StopMove.legacy_sp3.c) marks the transfer closed without ending the
wireless link. The next update frees the driver's work area while the radio still has a pointer to it. A later
reply could use that memory. No visible effect is known.

**297. Leading spaces can hide a deck name while it is being typed.** In English, enter four spaces and twelve Ws
in an empty deck name. [`Ov005_DrawKeyboardText`](../src/overlay005/Ov005_DrawKeyboardText.c) puts the whole
word past the right edge, so the twelfth W makes all the letters disappear. Deleting it brings back eleven Ws.
OK trims the spaces.

**298. Opening a pack starts the script through the wrong address.**
[`Ov008_StartOpeningScript`](../src/overlay008/Ov008_StartOpeningScript.c) passes the command list to
Script_Start. It clears a bit that is already zero in the first command word, and the live script is already
ready to run. No visible effect is known.

**299. An empty classroom visit loads its script twice.**
[`Ov013_UpdateAcademy`](../src/overlay013/Ov013_UpdateAcademy.c) loads the no-event script and then asks
Ov013_StartPlaceScript to load the same file. The second copy replaces the first before it runs. The code
shows an extra load and one message, with no visible delay established.

**300. Leaving the closet requests the return sound twice.**
[`Ov017_UpdateMenu`](../src/overlay017/Ov017_UpdateMenu.c) requests the return sound after B or Back has
already requested it in the same frame. The sound is limited to one copy, so a queued first request uses the
same slot as the second. No audible difference is known.

**455. Long decimal constants always round up.** [`__str2dec`](../src/main/__str2dec.c) compares the 33rd
character with the number 5, so even the character '0' makes it add one to the last digit kept.
The [digits of two to the power minus 64](../src/main/data/gTwoPowMinus64Digits.c) have '0' there,
and [those for minus 53](../src/main/data/gTwoExpMinus53Digits.c) have '2'.
[`__two_exp`](../src/main/__two_exp.c) uses both strings. No wrong number on screen was found.

**456. Decimal subtraction rounds the wrong way and takes one from the wrong place.**
[`__dec2num`](../src/main/__dec2num.c) compares the distances from the input to two nearby numbers.
When part of the smaller number falls beyond digit 32, [`__minus_dec`](../src/main/__minus_dec.c)
subtracts an extra one for less than half a unit and none for more than half.
For 0.1 the lower neighbour starts one place later, so the extra one comes off digit 2 instead of 32.
No input from play was found that changes the final choice.

**457. Two monsters credit Fiend Skull Dragon with destroying a linked Trap.**
When [the field is checked again](../src/overlay002/Ov002_RecheckFieldEffects.c),
[`Ov002_RecheckSlotLinks`](../src/overlay002/Ov002_RecheckSlotLinks.c) gives Fiend Skull Dragon's number
even for Tyrant Dragon and Ancient Gear Engineer. This is a separate call from case 219.
All three count as monsters in [the destruction check](../src/overlay002/Ov002_MarkLeavingSlots.c).
No duel was found where the wrong number changes the outcome.

**459. Sleep and power off use unset light settings after a failed read.**
If [another request is busy](../src/main/PMi_ReadRegisterAsync.legacy.c),
[`PM_GetBackLight`](../src/main/PM_GetBackLight.legacy.c) returns without setting either value.
[Closing the lid](../src/main/Main_RunLoop.c) can lead to
[`PM_GoSleepMode`](../src/main/PM_GoSleepMode.legacy.c), which puts both values into the sleep request.
With the screens off, [the power-off routine](../src/main/PM_ForceToPowerOffAsync.legacy.c)
also tests them to decide which lights to turn off. No failed read or wrong light state in play was proved.

## Only in USA and JPN

**48. R in the pack shop makes the wrong pack free.** The shop keeps the ordered copies of each pack, and a
working copy of those marks for the selected pack.
[`Ov008_GetTotalPrice`](../src/usa/overlay008/func_ov008_021ad8e8.c) uses the working copy for the selected
pack. [`Ov008_OrderNone`](../src/usa/overlay008/func_ov008_021ace98.c) clears the working copy and the order of
the pack under the cursor, but does not select that pack. The pack that was opened last is then priced at zero
while its order stays, and [`Ov008_InitOpeningPage`](../src/usa/overlay008/Ov008_OpenPack.c) hands out every
ordered copy. A Japanese player described the same trick on their own, and European players say that it does not
work. EUR [selects the pack first](../src/overlay008/Ov008_OrderNone.c).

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
[`Ov011_FindDuelistToTalkToInPlace`](../src/overlay011/ov011_place_people.c) skips anyone already met, so for a duelist inside a place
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

**143. The whole pack shop for the price of a few packs.** Case 48 makes one kind of pack free, and one copy of
another kind has to be paid for. That copy can be of the pack that is emptied next: order one copy of pack B,
open pack A and order all but one, press R on a third pack and buy. Then one of C and all of B, and so on. One
copy of pack A stays until the end: for the last kind, L on pack A does the same for the price of one more copy
([`Ov008_OrderAll`](../src/usa/overlay008/func_ov008_021acdcc.c)). In all that is the price of one pack for each
kind and one more. When the whole shop is sold out,
[`Ov008_FinishPackShop`](../src/usa/overlay008/func_ov008_021aad24.c) brings 20 to 40 new copies of each kind as
the player leaves. With all 26 kinds, which are only on sale late in the game, and 30 copies of each, 780 packs
would cost 4,050 DP instead of 117,000. The functions are the same in USA and JPN.

**187. Raizou forgets the player's name.** When Raizou Mototani loses a duel, from chapter 9 to the first part
of chapter 16, he says "(Player Name)... I mean, the great (Player Name)! Maybe I should serve you!". The
English text has the words typed in, where other texts have the mark that
[`Ov000_FillInNames`](../src/overlay000/Ov000_FillInNames.c) replaces. In JPN it shows when the console is not
set to Japanese. EUR has the mark. A player reported this.

**301. Two scripted map walks select the wrong spot (USA and JPN).** For goals 126 and 127,
[`Ov011_WalkToGoal`](../src/usa/overlay011/func_ov011_021d1858.c) copies spot numbers 4 (forest) and 7 (rocks)
from `gOv011_GoalPoints` into the map state before calling `Ov011_UpdateChoice`. The hit maps at those
coordinates give spot 2 (path) and spot 6 (harbour), which EUR reads with
[`Ov011_GetHitMapColour`](../src/overlay011/ov011_goal.c). Story script `CH03_1_1` uses goal 126, and
`CH10_6_4`, `CH23_3_0`, `CH23_6_0` and `CH34_4_0` use goal 127, so the highlight and spot picture can be wrong
while the walking path still goes to the right point. Whether an active highlight fade hides the update in
each scene was not tested.

**302. Cancelling an AOSS search can still save settings (USA and JPN).** Pressing B, tapping Cancel or
closing the lid during an AOSS search makes `Ov004_HandleAossSearchAnswer` lock the button bar and choose
`Ov004_CancelAossSearch`. When `Ov004_RunAoss` then returns success,
[`Ov004_RunAossSearch`](../src/usa/overlay004/func_ov004_021ec0dc.legacy_sp3.c) does not check for
cancellation, sets `gOv004_AossFound = 1` and replaces cancel with `Ov004_FinishAossSearch`. The locked bar
clears its answer on the frame task, so unless cancelled again, `Ov004_LeaveAossSearch` saves the profile and
shows the success screen; a failure return similarly replaces cancel with the error dialog. EUR checks
`gOv004_AossSearchTask == 0` first; live timing was not tested.

**303. Confirming a story choice by touch requests the sound twice (USA and JPN).** When a player confirms a
story choice by releasing the stylus on it,
[`Ov000_ReadMenuInput`](../src/usa/overlay000/func_ov000_021ae590.c) sets `flags.bits.confirm` and requests
sound 58 (`0x3a`). At the end of the same call it tests `flags.bits.confirm` and requests sound 58 again.
Pressing A sets the flag without the first request, and [EUR](../src/overlay000/Ov000_ReadMenuInput.c) omits
the first request for touch as well. [`Sound_PreparePlaybackEntry`](../src/main/Sound_PreparePlaybackEntry.c)
can suppress or replace a same-frame repeat depending on the sound's table entry, so no audible effect is
proved.

**304. Choosing a coin hand by touch requests the sound twice (USA and JPN).** On a touch release in one of
the three hand buttons, [`Ov003_ChooseHand`](../src/usa/overlay003/func_ov003_021cc768.c) requests sound 58
and returns 1. Its caller [`Ov003_PlayJanken`](../src/usa/overlay003/Ov003_PlayJanken.c) immediately requests
sound 58 (`SOUND_DECIDE`) again in the same frame. Pressing A leaves the sound to the caller, and
[EUR](../src/overlay003/Ov003_ChooseHand.c) omits the request in `Ov003_ChooseHand`. Because
[`Sound_PreparePlaybackEntry`](../src/main/Sound_PreparePlaybackEntry.c) can suppress or replace a same-frame
repeat, no audible effect is proved.

**458. The status screen leaves seven tiles uncleared (USA and JPN).**
[The status screen](../src/usa/overlay017/func_ov017_021b33c4.c) draws the points and spirit name
in seven rows of 17 tiles but clears only 112, leaving the last seven tiles of the bottom row untouched
by that clear. [Opening the closet](../src/usa/overlay017/Ov017_InitCloset.c) clears all video memory.
[Closing a list](../src/usa/overlay017/Ov017_ReadMenuInput.c) redraws the status. Whether old lettering remains
in those seven tiles is unknown.
[EUR](../src/overlay017/Ov017_ShowStatus.c) clears all 119.

## Likely faults

**16. Abyss Soldier and Fusion Sword Murasame Blade.** [`Ov002_FitsSlotDestructibleCardTarget`](../src/overlay002/Ov002_FitsSlotDestructibleCardTarget.c) calls
[`Ov002_CanEffectDestroySlot`](../src/overlay002/Ov002_CanEffectDestroySlot.c) to test destruction. That excludes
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

**67. Chain Energy charges for Fusion Materials.** [`Ov002_ResolveFusionSummon`](../src/overlay002/Ov002_ResolveFusionSummon.c) calls [`Ov002_PayChainEnergyCost`](../src/overlay002/Ov002_PayChainEnergyCost.c)
for each material from the hand, after the Spell itself was charged. Polymerization with two materials from the
hand costs 1,500 instead of 500. It could be intended.

**68. Dangerous Machine TYPE-6.** The text says that a 5 destroys one card of the opponent.
[`Ov002_ResolveDangerousMachineTYPE6`](../src/overlay002/Ov002_ResolveDangerousMachineTYPE6.c) accepts only monsters. Without one, a 5 does nothing. The text may be what
is wrong.

**93. Ojamuscle can be refused.** [`Ov002_CanActivateOjamuscle`](../src/overlay002/Ov002_CanActivateOjamuscle.c)
needs two matching monsters, but
[`Ov002_FitsSlotFaceUpMonsterForMassDestruction`](../src/overlay002/Ov002_FitsSlotFaceUpMonsterForMassDestruction.c)
leaves out the chosen target. Before the choice the empty value means the first zone of player 0. With Ojama
King and one other Ojama, one of them in that zone, only one is counted. Whether the target is empty for every
caller was not traced.

**94. Hallowed Life Barrier and Hero Spirit also protect monsters.**
[`Ov002_ComputeBattleDamage`](../src/overlay002/Ov002_ComputeBattleDamage.c) stops the destruction by battle for
both, as for Waboku. Only the text of Waboku promises that. It could be intended.

**95. Four texts that the code does not follow.** [`Ov002_ResolveMakiu`](../src/overlay002/Ov002_ResolveMakiu.c)
also destroys monsters whose DEF equals the ATK, where the text says lower. Blue Medicine gives 400 life points
to its user only
([`Ov002_ComputeEffectLifePointChanges`](../src/overlay002/Ov002_ComputeEffectLifePointChanges.c)), not to both
players. In [`Ov002_ResolveRigrasLeever`](../src/overlay002/Ov002_ResolveRigrasLeever.c) each player discards
from their own hand, not from the other's.
[`Ov002_ListCardsForHandSummonUpToLevelFour`](../src/overlay002/Ov002_ListCardsForHandSummonUpToLevelFour.c)
limits Major Riot to Level 4. The English texts may be what is wrong.

**116. The opponent's choice of who starts is shown wrongly.** From the second duel of a match on, the loser
chooses who begins, unless the last duel was a draw. [`Ov003_PlayJanken`](../src/overlay003/Ov003_PlayJanken.c)
skips the hands and with them the line that sets the first choice for both consoles. On the waiting one,
[`Ov003_AddOrderBars`](../src/overlay003/Ov003_AddOrderBars.c) should then light the second row until the
opponent moves. The final choice is sent and is right.

**132. A Monday without an exam.** [`StoryEvent_Prepare`](../src/main/StoryEvent_Prepare.c) looks at the story
first and leaves if it has a scene, so [`StoryEvent_CheckGoToSchool`](../src/main/StoryEvent_CheckGoToSchool.c)
does not start the exam. If chapter 33 ends from Friday to Sunday, the first scene of chapter 34
([`Story_HandleChapter34`](../src/main/Story_HandleChapter34.c)) takes that Monday morning, and nothing makes up
for the exam. This may be meant.

**176. A negated Gilasaurus still helps the opponent.** If Gilasaurus is Special Summoned from the hand, the
opponent may revive a monster. [`Ov002_RunSummonChoices`](../src/overlay002/Ov002_RunSummonChoices.c) lines that
up as soon as the summon begins, and [`Ov002_ResolveGilasaurus`](../src/overlay002/Ov002_ResolveGilasaurus.c)
does not look whether it succeeded. An opponent who stops the summon with Solemn Judgment gets the revival as
well. The English text says "if you do this". The Japanese one is less clear.

**188. One battle costs two protectors.** Heavy Mech Support Platform and the Dragon equipped to a Cyberdark
monster are each destroyed instead of the monster. If it has both,
[`Ov002_ComputeBattleDamage`](../src/overlay002/Ov002_ComputeBattleDamage.c) marks both, and
[`Ov002_ResolveBattleDestruction`](../src/overlay002/Ov002_ResolveBattleDestruction.c) destroys both, where one
would have been enough.

**305. The computer treats Sasuke Samurai #4 as certain to destroy a face-down defender.**
[`Ov002_AiPredictRemovalByEffect`](../src/overlay002/Ov002_AiPredictRemovalByEffect.c) groups Sasuke
Samurai #4 with Sasuke Samurai and the Mystic Swordsman LV monsters for face-down Defense Position targets.
[`Ov002_AiPredictAttack`](../src/overlay002/Ov002_AiPredictAttack.c) then returns an acceptable attack with
zero damage taken before checking whether the computer survives. In battle,
[`Ov002_StartDamageStep`](../src/overlay002/Ov002_StartDamageStep.c) triggers
[`Ov002_ResolveSasukeSamurai4`](../src/overlay002/Ov002_ResolveSasukeSamurai4.c), which destroys only on a
correct coin call, so a missed toss against high DEF can cost the computer its last life points. Whether
taking this gamble against set defenders was a mix-up with Sasuke Samurai or intended is not settled by the
code.

**306. Treasure Map can be played with fewer than two cards in the Deck.**
[`Ov002_CanActivateTreasureMap`](../src/overlay002/Ov002_CanActivateTreasureMap.c) needs a previous effect
that qualifies and a non-zero serial on Treasure Map. Unlike
[`Ov002_CanActivateSupercharge`](../src/overlay002/Ov002_CanActivateSupercharge.c) and
[`Ov002_CanActivateWithEnoughCardsToDraw`](../src/overlay002/Ov002_CanActivateWithEnoughCardsToDraw.c), it
never checks the Deck size. With one card left, chain Treasure Map to Giant Trunade.
[`Ov002_ResolveDrawThenDiscard`](../src/overlay002/Ov002_ResolveDrawThenDiscard.c) requests two draws.
[`Ov002_CommandDrawCards`](../src/overlay002/Ov002_CommandDrawCards.c) marks the second as failed.
[`Ov002_EvaluatePlayerWinResult`](../src/overlay002/Ov002_EvaluatePlayerWinResult.c) gives the opponent the
win. Neither the English nor the Japanese text sets a two-card minimum. Reckless Greed also lacks this check,
so this may be intended.

**307. Super Rejuvenation credits the controller of a tributed Dragon.** When a Dragon-Type monster on the
field is Tributed, [`Ov002_QueueSlotDeparture`](../src/overlay002/Ov002_QueueSlotDeparture.c) records both the
controller and the tributing player, but [`Ov002_HandleSlotDepartureEffects`](../src/overlay002/Ov002_HandleSlotDepartureEffects.c)
gives the Super Rejuvenation count to the controller. If a player uses Soul Exchange to Tribute an opposing
Dragon, [`Ov002_EndPhaseSuperRejuvenation`](../src/overlay002/Ov002_EndPhaseSuperRejuvenation.c) counts it for
the opponent instead, and the tributing player draws nothing for it. The game's Japanese and Spanish texts
count Dragons that the player Tributed, while the German and Italian texts say "your" Dragons and English and
French leave it implicit. Because
[`Ov002_QueueHandCardDeparture`](../src/overlay002/Ov002_QueueHandCardDeparture.c) likewise credits the hand's
owner on discards, it is not settled whether crediting the controller was unintended.

**308. De-Spell Germ Weapon does not require tributing every monster.**
[`Ov002_StartDeSpellGermWeapon`](../src/overlay002/Ov002_StartDeSpellGermWeapon.c) caps the number of Tributes
at the opponent's Deck size and also lets the player stop after picking at least one monster, then Tributes
only the chosen ones. With two non-Token monsters and one card left in the opponent's Deck, only one monster
is Tributed and the other stays on the field. All five European card texts in the game (English in EUR and
USA, French, German, Italian and Spanish) say to Tribute every non-Token monster on the field. The Japanese
text in JPN and EUR leaves the number open, so the code may follow it while the European translations are
wrong, though the Deck-size cap is not stated in Japanese either.

**309. Chthonian Blast deals damage for a monster that stays.**
[`Ov002_ResolveChthonianBlast`](../src/overlay002/Ov002_ResolveChthonianBlast.c) uses
[`Ov002_ResolveDestroyByExtremeStat`](../src/overlay002/Ov002_ResolveDestroyByExtremeStat.c) and
[`Ov002_FitsSlotFaceUpMonsterByStoredAttack`](../src/overlay002/Ov002_FitsSlotFaceUpMonsterByStoredAttack.c)
to pick a face-up monster with the lowest ATK, then ignores the result of
[`Ov002_DestroySlots`](../src/overlay002/Ov002_DestroySlots.c) and deals half of that ATK to both players. An
active Elemental Hero Wildheart survives because
[`Ov002_GetTrapImmunityMask`](../src/overlay002/Ov002_GetTrapImmunityMask.c) stops destruction in
[`Ov002_CanMoveSlotByEffect`](../src/overlay002/Ov002_CanMoveSlotByEffect.c), yet both players still lose 750
life points, unlike Ring of Destruction in
[`Ov002_ResolveDestroyAndDamageBoth`](../src/overlay002/Ov002_ResolveDestroyAndDamageBoth.c). In the EUR texts
only German ties the damage to the destroyed monster, while English, Japanese, French, Italian and Spanish
leave it open, so this may be intended.

**310. A weak saved network could use slot 1 settings.**
[`DwcAp_BuildScanList`](../src/main/DwcAp_BuildScanList.legacy_sp3.c) can leave zero names to match when no
rescan is due. If the final scan selects a weak result with an ordinary name,
[`DwcAp_NextMatchingNetworkKind`](../src/main/DwcAp_NextMatchingNetworkKind.legacy_sp3.c) falls back to slot
1. A network saved in slot 2 or 3 could fail to connect. The signal conditions were not tested.

**311. A friend search could save the wrong profile.**
[`DwcFriends_HandleSearchResults`](../src/main/DwcFriends_HandleSearchResults.legacy_sp3.c) checks each result
for an existing buddy. If the first buddy is further down the list, it saves the first profile anyway. The
parser accepts multiple results, but no reply with distinct profiles for one login name was established.

**312. A failed allocation can block later Wi-Fi checks.**
[`DwcNetCheck_StartCheck`](../src/main/DwcNetCheck_StartCheck.legacy_sp3.c) keeps the first work block when it
cannot allocate the HTTP request. Cleanup skips the block, and a later check rejects the leftover pointer.
Running out of memory at this point during play is unproved.

**313. A Wi-Fi receive queue can look empty when full.** [`PacketQueue_Add`](../src/main/PacketQueue_Add.c) lets
the write position meet the read position after an exact fill. The reader treats the two positions being equal
as empty and would miss the queued packets. An exact fill during play is unproved.

**314. Reading one local wireless message can spoil the next.** [`Wireless_Receive`](../src/main/Wireless_OnSent.c)
moves an unfinished message using a byte count that leaves out its two-byte header space. The last two bytes
already received stay behind, and later fragments leave the gap in place. The code shows the lost bytes, but
the timing and its effect in a duel are unproved.

**315. Skyscraper lets Burstinatrix attack with 1,000 ATK under Water Dragon.**
[`Ov002_ComputeBattleStats`](../src/overlay002/Ov002_ComputeBattleStats.c) adds Skyscraper's bonus after Water
Dragon has set the FIRE monster's ATK to zero. Against Kuriboh in Attack Position, Burstinatrix wins by 700.
Whether Water Dragon should still take priority during damage calculation is unclear.

**317. Leaving a failed access point search can hang.**
[`Ov004_LeaveAccessPointSearch`](../src/overlay004/Ov004_LeaveAccessPointSearch.legacy_sp3.c) retries stopping
the scan until it works, even if the radio never started. When the radio callback is unavailable during
initialisation, reset keeps returning an error and Back can leave the screen stuck. Whether this start failure
happens on a console is unknown.

**318. A USB search that fails to start can leave the game waiting.**
[`Ov004_OpenUsbGrant`](../src/overlay004/Ov004_OpenUsbGrant.legacy_sp3.c) shows the waiting screen even if the
first scan is refused. The timeout task is missing, and pressing Back then makes the game write through a null
pointer. Whether the radio refuses the scan in normal use and what the console does after the write are
unproved.

**319. A refused wireless host command can stall the sending screen.**
[`Ov004_SetWhParentParam`](../src/overlay004/Ov004_SetWhParentParam.legacy_sp3.c) puts the radio into phase 9
if the command fails. The transfer loop checks the retry limit in phases 4, 5 and 6. It does nothing in phase
9, and the sending screen has no cancel action. A refusal during this transfer was not established.

**320. A failed download can leave the sending screen waiting.**
[`Ov004_StepMoveDownload`](../src/overlay004/Ov004_StepMoveDownload.legacy_sp3.c) cancels a failed download
and returns the transfer to its idle state. The sending screen gets no failure event and reads no cancel
input. Whether the radio reports this error during a normal transfer attempt is unproved.

**321. Leaving USB setup can wait for a reply that already arrived.**
[`Ov004_StopUsbSearch`](../src/overlay004/Ov004_StopUsbSearch.legacy_sp3.c) waits until the shutdown callback
marks the search stopped. The callback discards an error reply, so a reply with an error would leave the
screen waiting. Whether the radio can give that reply during this exit is unproved.

**260. A Japanese card name can sit too far right.**
[`Text_DrawWithRuby`](../src/jpn/main/Text_DrawWithRuby.c) leaves the cursor at the end of the small reading
if the name ends with one. When the reading is narrower than the text below,
[`CardText_DrawName`](../src/jpn/main/CardText_DrawName.c) can underestimate the width and start the name too
far right. The two-tile shift for Jowls of Dark Demise on the 256-pixel panel is unproved.

**316. Refusing a transfer might leave the sender waiting.** If the radio accepts the request to close the
parent link but later reports an error to
[`Ov004_HandleWhParentEnded`](../src/overlay004/Ov004_HandleWhParentEnded.legacy_sp3.c), the sender stays in
phase 3. [`Ov004_StepMove`](../src/overlay004/Ov004_StepMove.legacy_sp3.c) waits for phase 1 without retrying.
It is unclear whether the radio can send that reply.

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

**38. An empty display update.** [`Ov002_UpdateDuelStatus`](../src/overlay002/Ov002_UpdateDuelStatus.c) calls [`Ov002_UpdateTurnPlayerStub`](../src/overlay002/Ov002_UpdateTurnPlayerStub.c), which tests two
fields and returns on every path without drawing. It could be an unused
hook. There is no evidence of a missing graphic.

**39. Unmapped connection errors.** [`DwcFriends_CheckBuddyResult`](../src/main/DwcFriends_CheckBuddyResult.legacy_sp3.c) and [`DwcMatch_CheckGpResult`](../src/main/DwcMatch_CheckGpResult.legacy_sp3.c) accept zero as
success and translate results 1–4. A different result could report an
unrelated error. No caller is known to exceed that range, so the mapping
may be complete.

**40. Time plus an address.** [`DwcAuth_MakeRandomWiFiInfo`](../src/main/DwcAuth_MakeRandomWiFiInfo.legacy_sp3.c) sometimes adds a function's address
to the seconds used for a seed. A changing tick count might have been
intended, but a fixed offset also fits. No visible problem was identified.
[`DWCi_AUTH_GetNewWiFiInfo`](../src/main/DWCi_AUTH_GetNewWiFiInfo.legacy_sp3.c) does the same for the console's
Wi-Fi ID.

**44. A missing slot can give a negative shift.**
[`Ov002_AiChooseEffectTarget`](../src/overlay002/Ov002_AiChooseEffectTarget.c)
passes −1 for the slot to skip. [The mask calculation](../src/overlay002/Ov002_AiPickFittingMonsterExcept.c)
then shifts by −1 for player zero and 15 for player one. The negative shift
is undefined in C. No wrong target was established in EUR.

**45. Player bits shift into the sign bit.**
[`Ov002_AiHasFaceDownFlipMonster`](../src/overlay002/Ov002_AiHasFaceDownFlipMonster.c) and
[`Ov002_AiUsesMetamorphosis`](../src/overlay002/Ov002_AiUsesMetamorphosis.c)
shift a promoted 16-bit location left by 31 before converting to unsigned.
The matching build extracts the low bit. The C expression is unsafe to
port, with no evidence that EUR chooses the wrong player.

**46. Hidden timer digits.** [`Ov002_DrawDuelTimers`](../src/overlay002/Ov002_DrawDuelTimers.c)
reads `blink` without setting it when all four digits are hidden. It draws
none of them and resets `blink` before drawing the second timer. No visible
effect was found.

**47. Spirit number zero.** [`Ov002_UpdateDuelResults`](../src/overlay002/ov002_duelResults.c)
subtracts one from the five-bit spirit number before checking it. Zero
would put the index outside the array. The reward step checks for zero
before assigning spirit experience. No invalid write was established.

**69. The daily reset goes too far.** [`SysWork_StartNewDay`](../src/main/SysWork_StartNewDay.c) clears the number of duels
for 95 duelists, but the save data holds 86. The last nine writes clear bits 4–11 of [other words](../include/game/system_work.h),
among them the flags of the pending story event. No visible effect was found.

**96. Tokens can get a number that is in use.**
[`Ov002_TakeNextCardIndex`](../src/overlay002/Ov002_TakeNextCardIndex.c) has 127 numbers per player for the
cards of the Deck and the Fusion Deck and for each Token made. Then it starts again at the second number after
those cards, without a look at the Tokens on the field. Two cards with one number can be taken for each other.
With 40 cards and no Fusion Deck, the 88th Token gets the number of the second. With the largest Decks (80 and
30 cards) the 18th does. It only matters if the older Token is still in play.

**97. No limit on lasting effects.** [`Ov002_FindFreeEffectNode`](../src/overlay002/Ov002_FindFreeEffectNode.c)
looks for a free place among 255 and does not stop at the end. A 256th effect would be written over other data
of the duel. No duel that comes close is known.

**98. No answer in the exam.** When the time runs out, [`ov020_quiz.c`](../src/overlay020/ov020_quiz.c) uses the
value for "no answer" as a place in a table and reads far behind it. What lies there makes the answer wrong, as
it should be, when the exam starts from the map (checked in EUR). No other way into the exam was found.

**100. A trade is saved by each console alone.** The second console answers and saves, and the first saves when
the answer arrives ([`Ov004_ReadTradePacket`](../src/overlay004/Ov004_ReadTradePacket.c),
[`Ov004_FinishTrade`](../src/overlay004/Ov004_FinishTrade.c)). Nothing undoes a trade that only one of them
saved. If one is switched off in between, one card would exist twice and the other would be gone. Both saves
start within a few frames, so this needs exact timing. It was not tried.

**117. One copy of friends and recipes.** [`Save_WriteFriends`](../src/main/Save_WriteFriends.c) and
[`Save_WriteRecipe`](../src/main/Save_WriteRecipe.c) write the check value first and then the data over the old
data. If the power goes in between, [`Save_ReadFriends`](../src/main/Save_ReadFriends.c) empties the list of up
to 60 friends, and a recipe is dropped. The main save has older copies to go back to, these have none. That is
weak rather than wrong.

**189. More texts that differ from the code.** The English texts of Magic Reflector, Dimension Distortion and
Rare Metalmorph do not fit the code, and nor do some of the other European ones. The code follows the Japanese
texts: the first two only take the player's own cards, the third also takes a Machine of the opponent.
Relinquished passes on battle damage even if it is not destroyed
([`Ov002_ApplyBattleDamage`](../src/overlay002/Ov002_ApplyBattleDamage.c)), where the text says "if".
[`Ov002_CanActivateBeckoningLight`](../src/overlay002/Ov002_CanActivateBeckoningLight.c) wants enough LIGHT
monsters in the Graveyard before the discard, although discarded ones count later. Both may be intended.

## Reports explained by the code · no fault found

- **21. Summon score.** [`Ov002_AiCountInfernoRecklessSummonChoices`](../src/overlay002/Ov002_AiCountInfernoRecklessSummonChoices.c) leaves the count from [`Ov002_CountListableCards`](../src/overlay002/Ov002_CountListableCards.c) in the return register despite the recovered `void` declaration.
- **22. Puzzle start.** [`Ov002_LoadPuzzleDuel`](../src/overlay002/Ov002_LoadPuzzleDuel.c) announces Standby. [`Ov002_RunDuelStep`](../src/overlay002/Ov002_RunDuelStep.c) resets the step state so [`Ov002_RunMainAndBattlePhases`](../src/overlay002/Ov002_RunMainAndBattlePhases.c) enters Main 1.
- **23. Drillroid.** [`Ov002_StartDamageStep`](../src/overlay002/Ov002_StartDamageStep.c) flips the defender before testing Drillroid's effect.
- **24. Shop sprites.** [`Ov008_FinishPackShop`](../src/overlay008/Ov008_FinishPackShop.c) frees allocation groups, including the set skipped by [`Ov008_FreeSprites`](../src/overlay008/Ov008_FreeSprites.c).
- **25. Credits.** [`Ov021_FreeTexts`](../src/overlay021/Ov021_FreeTexts.c) reclaims the group containing the list from [`Ov021_InitPairGame`](../src/overlay021/Ov021_InitPairGame.c).
- **26. Walking grid.** [`Ov011_InitGrid`](../src/overlay011/ov011_grid.cpp) clears the pointer on the first release, making the second harmless.
- **27. Shop cursor.** [`Ov008_UpdatePackList`](../src/overlay008/Ov008_UpdatePackList.c) adds `0xffff` to a nonzero column. The eight-bit field drops the carry, moving left one place.
- **28. Named ally.** All three table IDs using [`Ov002_CanActivateSummonWithNamedAlly`](../src/overlay002/Ov002_CanActivateSummonWithNamedAlly.c) supply the required value when read.
- **29. Weaker summon.** [`Ov002_AiPickMonsterToSummonOrSet`](../src/overlay002/Ov002_AiPickMonsterToSummonOrSet.c) allows a later qualifying card to win. It need not maximise power.
- **30. Hidden information.** [`Ov002_AiEstimateCardStats`](../src/overlay002/Ov002_AiEstimateCardStats.c) and [`Ov002_AiGuessHandCardKind`](../src/overlay002/Ov002_AiGuessHandCardKind.c) explicitly use hidden levels and some hand contents in estimates.
- **31. Shared number.** [`Ov002_EndBattlePhase`](../src/overlay002/Ov002_EndBattlePhase.c) uses a shared change-to-defence marker for several monsters.
- **32. Satellite Cannon.** [`Ov002_ComputeBattleDamage`](../src/overlay002/Ov002_ComputeBattleDamage.c) checks Level 7 or below. The local name `attr` in [`Ov002_ComputeBattleStats`](../src/overlay002/Ov002_ComputeBattleStats.c) is misleading.
- **33. Blending.** [`Ov000_StopBrightnessEffect`](../src/overlay000/Ov000_StopBrightnessEffect.c) clears brightness modes 2 and 3 only.
- **34. Markers.** [`Ov002_CommandSeekMarker`](../src/overlay002/Ov002_CommandSeekMarker.c) skips its search because [`Ov002_IsAtEndOfStoredCommandsStub`](../src/overlay002/Ov002_IsAtEndOfStoredCommandsStub.c) always reports completion.
- **70. New stock at once.** [`Ov008_FinishPackShop`](../src/overlay008/Ov008_FinishPackShop.c) orders and delivers new packs on any day once everything is sold out.
- **71. A long duel moves the clock.** [`Ov002_FinishDuelScene`](../src/overlay002/Ov002_FinishDuelScene.c) adds two units of time per turn. [`SysWork_AddTime`](../src/main/SysWork_AddTime.c) stops at the end of the day.
- **72. Another spirit on each visit.** [`Ov011_PlacePeople`](../src/overlay011/ov011_place_people.c) places the duelists again each time an area is entered, so leaving and returning repeats the draw.
- **73. Etoile Cyber.** [`Ov002_GetBattleStatModifier`](../src/overlay002/Ov002_GetBattleStatModifier.c) adds 500 for a direct attack, as the card says, not the reported 600.
- **118. Untranslated messages.** Twelve duel messages (numbers 325–327 and 330–338) hold a filler text in French, German, Italian and Spanish. Only 325 is used, by [`Ov002_ChooseAdjacentFreeMonsterZone`](../src/overlay002/Ov002_ChooseAdjacentFreeMonsterZone.c) and [`Ov002_ChooseTargetThenAdjacentZone`](../src/overlay002/Ov002_ChooseTargetThenAdjacentZone.c), for cards `0x1aef`, `0x1af1` and `0x1afd`, which the game does not have.
- **119. Empty gift lists.** Many people have an empty list of cards to give, followed by two lists without an end mark. In [`StoryEvent_CheckDuelist`](../src/main/StoryEvent_CheckDuelist.c) people give cards after a duel only if their place on the map is known, and these people never get that. The three who give cards in another way have proper lists.
- **120. Puzzle files.** Eight of the 45 puzzles state a wrong number of cards. [`Ov002_ParsePuzzleLine`](../src/overlay002/Ov002_ParsePuzzleLine.c) ignores it and counts the cards.
- **121. Forbidden cards.** 22 of the 143 deck files break the game's own list: 21 have one forbidden card, such as Pot of Greed, and one has two copies of a limited card. The list is only applied to the player's deck. Whether an opponent uses each of these decks was not checked.
- **134. A deck cannot be called "Dragon".** [`Ov005_IsTextAllowed`](../src/overlay005/Ov005_IsTextAllowed.c) refuses a name if any word in it starts with a bad word, and the list for Latin letters has "drag". So "Dragon" is "not allowed" in all three games. The check works as written. The list is just too strict for this game.
- **144. Two endless combos.** The card limits of the game allow two loops that can win on the first turn, and both follow the card texts. With Spell Economics and Cannon Soldier on the field, Sealed Gold Coffer removes Dark Magician of Chaos from the Deck. Dimension Fusion, free of cost, summons him, he takes it back from the Graveyard, and Cannon Soldier tributes him for 500 damage. The other one: with Card of Safe Return, two Manticores of Darkness revive each other in the End Phase as often as the player likes ([`Ov002_RunEndPhase`](../src/overlay002/Ov002_RunEndPhase.c)), and each time a card is drawn, up to Exodia.
- **145. Robbin' Goblin as protection.** The computer takes face-down monsters for 2,000 or 2,400 DEF instead of 1,000 or 1,800 while the player has this card face-up ([`Ov002_AiEstimateCardStats`](../src/overlay002/Ov002_AiEstimateCardStats.c)), so most monsters with 2,000 ATK or less do not attack them. That looks like intended caution.
- **146. Any number of duels a day.** [`Duelist_CountDuel`](../src/main/Duelist_CountDuel.c) counts the duels against each person per day, but nothing uses the number. The same opponent pays in full every time.
- **190. Where is Dimitri?** Players are stuck in chapter 18. [`Story_HandleChapter18`](../src/main/Story_HandleChapter18.c) goes on only at duelist level 11, after at least one win against Dimitri, on a weekday and late in the day. Then a mail comes and the map shows the place.
- **191. Duelists whose place never shows.** [`Duelist_GetPlaceRevealChance`](../src/main/Duelist_GetPlaceRevealChance.c) is 0 for about 40 people however often they are fought, for example Zane, Banner and Abidos. For the others it takes five duels.
- **192. A sudden loss over Wi-Fi.** Each turn has 10,800 ticks, about three minutes ([`Ov002_StartScreenCommand`](../src/overlay002/Ov002_StartScreenCommand.c)). At zero [`Ov002_UpdateDuelTimers`](../src/overlay002/Ov002_UpdateDuelTimers.c) gives the duel to the opponent.
- **193. Demise and Call of the Haunted.** Players say that Demise, revived by the trap, does not destroy it. In the code it destroys the trap, and [`Ov002_QueueDependentDepartures`](../src/overlay002/Ov002_QueueDependentDepartures.c) then sends Demise to the Graveyard, as the trap's text says.
