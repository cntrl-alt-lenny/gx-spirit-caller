# Cards that do not do what their text says

Cases 322 to 454 of the [faults in the original game](original-bugs.md). Each card's English text in the EUR game
was held against the code that carries the card out. The game keeps every one of these faults, because the rebuilt
ROM must stay byte-identical. Everything here was read from the code and not tried in the running game. One model
found the cases and another checked each of them against the code and wrote it down.

A difference counts only where the text, or the way the game treats all similar cards, says otherwise. Cards that
already have a case in the main list are not repeated here.

## Confirmed in the code

**322. Spellbinding Circle can only bind an opposing monster.**
[`Ov002_FitsSlotTargetableOpposingMonster`](../src/overlay002/Ov002_FitsSlotTargetableOpposingMonster.c) rules
out every monster on your side. The English text calls for one monster without naming a side, but the game
will only let you choose from the opponent's field.

**323. Petit Moth can be Tributed late.**
[`Ov002_FilterPetitMothTribute`](../src/overlay002/Ov002_FilterPetitMothTribute.c) accepts any count from two
for Larvae Moth, four for Great Moth and six for Perfectly Ultimate Great Moth. Each English text names an
exact turn. Once the Cocoon has counted seven turns, the game still offers the Tribute for all three.

**324. Skelengel makes you draw.**
[`gOv002_Category1EffectRecords`](../src/overlay002/gOv002_Category1EffectRecords.c) gives Skelengel's Flip
Effect no way to ask whether you want to draw. If the effect resolves, the game draws one card even if you
would prefer to leave it in the Deck.

**325. Cocoon of Evolution only equips your own Petit Moth.**
[`Ov002_MeetsEquipRules`](../src/overlay002/Ov002_MeetsEquipRules.c) rules out the opponent's Petit Moth when
you choose a target. The English text allows a face-up Petit Moth on the field, so the choice is narrower than
the text says.

**326. Equipping Cocoon of Evolution spends your Normal Summon.**
[`Ov002_CanActivateCocoonOfEvolution`](../src/overlay002/Ov002_CanActivateCocoonOfEvolution.c) requires a free
Monster Zone and an unused Normal Summon, even though you play the card as an Equip Spell. If you Normal
Summon Petit Moth, you cannot equip it that turn. If Petit Moth is already there and you equip it first, you
lose your Normal Summon for the turn.

**327. An opposing Cyber Jar can miss Penguin Knight's effect.**
[`Ov002_ResolveCyberJar`](../src/overlay002/Ov002_ResolveCyberJar.c) sends Penguin Knight to the Graveyard if
Jam Breeding Machine bars its Special Summon. The game treats the send as coming from your own side even when
the opponent used Cyber Jar. Your Graveyard stays where it is instead of being shuffled back into the Deck.

**328. Thunder Dragon can search without going to the Graveyard.**
[`Ov002_StartDiscardSelfFromHand`](../src/overlay002/Ov002_StartDiscardSelfFromHand.c) accepts the discard
even when Macro Cosmos removes the card from play. The English text names the Graveyard as part of the cost.
You can still take another Thunder Dragon from the Deck.

**329. Bright Castle boosts only one LIGHT monster.**
[`Ov002_ComputeCardStats`](../src/overlay002/Ov002_ComputeCardStats.c) adds 700 ATK to the monster wearing
Bright Castle. The English text says all LIGHT monsters get the bonus. If you have two, the other one gets
nothing.

**330. Gravedigger Ghoul lets you remove one monster.**
[`Ov002_ChooseGraveRemovalTargets`](../src/overlay002/Ov002_ChooseGraveRemovalTargets.c) lets you stop after
choosing one. With two monsters in the opponent's Graveyard, you can remove just one even though the English
text calls for two.

**331. Graceful Dice and Skull Dice can wear off a turn early.**
[`Ov002_ResolveRollForMonsterStatChange`](../src/overlay002/Ov002_ResolveRollForMonsterStatChange.c) gives
both cards a change that lasts only to the end of the current turn. The English texts say it lasts to the end
of your turn. If you play either during the opponent's turn, the ATK and DEF bonus or penalty is gone before
your turn starts.

**332. Time Machine looks for Toon World on the wrong side.**
[`Ov002_CanActivateTimeMachine`](../src/overlay002/Ov002_CanActivateTimeMachine.c) looks for Toon World on
your side even when the monster would return to the opponent. If only the opponent has Toon World, you cannot
use the trap when their properly summoned Toon Mermaid is destroyed in battle. This can happen even with room
for a monster on both sides.

**333. Two Equip Spells lower ATK during a skipped Standby Phase.**
[`Ov002_RunStandbyPhase`](../src/overlay002/Ov002_RunStandbyPhase.c) counts the phase for Germ Infection and
Stim-Pack even if Solomon's Lawbook skips it. If the card is equipped to your own monster, it still loses 300
or 200 ATK, respectively, when you skip your Standby Phase.

**334. Gust and Driving Snow can answer a card that was never destroyed.**
[`Ov002_CanActivateOnOwnCardMovedByOpponent`](../src/overlay002/Ov002_CanActivateOnOwnCardMovedByOpponent.c)
checks that the card went to the Graveyard without checking for destruction. If the opponent sends a Spell or
Trap there with Light of Judgment, the matching Trap can be offered.

**335. Driving Snow misses a destroyed Trap Monster.**
[`Ov002_CanActivateOnOwnCardMovedByOpponent`](../src/overlay002/Ov002_CanActivateOnOwnCardMovedByOpponent.c)
only checks cards that left the Spell & Trap Zones. If an opponent destroys a summoned Embodiment of Apophis
with Mystical Space Typhoon, Driving Snow is unavailable.

**336. Appropriate ignores draws in your own Draw Phase.**
[`Ov002_CanActivateAppropriate`](../src/overlay002/Ov002_CanActivateAppropriate.c) rules out both players'
Draw Phases. If the opponent draws with Reckless Greed in your Draw Phase, Appropriate cannot be flipped for
that draw.

**337. Major Riot checks who returned a monster and forgets whose hand received it.**
[`Ov002_CanActivateOnOwnCardMovedByOpponent`](../src/overlay002/Ov002_CanActivateOnOwnCardMovedByOpponent.c)
refuses a return by your own Compulsory Evacuation Device even if the monster reaches your hand. It can also
let you use Major Riot if the opponent's Device returns a monster you borrowed to the opponent's hand.

**338. Sebek's Blessing can repay damage you took yourself.**
[`Ov002_CanActivateSebeksBlessing`](../src/overlay002/Ov002_CanActivateSebeksBlessing.c) checks for a direct
hit but ignores who lost life points. If Dimension Wall sends a 1,500-point hit back to you, Sebek's Blessing
can give you those 1,500 life points even though your opponent took no damage.

**339. A ban on Special Summons stops Birdface adding Harpie Lady to your hand.**
[`Ov002_StartOptionalSpecialSummon`](../src/overlay002/Ov002_StartOptionalSpecialSummon.c) asks for room and
permission to Special Summon before it offers the search. If Birdface goes to the Graveyard in battle while
Jowgen the Spiritualist stays face up, the game never offers the search.

**340. Skipping a Standby Phase makes Mucus Yolk lose its ATK gain.**
[`Ov002_ResolveMucusYolk`](../src/overlay002/Ov002_ResolveMucusYolk.c) leaves a temporary mark after Mucus
Yolk deals battle damage. Solomon's Lawbook skips the phase that would read the mark, and the game clears it
at the end of that turn. At the next Standby Phase Mucus Yolk gains no ATK for that hit.

**341. Deal of Phantom counts monsters too late.**
[`Ov002_ResolveCalculateTargetStatEffect`](../src/overlay002/Ov002_ResolveCalculateTargetStatEffect.c) counts
the monsters in the Graveyard when the effect takes place. With two monsters there when you play it, an
opponent who answers with Disappear can cut the gain from 200 to 100 ATK.

**342. Dark Magician's Tome of Black Magic only heals from the field.**
[`Ov002_QueueHandCardDeparture`](../src/overlay002/Ov002_QueueHandCardDeparture.c) and
[`Ov002_QueueSendDeckTop`](../src/overlay002/Ov002_QueueSendDeckTop.c) send the Tome to the Graveyard without
giving its owner 1,000 life points. The healing works when it goes there from the field.

**343. Destiny Board shuffles after a letter from the hand.**
[`Ov002_ResolveDestinyBoard`](../src/overlay002/Ov002_ResolveDestinyBoard.c) shuffles after placing I, N or A
from the hand. The text only calls for a shuffle after placing a letter from the Deck. A card you knew was on
top can move.

**344. Viser Des picks its target at summon time.**
[`Ov002_UpdateViserDes`](../src/overlay002/Ov002_UpdateViserDes.c) automatically tries to destroy the monster
picked when Viser Des was Normal Summoned. If the opponent had no monster then, you cannot choose one on the
third Standby Phase. Without a chosen monster, Viser Des can also be destroyed in battle before that phase.

**345. Bark of Dark Ruler only weakens the monster in the battle.**
[`Ov002_FitsSlotBarkOfDarkRuler`](../src/overlay002/Ov002_FitsSlotBarkOfDarkRuler.c) limits the effect to the
monster battling your Fiend. The card text asks for one opposing monster, and the game gives you no way to
pick a different one.

**346. Soul Demolition works with one Graveyard empty.**
[`Ov002_CanActivateSoulDemolition`](../src/overlay002/Ov002_CanActivateSoulDemolition.c) lets you pay 500 life
points when only one player can make the required choice. If your Graveyard is empty, you can remove an
opposing monster from play and lose none of your own.

**347. Destiny Board can overwrite five cards in its own Deck.** If Spatial Collapse is chained while the
Board player has five cards on the field and an empty Spell & Trap Zone,
[`Ov002_ResolveDestinyBoard`](../src/overlay002/Ov002_ResolveDestinyBoard.c) tries to place the letter even
though there is no room. The letter leaves the hand or Deck, the Board counts it, and the move overwrites the
16th through 20th places in the Deck. What the player sees during the move was not checked.

**348. Monster Relief can give the opponent the summon.**
[`Ov002_ResolveMonsterRelief`](../src/overlay002/Ov002_ResolveMonsterRelief.c) returns a borrowed monster to
its owner and lets that player summon a Level 4 monster from their hand if they have room. Your own Level 4
stays in your hand even though you played the Trap.

**349. Dark Snake Syndrome caps its damage at 65,535.** With no skipped Standby Phases,
[`Ov002_RunStandbyPhase`](../src/overlay002/Ov002_RunStandbyPhase.c) calculates 102,400 damage on the tenth
hit. The game only takes 65,535. A player with 70,000 life points would survive with 4,465. The high life
total was traced in the code and was not tested in a duel.

**350. Spirit's Invitation can respond to the opponent's Spirit.**
[`Ov002_HandleSlotDepartureEffects`](../src/overlay002/Ov002_HandleSlotDepartureEffects.c) triggers the Trap
when either player's face-up Spirit returns to a hand. If the opponent's Asura Priest returns and they still
have another monster, your Trap can send that monster back too.

**351. Spirit's Invitation gives the opponent the choice.**
[`Ov002_ResolveSpiritsInvitation`](../src/overlay002/Ov002_ResolveSpiritsInvitation.c) asks the opponent which
of their monsters goes back to the hand. They can pick their weaker monster and keep their stronger one on the
field. The English text gives the choice to you. The Japanese, French, German, Italian and Spanish texts agree
with the game.

**352. Zolga rewards the summoner.**
[`Ov002_RunNormalSummonOrSet`](../src/overlay002/Ov002_RunNormalSummonOrSet.c) gives 2,000 life points to the
player who uses Zolga for a Tribute Summon. If you use Soul Exchange to Tribute the opponent's Zolga, you get
the life points the card promises to them.

**353. Des Kangaroo's text leaves out Defence Position.**
[`Ov002_ResolveBattleDestruction`](../src/overlay002/Ov002_ResolveBattleDestruction.c) only lets Des Kangaroo
destroy its attacker in Defence Position, as the Japanese text says. The five European texts omit that
condition. If Des Kangaroo is in Attack Position with its DEF raised above the attacker's ATK, the attacker
survives its effect.

**354. Dice Re-Roll replaces every roll in a set.**
[`Ov002_RunDiceRollRequest`](../src/overlay002/Ov002_RunDiceRollRequest.c) starts the whole set again when you
accept the re-roll. Roulette Barrel gives you two new results, and Fire Darts uses three new results, though
the Trap allows one roll to be replaced.

**355. Altar for Tribute takes a Token without sending it to the Graveyard.**
[`Ov002_FitsSlotOwnTokenOrSendableMonster`](../src/overlay002/Ov002_FitsSlotOwnTokenOrSendableMonster.c) lets
you choose a Token even though the Trap requires a monster that can go to the Graveyard. An Ojama Token
disappears and you gain no life points.

**356. Cursed Seal of the Forbidden Spell misses the other Umi.**
[`Ov002_IsActivationProhibited`](../src/overlay002/Ov002_IsActivationProhibited.c) blocks only the exact Spell
that was sealed. If Cursed Seal stops Umi, the opponent can still play A Legendary Ocean, which counts as Umi.
The same happens the other way round.

**357. Chaos Emperor Dragon misses damage when it sends away Macro Cosmos.**
[`Ov002_ResolveChaosEmperorDragonEnvoyOfTheEnd`](../src/overlay002/Ov002_ResolveChaosEmperorDragonEnvoyOfTheEnd.c)
counts the field cards while Macro Cosmos is still active. With only those two cards on the field and empty
hands, both go to the Graveyard, but the opponent takes zero damage instead of 600. The Dragon is on the
Forbidden list.

**358. Dimension Wall can turn Victory Dragon into a Match win for the defender.**
[`Ov002_ChangeLifePoints`](../src/overlay002/Ov002_ChangeLifePoints.c) gives the Match win to the surviving
player when a direct Victory Dragon hit is lethal. If Dimension Wall sends that hit back and the attacker
reaches zero, the defender wins the whole Match.

**359. A Hero Emerges lets the attacker pick a card they can see.**
[`Ov002_ResolveAHeroEmerges`](../src/overlay002/Ov002_ResolveAHeroEmerges.c) lets a human attacker choose a
card. If the attacker has The Eye of Truth face up, they can pick a visible Spell and avoid bringing out a
monster. The card calls for a random choice.

**360. A Hero Emerges can set off Forced Requisition.**
[`Ov002_ResolveAHeroEmerges`](../src/overlay002/Ov002_ResolveAHeroEmerges.c) treats the chosen Spell or Trap
as a discard when it should simply send it to the Graveyard. If the defender has Forced Requisition active,
the attacker can be made to discard a card too.

**361. Blowback Dragon picks a target before tossing the coins.**
[`Ov002_ResolveDestroyOnTwoOfThreeHeads`](../src/overlay002/Ov002_ResolveDestroyOnTwoOfThreeHeads.c) uses a
card picked when the effect began, although the text puts the choice after at least two heads. If a reply
returns the chosen card to the hand, the game skips the tosses and leaves any other opposing cards alone.

**362. Wall of Revealing Light stops at 65,000 life points.**
[`Ov002_RunNumberRequest`](../src/overlay002/Ov002_RunNumberRequest.c) caps the payment menu at 65,000. At
67,000 life points, the menu leaves out 66,000 even though the card allows any affordable multiple of 1,000.
The menu at that total was not tried in a duel.

**363. Beckoning Light can ask for the wrong number of monsters.**
[`Ov002_ResolveBeckoningLight`](../src/overlay002/Ov002_ResolveBeckoningLight.c) asks for every eligible LIGHT
monster if you discard 32 cards or more and enough monsters are available. Discarding 32 non-LIGHT cards with
33 eligible monsters already in the Graveyard would make it ask for 33. That hand size was not tried in a
duel.

**364. Delta Attacker can work with just two Normal Monsters.**
[`Ov002_FitsSlotDeltaAttacker`](../src/overlay002/Ov002_FitsSlotDeltaAttacker.c) counts Harpie Lady 3
alongside two ordinary Harpie Ladies because all three share a name. Harpie Lady 3 is an Effect Monster. The
two ordinary Harpie Ladies can still gain direct attacks.

**365. Order to Smash takes the monster even if nothing is left to destroy.**
[`Ov002_ResolveTributeTargetThenDestroy`](../src/overlay002/Ov002_ResolveTributeTargetThenDestroy.c) takes the
selected monster before checking for an opposing Spell or Trap. If a reply removes the last eligible card, you
lose your monster and destroy nothing. The card gives you the choice to Tribute when the effect resolves.

**366. Gift of the Martyr accepts a Token as payment.**
[`Ov002_FitsSlotOwnTokenOrSendableMonster`](../src/overlay002/Ov002_FitsSlotOwnTokenOrSendableMonster.c) lets
you choose a Token to send to the Graveyard if you have another face-up monster to receive the boost. The
Token disappears without reaching the Graveyard. A Token with 2,000 ATK still gives the other monster no
boost.

**367. Union Attack stops the chosen monster attacking directly.**
[`Ov002_PassesDirectAttackRestrictions`](../src/overlay002/Ov002_PassesDirectAttackRestrictions.c) treats the
chosen monster's Union Attack effect as a ban on direct attacks. When the opponent has no monsters, the chosen
monster cannot declare an attack. The card only says that the chosen monster deals no battle damage to the
opponent.

**368. Mystic Swordsman LV6 can skip the Deck choice.**
[`Ov002_ResolveMysticSwordsmanLV6`](../src/overlay002/Ov002_ResolveMysticSwordsmanLV6.c) checks who owns the
face-down monster it destroys. If the opponent controls a monster you own, the game sends it to the Graveyard
without asking whether to put it on top of your Deck. The card text offers that choice regardless of who owns
the monster.

**369. Winged Kuriboh protects its owner after a change of control.**
[`Ov002_HandleSlotDepartureEffects`](../src/overlay002/Ov002_HandleSlotDepartureEffects.c) gives the effect to
the owner when Winged Kuriboh is destroyed and sent to the Graveyard. If the other player controlled it, they
can still take battle damage that turn. The owner gets the protection the text promises to the last
controller.

**370. Triage leaves the face-up monsters on the field.** The game offers the Trap when another face-up
monster shares the incoming monster's Type.
[`Ov002_ResolveNegateAndDestroySummon`](../src/overlay002/Ov002_ResolveNegateAndDestroySummon.c) stops the
Summon and destroys only the incoming monster. The face-up monster that made the Trap playable stays on the
field.

**371. Clay Charge deals damage when the attacker survives.**
[`Ov002_ResolveClayCharge`](../src/overlay002/Ov002_ResolveClayCharge.c) tries to destroy both monsters and
then deals 800 damage even if one stays. When an Elemental Hero Wildheart attacks Clayman, Wildheart's Trap
immunity saves it and Clayman's controller still deals the damage. The text ties the damage to destroying both
monsters.

**372. Bubble Blaster cancels damage without being destroyed.**
[`Ov002_ComputeBattleDamage`](../src/overlay002/Ov002_ComputeBattleDamage.c) cancels damage to Bubbleman's
controller even when Bubbleman attacks a monster with higher DEF. Bubbleman was safe from destruction in that
battle, so the Equip Card stays. The text ties damage prevention to losing the Equip Card in Bubbleman's
place.

**373. Helios Tris Megistus has a Special Summon the English text calls a Tribute Summon.**
[`Ov002_GetSpecialSummonMask`](../src/overlay002/Ov002_GetSpecialSummonMask.c) offers a Special Summon by
giving up one Helios Duo Megistus. You can still do this after using your Normal Summon. Helios Duo Megistus
describes its own equivalent move as a Special Summon.

**374. R - Righteous Justice leaves out equipped Elemental Heroes.**
[`Ov002_ResolveDestroyCountedTargets`](../src/overlay002/Ov002_ResolveDestroyCountedTargets.c) counts face-up
Elemental Heroes only in the Monster Zones. An Elemental Hero equipped to your Relinquished is face up in a
Spell & Trap Zone, so it adds nothing to the count. If it is your only face-up Elemental Hero, the game will
not let you play the Spell.

**375. Fusion Guard checks a hand slot when it stops Giant Germ.**
[`Ov002_ResolveFusionGuard`](../src/overlay002/Ov002_ResolveFusionGuard.c) uses Giant Germ's Graveyard
location as a field position and reads the eleventh slot in its owner's hand, even if it is empty. If the copy
numbers differ, the game skips the negation animation. Giant Germ's effect is still stopped. Damage Polylizer
has a separate instance of this mistake in case 218.

**376. D - Time counts a Hero equipped to Relinquished.**
[`Ov002_CanActivateDTime`](../src/overlay002/Ov002_CanActivateDTime.c) counts a face-up Elemental Hero without
checking where it was. Destroying an Avian equipped to your Relinquished lets you search for a Level 3 Destiny
Hero such as Captain Tenacious even though no Elemental Hero left your Monster Zones.

**377. Damage Polylizer and Fusion Guard miss Ancient Gear Tank's damage.**
[`Ov002_CanActivateDamageReplyWithDeckCheck`](../src/overlay002/Ov002_CanActivateDamageReplyWithDeckCheck.c)
rules out Spell effects that trigger after the Spell was played. When Ancient Gear Tank is destroyed and sent
to the Graveyard, neither Trap is offered to stop its 600 damage, even with the cards needed in the Decks.

**378. Dimensional Fissure stops Jowgen the Spiritualist from discarding a Spell.**
[`Ov002_CanActivateJowgenTheSpiritualist`](../src/overlay002/Ov002_CanActivateJowgenTheSpiritualist.c) checks
whether a monster could go to the Graveyard before allowing the random discard. Even with just one Spell in
your hand and a Special Summoned monster to destroy, the game does not offer Jowgen's effect.

**379. Last Turn can clear the field without a monster to keep.**
[`Ov002_CanActivateLastTurn`](../src/overlay002/Ov002_CanActivateLastTurn.c) checks the turn and life points,
then skips the check for a monster. With all your Monster Zones empty, the Trap can still clear both fields
and hands. Deck building allows one forbidden card, such as Last Turn, after you clear the game.

**380. Hydrogeddon and Hamon miss an opponent's Trap Monster in battle.** When either attacks and defeats
Embodiment of Apophis,
[`Ov002_CanActivateOpposingMonsterToGrave`](../src/overlay002/Ov002_CanActivateOpposingMonsterToGrave.c)
checks the card's original type before it goes to the Graveyard. Apophis counts as a Trap. A boosted
Hydrogeddon gets no offer to summon another copy from the Deck. Hamon, Lord of Striking Thunder deals no extra
1,000 damage.

**381. Dimensional Fissure blocks Reversal Quiz even with only Spells and Traps to send.**
[`Ov002_CanActivateReversalQuiz`](../src/overlay002/Ov002_CanActivateReversalQuiz.c) checks whether a monster
could go to the Graveyard. With Dimensional Fissure active, a Spell in hand and a Trap beside your Set Quiz
are enough for the game to refuse it, even with cards left in the Deck.

**382. Rope of Spirit misses a destroyed Metal Reflect Slime.**
[`Ov002_CanActivateRopeOfSpirit`](../src/overlay002/Ov002_CanActivateRopeOfSpirit.c) checks what kind of card
the Slime started as, even when it was destroyed in your Monster Zone. The game offers no summon when the
Slime goes to the Graveyard, even with space, enough life points and a suitable Level 4 monster in your Deck.

**383. Seismic Shockwave counts a Dinosaur equipped to Relinquished.**
[`Ov002_CanActivateSeismicShockwave`](../src/overlay002/Ov002_CanActivateSeismicShockwave.c) checks the card's
printed type without checking where it was destroyed. If Ultimate Tyranno is destroyed while equipped to your
Relinquished, the Trap can still block three empty opposing Spell & Trap Zones.

**384. Hero Ring stops an attack by your own monster.**
[`Ov002_CanAttackMonster`](../src/overlay002/Ov002_CanAttackMonster.c) checks who controls the attacking
monster. If your opponent takes your Cyber Dragon, they cannot use it to attack the Warrior wearing your Hero
Ring. The card says the restriction applies to monsters your opponent owns.

**385. Soul Exchange lets the opponent keep the selected monster.**
[`Ov002_CanTribute`](../src/overlay002/Ov002_CanTribute.c) adds the selected monster to the choices for a
Tribute. You can still use one of your own monsters for a one-Tribute Summon and leave the selected monster
where it is. The card says to use the selected monster instead.

**386. White Horns D. forces you to remove a Spell.**
[`Ov002_ChooseGraveRemovalTargets`](../src/overlay002/Ov002_ChooseGraveRemovalTargets.c) opens the opponent's
Graveyard without asking whether you want to use the effect. If there is one eligible Spell, you have to
remove it and White Horns D. gains 300 ATK. The card makes the effect optional.

**387. Judgment of Pharaoh turns off effects that are already working.**
[`Ov002_CollectEffectNegationFlags`](../src/overlay002/Ov002_CollectEffectNegationFlags.c) shuts off the
opponent's ongoing monster effects when you use the Yu-Jo Friendship option. An opposing Amazoness Paladin
loses even the 100 ATK it gains for itself. The card says this option stops the opponent from activating
monster effects.

**388. Diffusion Wave-Motion stops a monster's effect even when it survives.**
[`Ov002_ComputeBattleDamage`](../src/overlay002/Ov002_ComputeBattleDamage.c) marks the attacked monster before
checking whether battle destroyed it. The mark still blocks its effect if it survives. A face-down Marshmallon
survives the attack and deals none of its usual 1,000 damage.

**389. Baou loses its effect when both monsters are destroyed.**
[`Ov002_ComputeBattleDamage`](../src/overlay002/Ov002_ComputeBattleDamage.c) clears the sword's effect when
both monsters lose the battle. If the equipped attacker ties with an Attack Position Granadora, Granadora
still deals 2,000 damage to its owner. The sword is meant to stop that effect when its wearer destroys
Granadora.

**390. Reverse Trap misses Metalmorph's extra ATK.**
[`Ov002_ComputeBattleStats`](../src/overlay002/Ov002_ComputeBattleStats.c) still adds half the target's ATK
during the attack. With no other effects, a 2,000 ATK monster attacking a 1,000 ATK monster fights at 2,200
ATK. Reversing both of Metalmorph's bonuses would put it at 1,200 ATK.

**391. Metalmorph gives its extra ATK automatically.**
[`Ov002_ComputeBattleStats`](../src/overlay002/Ov002_ComputeBattleStats.c) adds the extra ATK whenever the
equipped monster attacks a monster. Against a 1,000 ATK target, your monster gains the extra 500 ATK with no
chance to decline. The card gives you that choice.

**392. Misfortune misses the ATK cut from Adhesion Trap Hole.**
[`Ov002_ComputeCardStats`](../src/overlay002/Ov002_ComputeCardStats.c) uses half the original ATK as the
starting point for current ATK. The original value stays the same. If a 2,000 ATK monster shows 1,000 ATK
after the Trap, Misfortune still deals 1,000 damage. Halving the original ATK as the Trap describes would make
it deal 500.

**393. Three cards overlook a required card in the back row.**
[`Ov002_CountFaceUpCardsOfExcept`](../src/overlay002/Ov002_CountFaceUpCardsOfExcept.c) looks for the required
names only in Monster Zones, though the card texts ask for them face up on your side. Sage's Stone stays
unavailable if your only face-up Dark Magician Girl is equipped to Relinquished. An equipped Don Zaloog
likewise fails the check for Mustering of the Dark Scorpions and Dark Scorpion Combination.

**394. Trap of Board Eraser gives the discard the wrong source.**
[`Ov002_DealEffectDamage`](../src/overlay002/Ov002_DealEffectDamage.c) credits the player who played Sparks
for a discard caused by the other player's Trap. If the Sparks player chooses Despair from the Dark, it stays
in the Graveyard even with a free Monster Zone. The Trap should make it return to the field.

**395. Inferno Reckless Summon overlooks Neo Bubbleman.**
[`Ov002_FilterInfernoRecklessSummonMonster`](../src/overlay002/Ov002_FilterInfernoRecklessSummonMonster.c)
checks whether Neo Bubbleman could be summoned by this effect before it checks the name the monster uses on
the field. If the opponent's only monster is an active Neo Bubbleman, they get no choice and summon nothing.
They should be able to choose it as Elemental Hero Bubbleman and summon an ordinary Bubbleman from their Deck
if there is room.

**396. D - Counter can destroy the attacker's replacement.**
[`Ov002_FitsSlotDCounter`](../src/overlay002/Ov002_FitsSlotDCounter.c) looks for a face-up monster in the
attacker's old zone. With five monsters out, the attacker can chain Enemy Controller, Tribute the attacker and
take a second monster from the defending side into that zone. D - Counter destroys the stolen monster.

**397. Ready for Intercepting lets you choose a Token.**
[`Ov002_FitsSlotFaceUpTargetByCardRule`](../src/overlay002/Ov002_FitsSlotFaceUpTargetByCardRule.c) accepts a
Sheep Token that DNA Surgery has made a Warrior. The Trap is spent and the Token remains face up. A Token that
was already in Defence Position stays there.

**398. Winged Kuriboh LV10 destroys face-down monsters in Attack Position.**
[`Ov002_FitsSlotOpposingAttackPosition`](../src/overlay002/Ov002_FitsSlotOpposingAttackPosition.c) includes
face-down monsters in Attack Position. If Darkness Approaches turns a Cyber Dragon in Attack Position face
down, Winged Kuriboh LV10 can destroy it and add 2,100 to the damage.

**399. Supercharge ignores DNA Surgery.**
[`Ov002_FitsSlotOwnFaceUpMonsterByRule`](../src/overlay002/Ov002_FitsSlotOwnFaceUpMonsterByRule.c) checks the
printed Type for Machine. If DNA Surgery turns your only monster, Submarineroid, into a Dinosaur, Supercharge
can still let you draw two cards when the opponent attacks.

**400. Multiplication of Ants can take a Tribute without making any Tokens.**
[`Ov002_FitsSlotTributeForSpecialSummon`](../src/overlay002/Ov002_FitsSlotTributeForSpecialSummon.c) lets you
Tribute the opposing Insect marked by Soul Exchange when you have one free Monster Zone. This leaves you with
the same one free zone. The Insect goes to the Graveyard and neither Token appears.

**401. Big Evolution Pill still charges Tributes to Set a Dinosaur.**
[`Ov002_GetNormalSummonOrSetMaskByMode`](../src/overlay002/Ov002_GetNormalSummonOrSetMaskByMode.c) waives
Tributes only for a face-up Normal Summon. If you Tribute your last monster to activate the Pill, you can
Normal Summon Ultimate Tyranno face up with no Tributes. The game gives you no option to Set it.

**402. Gradius' Option can arrive without a Gradius it can choose.**
[`Ov002_GetSpecialSummonMask`](../src/overlay002/Ov002_GetSpecialSummonMask.c) allows the summon if you have a
face-up Gradius and a free zone. If DNA Surgery makes Gradius a Dragon and Lord of D. protects it, the game
puts the Option on the field before it checks whether you can choose Gradius. The Option never copies its ATK
and DEF and stays on the field when Gradius leaves.

**403. Dark Necrofear loses its End Phase effect after a change of control.**
[`Ov002_HandleSlotDepartureEffects`](../src/overlay002/Ov002_HandleSlotDepartureEffects.c) saves the effect
only if the player who controlled Dark Necrofear also owned it. If you give yours away with Creature Swap and
destroy it in battle, it stays in your Graveyard through the End Phase. It cannot equip itself to an opposing
monster that turn.

**404. Three effects count destroyed Equip Cards as monsters.**
[`Ov002_HandleSlotDepartureEffects`](../src/overlay002/Ov002_HandleSlotDepartureEffects.c) still uses the
monster Type of a card equipped to Relinquished. Destroy only the equipped Fairy and Mokey Mokey Smackdown can
raise Mokey Mokey to 3,000 ATK. Destroy an equipped face-up Beast and Maji-Gire Panda can gain 500 ATK. If
that Beast goes to the Graveyard, the player who equipped it can also pay 1,000 life points to summon Forest
Guard Green Baboon.

**405. Sacred Phoenix of Nephthys stays in the Graveyard after it is destroyed as equipment.**
[`Ov002_HandleSlotDepartureEffects`](../src/overlay002/Ov002_HandleSlotDepartureEffects.c) only saves the
revival on the field when the Phoenix is destroyed in a Monster Zone. If Mystical Space Typhoon destroys it
while it is equipped to Relinquished, it stays in its owner's Graveyard on their next Standby Phase, even with
room to return. No Spell or Trap Cards are destroyed by its effect.

**406. Upstart Goblin can ignore three replies when Simochi is in play.** If the player who uses Upstart
Goblin controls Bad Reaction to Simochi, the game lets their opponent answer with Spell of Pain, Barrel Behind
the Door or Trap of Board Eraser. [`Ov002_QueueGainLifePoints`](../src/overlay002/Ov002_QueueGainLifePoints.c)
skips the step that applies those replies. The opponent still takes 1,000 damage, and Trap of Board Eraser
makes nobody discard.

**407. Jirai Gumo and Reversal Quiz cut large life-point changes short.** On a wrong Jirai Gumo call,
[`Ov002_QueueLoseLifePointsKindThree`](../src/overlay002/Ov002_QueueLoseLifePointsKindThree.c) takes 65,535
life points at most, so 132,000 drops to 66,465. Half would leave 66,000. On a correct Reversal Quiz call,
[`Ov002_QueueSetLifePoints`](../src/overlay002/Ov002_QueueSetLifePoints.c) cuts either exchanged total above
65,535 down to that number. These examples were traced in the code.

**408. Degenerate Circuit can remove a face-up Miracle Jurassic Egg.** Tail Swipe can try to return the Egg to
the hand. [`Ov002_QueueSlotDeparture`](../src/overlay002/Ov002_QueueSlotDeparture.c) changes that move to
removal after the game has checked whether the move is allowed. The Egg goes to the removed pile despite its
protection.

**409. A Rival Appears! can summon through Jowgen's ban.** The opponent can answer it with Call of the Haunted
to bring back Jowgen the Spiritualist. With a free Monster Zone and an eligible monster in hand,
[`Ov002_ResolveARivalAppears`](../src/overlay002/Ov002_ResolveARivalAppears.c) still lets the player Special
Summon while Jowgen is face up.

**410. Mirror Wall can cancel out Limiter Removal's ATK increase.** If Mirror Wall has already cut an
attacking Machine's ATK from 2,000 to 1,000,
[`Ov002_ResolveApplyCalculatedMonsterEffects`](../src/overlay002/Ov002_ResolveApplyCalculatedMonsterEffects.c)
doubles the 1,000. The game halves the result again, leaving the Machine at 1,000 ATK.

**411. Shield & Sword swaps the stats of a monster summoned in reply.** Call of the Haunted can bring a
monster back before Shield & Sword takes effect.
[`Ov002_ResolveApplyKindTwoToFittingSlots`](../src/overlay002/Ov002_ResolveApplyKindTwoToFittingSlots.c)
includes that face-up monster when it swaps original ATK and DEF, even though the card excludes later summons.

**412. Union Attack caps its ATK boost at 65,535.**
[`Ov002_ResolveCalculateTargetStatEffect`](../src/overlay002/Ov002_ResolveCalculateTargetStatEffect.c) cuts
the total ATK from the other monsters to 65,535. With 67,200 ATK on one ally, a 1,000 ATK target reaches
66,535 in battle. The full boost would bring it to 68,200. The example was traced in the code.

**413. Chain Destruction destroys spare Apophis Trap Cards.** When Embodiment of Apophis is Special Summoned,
[`Ov002_ResolveChainDestruction`](../src/overlay002/Ov002_ResolveChainDestruction.c) can destroy copies in its
summoner's hand and Deck. Those copies are still Trap Cards, while Chain Destruction says to destroy matching
monsters.

**414. Combination Attack can stall the duel after Creature Swap.** Take an X-Head Cannon equipped with the
opponent's Z-Metal Tank and attack a monster with higher DEF so both monsters stay on the field. If you have a
free Monster Zone and the opponent has none,
[`Ov002_ResolveCombinationAttack`](../src/overlay002/Ov002_ResolveCombinationAttack.c) repeatedly tries to
summon the Tank on the opponent's full field.

**415. Covering Fire loses most of a very large ATK boost.**
[`Ov002_ResolveCoveringFire`](../src/overlay002/Ov002_ResolveCoveringFire.c) turns a 67,200 ATK ally's boost
into just 1,664. A face-up 1,000 ATK monster in Attack Position still loses to a 3,000 ATK attacker. The
example was traced in the code.

**416. Cross Counter can be offered when the attacker is stronger.**
[`Ov002_ResolveDamageCalculation`](../src/overlay002/Ov002_ResolveDamageCalculation.c) sends 1,664 ATK to the
Trap's check when the attacker has 67,200 ATK. With a 2,000 DEF monster, the game lets you spend the Trap,
then uses the full ATK and destroys your defender. The example was traced in the code.

**417. Hammer Shot can miss the strongest monster.**
[`Ov002_ResolveDestroyByExtremeStat`](../src/overlay002/Ov002_ResolveDestroyByExtremeStat.c) keeps only the
low 16 bits of the highest ATK. At 67,200 ATK the game looks for 1,664, so the strongest monster survives. The
high-ATK example was traced in code.

**418. Weather Report can give an extra Battle Phase a turn late.**
[`Ov002_ResolveDestroySwordsAndGrantEffect`](../src/overlay002/Ov002_ResolveDestroySwordsAndGrantEffect.c)
lets the bonus carry over when you flip Weather Report in your own Main Phase 2 and destroy an opponent's
Swords of Revealing Light. You can battle twice on your next turn even though the text only offers a
carry-over when the effect happens on the opponent's turn.

**419. Mind Crush can miss a correct guess.**
[`Ov002_ResolveDiscardDeclaredNameOrRandom`](../src/overlay002/Ov002_ResolveDiscardDeclaredNameOrRandom.c)
checks both hands again before looking for the declared card. If you use your last card to pay for a reply
such as Phoenix Wing Wind Blast, the opponent keeps the cards you correctly named.

**420. Graceful Charity can let you keep an extra card.**
[`Ov002_ResolveDrawThenDiscard`](../src/overlay002/Ov002_ResolveDrawThenDiscard.c) asks for only one discard
if two of your three draws are planted Parasite Paracides. With one ordinary card already in your hand and one
drawn, you can keep one of those ordinary cards even though you have two to discard.

**421. Blast Sphere can stay equipped after a skipped Standby Phase.**
[`Ov002_ResolveEquipSelfOrChangeLifePoints`](../src/overlay002/Ov002_ResolveEquipSelfOrChangeLifePoints.c)
gives Blast Sphere a mark that lasts through the attacker's next turn. If the attacker skips that Standby
Phase with Solomon's Lawbook, the mark expires anyway. At the next Standby Phase they play, neither card is
destroyed by Blast Sphere and no damage is dealt.

**422. Goddess of Whim can change another monster's ATK.**
[`Ov002_ResolveGoddessOfWhim`](../src/overlay002/Ov002_ResolveGoddessOfWhim.c) applies the coin toss to the
monster now in Goddess of Whim's zone. With a full row, a reply with Magical Dimension can tribute Goddess of
Whim and put a Spellcaster into that only gap. The replacement's ATK can double or halve.

**423. Level Modulation can ignore a Barrier Statue summoned in reply.** The game checks the monster?s
Attribute when you pick it. [`Ov002_ResolveLevelModulation`](../src/overlay002/Ov002_ResolveLevelModulation.c)
skips that check when it brings the monster back. If the opponent chains Call of the Haunted to revive Barrier
Statue of the Abyss, your WIND Armed Dragon LV3 can still return.

**424. Ordeal of a Traveler can return a monster that never attacked.**
[`Ov002_ResolveOrdealOfATraveler`](../src/overlay002/Ov002_ResolveOrdealOfATraveler.c) returns the monster in
the attacker's old zone if the guess is wrong. With five monsters, the attacker's player can reply with
Spiritual Earth Art - Kurogane, tribute their EARTH attacker and revive Gemini Elf into that gap. The Elf goes
back to the hand.

**425. Owner's Seal can destroy a monster that could have gone home.**
[`Ov002_ResolveOwnersSeal`](../src/overlay002/Ov002_ResolveOwnersSeal.c) tries to return borrowed monsters
from your side first, one at a time. After Creature Swap, if the opponent's five zones are still full, their
monster on your side is destroyed before your monster comes back. Both monsters would fit if they changed
sides together.

**426. Graceful Dice and Skull Dice affect monsters summoned in reply.**
[`Ov002_ResolveRollForMonsterStatChange`](../src/overlay002/Ov002_ResolveRollForMonsterStatChange.c) checks
which monsters are on the field after it rolls the die. A monster revived by a chained Call of the Haunted can
gain ATK and DEF from your Graceful Dice or lose them to your opponent's Skull Dice. Both card texts exclude
monsters summoned after activation.

**427. Mustering of the Dark Scorpions ignores Barrier Statues.**
[`Ov002_ResolveSummonDistinctDarkScorpions`](../src/overlay002/Ov002_ResolveSummonDistinctDarkScorpions.c)
lets you pick a Scorpion from your hand by name without checking its Attribute. With Don Zaloog and a free
zone, you can still summon Cliff the Trap Remover even with two active Barrier Statues that allow different
Attributes.

**428. Insect Imitation reveals the monster in Defence Position.**
[`Ov002_ResolveSummonFilteredDeckChoice`](../src/overlay002/Ov002_ResolveSummonFilteredDeckChoice.c) starts
the summon face up and keeps it that way if you choose Defence Position. The opponent can see the monster
straight away and any effects that require it to be face up can apply.

**429. Time Machine bypasses Scapegoat.**
[`Ov002_ResolveTimeMachine`](../src/overlay002/Ov002_ResolveTimeMachine.c) checks whether the player using the
Trap can Special Summon. If the opponent made four Sheep Tokens on your turn, destroy their other monster in
battle. Time Machine can revive it on their side even though Scapegoat forbids another summon.

**430. Steel Scorpion counts the new controller's turns.**
[`Ov002_RunEndPhase`](../src/overlay002/Ov002_RunEndPhase.c) counts down the mark on the monster during its
current controller's turns. If you take the attacker with Creature Swap on your next turn, it can be destroyed
at the end of your following turn. That is one turn before the card says to destroy it.

**431. A skipped turn can leave Ekibyo Drakmord attached.**
[`Ov002_RunEndPhase`](../src/overlay002/Ov002_RunEndPhase.c) counts a turn skipped by Gamble but skips the
destruction and the return to hand. If that was the second turn, the game never tries again while the same
player controls the equipped monster. The monster still cannot attack.

**432. Hannibal Necromancer adds its counter only on a Normal Summon.**
[`Ov002_RunNormalSummonOrSet`](../src/overlay002/Ov002_RunNormalSummonOrSet.c) starts the effect that gives
Hannibal its Spell Counter. A Flip Summon or a Special Summon such as Monster Reborn skips that effect.
Hannibal has no counter of its own to spend on a face-up Trap.

**433. Two cards count a skipped Standby Phase.**
[`Ov002_RunStandbyPhase`](../src/overlay002/Ov002_RunStandbyPhase.c) still advances the counts for Dark Snake
Syndrome and Shattered Axe if Solomon's Lawbook skips your Standby Phase. Skip the first one after activating
Dark Snake Syndrome and its first hit takes 400 life points from each player instead of 200. A monster linked
to Shattered Axe still loses 500 ATK during the skipped phase.

**434. Battle-Scarred can charge one player twice.**
[`Ov002_RunStandbyPhase`](../src/overlay002/Ov002_RunStandbyPhase.c) charges the Archfiend's new controller
both payments after Creature Swap. With enough life points and no Pandemonium, a linked Skull Archfiend of
Lightning costs its new controller 1,000 life points during their Standby Phase. The Trap's controller paid
nothing for that monster.

**435. Rope of Life can bring back two monsters.**
[`Ov002_StartRopeOfLife`](../src/overlay002/Ov002_StartRopeOfLife.c) saves every eligible monster sent to your
Graveyard in the battle. If two monsters you own destroy each other after Creature Swap, the Trap can revive
both when you have room. Both get 800 extra ATK.

**436. Serial Spell copies Double Attack without its Level.**
[`Ov002_StartSerialSpell`](../src/overlay002/Ov002_StartSerialSpell.c) discards your hand without carrying
over the Level of the monster discarded for Double Attack. The copy looks for a monster below Level 0, so it
lets you choose none. The original Double Attack can still give its target a second attack.

## Possible faults

These depend on something that the code or the text leaves open.

**437. The two Jars use the owner's side for a planted Parasite Paracide.**
[`Ov002_ResolveCyberJar`](../src/overlay002/Ov002_ResolveCyberJar.c) can send the card to its owner's
Graveyard if that player fills all five zones with the first five picks, even when the player who picked it up
has room. [`Ov002_ResolveMorphingJar2`](../src/overlay002/Ov002_ResolveMorphingJar2.c) counts the card for the
player who picked it up but can place it face down on its owner's side. The card texts leave the side for a
planted card implicit.

**438. My Body as a Shield cannot protect Metal Reflect Slime from XY-Dragon Cannon.**
[`Ov002_CanEffectDestroyMonster`](../src/overlay002/Ov002_CanEffectDestroyMonster.c) never offers this reply
to XY-Dragon Cannon or Chiron the Mage, even when they target the Slime in a Monster Zone. The Slime is both a
monster and a Trap, and those effects say they destroy Spell or Trap Cards. The card texts leave room for
either reading of whether My Body as a Shield should apply.

**439. Pigeonholing Books of Spell works with fewer than three cards.**
[`Ov002_CanActivateWithCardsInOwnDeck`](../src/overlay002/Ov002_CanActivateWithCardsInOwnDeck.c) lets you play
it with one or two cards in your Deck. The game lets you reorder just the cards left. The card describes three
but does not say what to do with a shorter Deck.

**440. Backfire uses the monster's printed Attribute.**
[`Ov002_CommandDestroyCard`](../src/overlay002/Ov002_CommandDestroyCard.c) checks the printed Attribute, and
battle destruction does the same. A monster made FIRE by DNA Transplant can be destroyed and sent to the
Graveyard without dealing 500 damage. The text can be read as checking the monster after it reaches the
Graveyard.

**441. Human-Wave Tactics counts printed Levels.**
[`Ov002_CommandDestroyInBattle`](../src/overlay002/Ov002_CommandDestroyInBattle.c) records battle losses using
the Level printed on the card. A Level 3 WATER Normal Monster that was Level 2 under A Legendary Ocean gives
no replacement. The text does not say when to check the monster's Level.

**442. Curse of Anubis skips monsters already in Defence Position.**
[`Ov002_FitsSlotFaceUpGroupEffect`](../src/overlay002/Ov002_FitsSlotFaceUpGroupEffect.c) leaves those monsters
with their usual DEF and lets them change position if otherwise allowed. A face-up Effect Monster in Attack
Position changes to Defence Position and is locked there for the turn. The game sets its DEF to zero before
adding bonuses and penalties. Its original DEF stays the same. The text could mean only monsters that changed
position.

**443. Prepare to Strike Back can deal zero damage on a wrong call.**
[`Ov002_ResolvePrepareToStrikeBack`](../src/overlay002/Ov002_ResolvePrepareToStrikeBack.c) takes the
attacker's ATK minus the defender's DEF and stops at zero. Against 2,000 DEF, an attack with 1,500 ATK costs
the Trap's controller nothing on a wrong call. If the text means the gap between the two numbers, the cost
should be 500 life points.

**444. Negating Instant Fusion or Ritual Foregone still uses up the turn's play.** Both Spells mark the turn
when you pay 1,000 life points. If Goblin Out of the Frying Pan negates the activation and returns the Spell,
[`Ov002_CanActivateInstantFusion`](../src/overlay002/Ov002_CanActivateInstantFusion.c) and
[`Ov002_CanActivateRitualForegone`](../src/overlay002/Ov002_CanActivateRitualForegone.c) still refuse another
try that turn. The wording leaves room for whether the limit counts an attempt that was stopped.

**445. Shining Flare Wingman and Steam Healer skip their effects against a Trap Monster.**
[`Ov002_CanActivateMonsterToGraveByBattle`](../src/overlay002/Ov002_CanActivateMonsterToGraveByBattle.c) sees
Embodiment of Apophis as a Trap after it loses in battle. Neither Hero's effect triggers. Apophis has 1,600
ATK as a monster, but the texts leave open which ATK to use after it goes to the Graveyard. A wrong life-point
total is unproved.

**446. Shinato skips its effect against a defending Trap Monster.**
[`Ov002_CanActivateShinatoKingOfAHigherPlane`](../src/overlay002/Ov002_CanActivateShinatoKingOfAHigherPlane.c)
rules out Embodiment of Apophis after destroying it in Defence Position. Apophis has 1,600 ATK as a monster
and no ATK as a Trap. The card texts leave open whether Shinato should use the original ATK Apophis had as a
monster, so a wrong life-point total is unproved.

**447. Fatal Abacus skips a Trap that fought as a monster.**
[`Ov002_CommandDestroyInBattle`](../src/overlay002/Ov002_CommandDestroyInBattle.c) counts only cards printed
as monsters. When a summoned Embodiment of Apophis is destroyed in battle and goes to the Graveyard, its owner
avoids the 500 damage. The text leaves open whether Fatal Abacus counts a card that only acted as a monster on
the field.

**448. Forest Guard Green Baboon ignores a change to Beast.**
[`Ov002_HandleSlotDepartureEffects`](../src/overlay002/Ov002_HandleSlotDepartureEffects.c) checks the
destroyed card's printed Type. When a Machine turned into a Beast by DNA Surgery is destroyed and sent to the
Graveyard, the game gives no option to pay 1,000 life points to summon Baboon. The card text leaves room for
checking its Type in the Graveyard.

**449. Chain Destruction can destroy cards in the Fusion Deck.** After a Fusion Monster with 2,000 ATK or less
is summoned, [`Ov002_ResolveChainDestruction`](../src/overlay002/Ov002_ResolveChainDestruction.c) can send
spare copies from the Fusion Deck to the Graveyard. It also skips the main Deck shuffle. The wording suggests
the main Deck, but similar cards handle Fusions differently.

**450. HERO Flash!! leaves out Heroes summoned later.**
[`Ov002_ResolveHEROFlash`](../src/overlay002/Ov002_ResolveHEROFlash.c) gives direct attacks only to the
face-up Normal Elemental Heroes already there when it finishes. If you summon Avian afterwards, it cannot use
the Spell to attack directly past an opposing monster. The text could mean the Heroes there at the time or all
Heroes that qualify during the turn.

**451. Magician's Unite leaves Spellcasters in Defence Position free to attack later.**
[`Ov002_ResolveMagiciansUnite`](../src/overlay002/Ov002_ResolveMagiciansUnite.c) stops only the other face-up
Spellcasters already in Attack Position. If you switch a third Spellcaster from Defence Position to Attack
Position afterwards, it can still attack. The text could mean only Spellcasters that you could have chosen.

**452. Tricky's Magic 4 counts monsters after replies.**
[`Ov002_ResolveSummonTokens`](../src/overlay002/Ov002_ResolveSummonTokens.c) counts the opponent's monsters
when the Spell resolves. If a reply raises that count from one to two, the Spell can give you two Tokens if
you have room. The English text leaves room for a count at activation or resolution.

**453. Deck Devastation Virus counts the turn already in progress.**
[`Ov002_ResolveVirusDestruction`](../src/overlay002/Ov002_ResolveVirusDestruction.c) starts the count on the
opponent's current turn if you use the Trap during it. A weak monster drawn on their third later turn escapes
destruction. The English text leaves some doubt about whether the turn already in progress should count.

**454. Castle of Dark Illusions leaves out later Zombies.**
[`Ov002_UpdateCastleOfDarkIllusions`](../src/overlay002/Ov002_UpdateCastleOfDarkIllusions.c) gives the later
200 ATK and DEF boosts only to Zombies already linked to the Castle. A Zombie summoned after the flip effect
resolves can miss the boost while an earlier Zombie gains it. The English text leaves the group open to
interpretation.
