#include "../game/ov002_command.h"

extern void Ov002_CommandStartDuel(void);
extern void Ov002_CommandWaitForTurnDisplay(void);
extern void Ov002_CommandClearTurnFlags(void);
extern void Ov002_CommandChangeTurn(void);
extern void Ov002_CommandShowDuelResult(void);
extern void Ov002_CommandShowExodiaWin(void);
extern void Ov002_CommandShowDestinyBoardWin(void);
extern void Ov002_CommandShowFinalCountdownWin(void);
extern void Ov002_CommandSetDuelFlag(void);
extern void Ov002_CommandWait(void);
extern void Ov002_CommandShowTimeUp(void);
extern void Ov002_CommandEnterDrawPhase(void);
extern void Ov002_CommandEnterStandbyPhase(void);
extern void Ov002_CommandEnterMainPhaseOne(void);
extern void Ov002_CommandEnterBattlePhase(void);
extern void Ov002_CommandEnterMainPhaseTwo(void);
extern void Ov002_CommandEnterEndPhase(void);
extern void Ov002_CommandShowChainLink(void);
extern void Ov002_CommandShowResolvingLink(void);
extern void Ov002_CommandSetFieldSpell(void);
extern void Ov002_CommandShowAttackSelection(void);
extern void Ov002_CommandCalculateBattleDamage(void);
extern void Ov002_CommandShowBattleDamage(void);
extern void Ov002_CommandResetAttacks(void);
extern void Ov002_CommandAttackMonster(void);
extern void Ov002_CommandAttackDirectly(void);
extern void Ov002_CommandSetAttackUsed(void);
extern void Ov002_CommandEndBattlePhase(void);
extern void Ov002_CommandStartBattleCalculation(void);
extern void Ov002_CommandEndBattleCalculation(void);
extern void Ov002_CommandResumeBattleAtStepNine(void);
extern void Ov002_CommandNegateAttack(void);
extern void Ov002_CommandSaveBattleSlot(void);
extern void Ov002_CommandSetPlayerFlag(void);
extern void Ov002_CommandLoseDuel(void);
extern void Ov002_CommandGainLifePoints(void);
extern void Ov002_CommandLoseLifePoints(void);
extern void Ov002_CommandSetLifePoints(void);
extern void Ov002_CommandCancelBattleDamage(void);
extern void Ov002_CommandHighlightCard(void);
extern void Ov002_CommandShowTarget(void);
extern void Ov002_CommandSetSlotFlag(void);
extern void Ov002_CommandSendCardId(void);
extern void Ov002_CommandShowSummon(void);
extern void Ov002_CommandMoveCopyAndSetSummonFlags(void);
extern void Ov002_CommandCardActivation(void);
extern void Ov002_CommandShowCardEffect(void);
extern void Ov002_CommandShowActiveCardEffects(void);
extern void Ov002_CommandDestroyCard(void);
extern void Ov002_CommandDestroyInBattle(void);
extern void Ov002_CommandRemoveFromPlay(void);
extern void Ov002_CommandChangePosition(void);
extern void Ov002_CommandFlipCard(void);
extern void Ov002_CommandAddSlotEffect(void);
extern void Ov002_CommandRemoveSlotEffect(void);
extern void Ov002_CommandUpdateEffectNode(void);
extern void Ov002_CommandClearSlotFlagOne(void);
extern void Ov002_CommandSetSlotCounter(void);
extern void Ov002_CommandUpdateCounter(void);
extern void Ov002_CommandChangeCounters(void);
extern void Ov002_CommandMoveSlot(void);
extern void Ov002_CommandSwapSlots(void);
extern void Ov002_CommandMoveCopy(void);
extern void Ov002_CommandMoveCardFromSlot(void);
extern void Ov002_CommandMoveCopyToSlot(void);
extern void Ov002_CommandLinkSlots(void);
extern void Ov002_CommandSendScreen21(void);
extern void Ov002_CommandSetUpCard(void);
extern void Ov002_CommandUpdateSummonFlags(void);
extern void Ov002_CommandTributeCard(void);
extern void Ov002_CommandSetSteelScorpionCount(void);
extern void Ov002_CommandCreateMonster(void);
extern void Ov002_CommandShuffleMonsterSlots(void);
extern void Ov002_CommandShowTributeSlot(void);
extern void Ov002_CommandShowFusionMaterial(void);
extern void Ov002_CommandRecordFusionMaterial(void);
extern void Ov002_CommandShowFusion(void);
extern void Ov002_CommandHandShuffle(void);
extern void Ov002_CommandPlaceMonsterFromHand(void);
extern void Ov002_CommandPlaceSpellOrTrap(void);
extern void Ov002_CommandShowHandCard(void);
extern void Ov002_CommandSetHandOpen(void);
extern void Ov002_CommandCycleHandHighlight(void);
extern void Ov002_CommandDeckShuffle(void);
extern void Ov002_CommandDrawCards(void);
extern void Ov002_CommandSendDeckTop(void);
extern void Ov002_CommandReorderDeckCard(void);
extern void Ov002_CommandFlipDeckTopDisplay(void);
extern void Ov002_CommandReverseDecks(void);
extern void Ov002_CommandReturnGraveToDeck(void);
extern void Ov002_CommandSwapDecksAndGraves(void);
extern void Ov002_CommandShowCoinTosses(void);
extern void Ov002_CommandShowDieRoll(void);
extern void Ov002_CommandShowFriendshipScreen(void);
extern void Ov002_CommandShowDestinyBoardLetter(void);
extern void Ov002_CommandSendSummonNotice(void);
extern void Ov002_CommandSendFlipNotice(void);
extern void Ov002_CommandSendChainSide(void);
extern void Ov002_CommandMarkPosition(void);
extern void Ov002_CommandSeekMarker(void);
extern void Ov002_CommandSeekMarkerOnReply(void);
extern void Ov002_CommandShowPrompt(void);
extern void Ov002_CommandSendScreen3E(void);

void Ov002_DispatchCommand(void) {
    data_ov002_022cf08c.recheckField = 1;
    switch (COMMAND.p & DUEL_CMD_NUMBER_MASK) {
    case DUEL_CMD_START_DUEL:
        Ov002_CommandStartDuel();
        return;
    case DUEL_CMD_WAIT_FOR_TURN_DISPLAY:
        Ov002_CommandWaitForTurnDisplay();
        return;
    case DUEL_CMD_CLEAR_TURN_FLAGS:
        Ov002_CommandClearTurnFlags();
        return;
    case DUEL_CMD_CHANGE_TURN:
        Ov002_CommandChangeTurn();
        return;
    case DUEL_CMD_SHOW_DUEL_RESULT:
        Ov002_CommandShowDuelResult();
        return;
    case DUEL_CMD_SHOW_EXODIA_WIN:
        Ov002_CommandShowExodiaWin();
        return;
    case DUEL_CMD_SHOW_DESTINY_BOARD_WIN:
        Ov002_CommandShowDestinyBoardWin();
        return;
    case DUEL_CMD_SHOW_FINAL_COUNTDOWN_WIN:
        Ov002_CommandShowFinalCountdownWin();
        return;
    case DUEL_CMD_SET_DUEL_FLAG:
        Ov002_CommandSetDuelFlag();
        return;
    case DUEL_CMD_WAIT:
        Ov002_CommandWait();
        return;
    case DUEL_CMD_SHOW_TIME_UP:
        Ov002_CommandShowTimeUp();
        return;
    case DUEL_CMD_ENTER_DRAW_PHASE:
        Ov002_CommandEnterDrawPhase();
        return;
    case DUEL_CMD_ENTER_STANDBY_PHASE:
        Ov002_CommandEnterStandbyPhase();
        return;
    case DUEL_CMD_ENTER_MAIN_PHASE_ONE:
        Ov002_CommandEnterMainPhaseOne();
        return;
    case DUEL_CMD_ENTER_BATTLE_PHASE:
        Ov002_CommandEnterBattlePhase();
        return;
    case DUEL_CMD_ENTER_MAIN_PHASE_TWO:
        Ov002_CommandEnterMainPhaseTwo();
        return;
    case DUEL_CMD_ENTER_END_PHASE:
        Ov002_CommandEnterEndPhase();
        return;
    case DUEL_CMD_SHOW_CHAIN_LINK:
        Ov002_CommandShowChainLink();
        return;
    case DUEL_CMD_SHOW_RESOLVING_LINK:
        Ov002_CommandShowResolvingLink();
        return;
    case DUEL_CMD_SET_FIELD_SPELL:
        Ov002_CommandSetFieldSpell();
        return;
    case DUEL_CMD_SHOW_ATTACK_SELECTION:
        Ov002_CommandShowAttackSelection();
        return;
    case DUEL_CMD_CALCULATE_BATTLE_DAMAGE:
        Ov002_CommandCalculateBattleDamage();
        return;
    case DUEL_CMD_SHOW_BATTLE_DAMAGE:
        Ov002_CommandShowBattleDamage();
        return;
    case DUEL_CMD_RESET_ATTACKS:
        Ov002_CommandResetAttacks();
        return;
    case DUEL_CMD_ATTACK_MONSTER:
        Ov002_CommandAttackMonster();
        return;
    case DUEL_CMD_ATTACK_DIRECTLY:
        Ov002_CommandAttackDirectly();
        return;
    case DUEL_CMD_SET_ATTACK_USED:
        Ov002_CommandSetAttackUsed();
        return;
    case DUEL_CMD_END_BATTLE_PHASE:
        Ov002_CommandEndBattlePhase();
        return;
    case DUEL_CMD_START_BATTLE_CALCULATION:
        Ov002_CommandStartBattleCalculation();
        return;
    case DUEL_CMD_END_BATTLE_CALCULATION:
        Ov002_CommandEndBattleCalculation();
        return;
    case DUEL_CMD_RESUME_BATTLE_AT_STEP_NINE:
        Ov002_CommandResumeBattleAtStepNine();
        return;
    case DUEL_CMD_NEGATE_ATTACK:
        Ov002_CommandNegateAttack();
        return;
    case DUEL_CMD_SAVE_BATTLE_SLOT:
        Ov002_CommandSaveBattleSlot();
        return;
    case DUEL_CMD_SET_PLAYER_FLAG:
        Ov002_CommandSetPlayerFlag();
        return;
    case DUEL_CMD_LOSE_DUEL:
        Ov002_CommandLoseDuel();
        return;
    case DUEL_CMD_GAIN_LIFE_POINTS:
        Ov002_CommandGainLifePoints();
        return;
    case DUEL_CMD_LOSE_LIFE_POINTS:
        Ov002_CommandLoseLifePoints();
        return;
    case DUEL_CMD_SET_LIFE_POINTS:
        Ov002_CommandSetLifePoints();
        return;
    case DUEL_CMD_CANCEL_BATTLE_DAMAGE:
        Ov002_CommandCancelBattleDamage();
        return;
    case DUEL_CMD_HIGHLIGHT_CARD:
        Ov002_CommandHighlightCard();
        return;
    case DUEL_CMD_SHOW_TARGET:
        Ov002_CommandShowTarget();
        return;
    case DUEL_CMD_SET_SLOT_FLAG:
        Ov002_CommandSetSlotFlag();
        return;
    case DUEL_CMD_SEND_CARD_ID:
        Ov002_CommandSendCardId();
        return;
    case DUEL_CMD_SHOW_SUMMON:
        Ov002_CommandShowSummon();
        return;
    case DUEL_CMD_MOVE_COPY_AND_SET_SUMMON_FLAGS:
        Ov002_CommandMoveCopyAndSetSummonFlags();
        return;
    case DUEL_CMD_CARD_ACTIVATION:
        Ov002_CommandCardActivation();
        return;
    case DUEL_CMD_SHOW_CARD_EFFECT:
        Ov002_CommandShowCardEffect();
        return;
    case DUEL_CMD_SHOW_ACTIVE_CARD_EFFECTS:
        Ov002_CommandShowActiveCardEffects();
        return;
    case DUEL_CMD_DESTROY_CARD:
        Ov002_CommandDestroyCard();
        return;
    case DUEL_CMD_DESTROY_IN_BATTLE:
        Ov002_CommandDestroyInBattle();
        return;
    case DUEL_CMD_REMOVE_FROM_PLAY:
        Ov002_CommandRemoveFromPlay();
        return;
    case DUEL_CMD_CHANGE_POSITION:
        Ov002_CommandChangePosition();
        return;
    case DUEL_CMD_FLIP_CARD:
        Ov002_CommandFlipCard();
        return;
    case DUEL_CMD_ADD_SLOT_EFFECT:
        Ov002_CommandAddSlotEffect();
        return;
    case DUEL_CMD_REMOVE_SLOT_EFFECT:
        Ov002_CommandRemoveSlotEffect();
        return;
    case DUEL_CMD_UPDATE_EFFECT_NODE:
        Ov002_CommandUpdateEffectNode();
        return;
    case DUEL_CMD_CLEAR_SLOT_FLAG_ONE:
        Ov002_CommandClearSlotFlagOne();
        return;
    case DUEL_CMD_SET_SLOT_COUNTER:
        Ov002_CommandSetSlotCounter();
        return;
    case DUEL_CMD_UPDATE_COUNTER:
        Ov002_CommandUpdateCounter();
        return;
    case DUEL_CMD_CHANGE_COUNTERS:
        Ov002_CommandChangeCounters();
        return;
    case DUEL_CMD_MOVE_SLOT:
        Ov002_CommandMoveSlot();
        return;
    case DUEL_CMD_SWAP_SLOTS:
        Ov002_CommandSwapSlots();
        return;
    case DUEL_CMD_MOVE_COPY:
        Ov002_CommandMoveCopy();
        return;
    case DUEL_CMD_MOVE_CARD_FROM_SLOT:
        Ov002_CommandMoveCardFromSlot();
        return;
    case DUEL_CMD_MOVE_COPY_TO_SLOT:
        Ov002_CommandMoveCopyToSlot();
        return;
    case DUEL_CMD_LINK_SLOTS:
        Ov002_CommandLinkSlots();
        return;
    case DUEL_CMD_SCREEN_21:
        Ov002_CommandSendScreen21();
        return;
    case DUEL_CMD_SET_UP_CARD:
        Ov002_CommandSetUpCard();
        return;
    case DUEL_CMD_UPDATE_SUMMON_FLAGS:
        Ov002_CommandUpdateSummonFlags();
        return;
    case DUEL_CMD_TRIBUTE_CARD:
        Ov002_CommandTributeCard();
        return;
    case DUEL_CMD_SET_STEEL_SCORPION_COUNT:
        Ov002_CommandSetSteelScorpionCount();
        return;
    case DUEL_CMD_CREATE_MONSTER:
        Ov002_CommandCreateMonster();
        return;
    case DUEL_CMD_SHUFFLE_MONSTER_SLOTS:
        Ov002_CommandShuffleMonsterSlots();
        return;
    case DUEL_CMD_SHOW_TRIBUTE_SLOT:
        Ov002_CommandShowTributeSlot();
        return;
    case DUEL_CMD_SHOW_FUSION_MATERIAL:
        Ov002_CommandShowFusionMaterial();
        return;
    case DUEL_CMD_RECORD_FUSION_MATERIAL:
        Ov002_CommandRecordFusionMaterial();
        return;
    case DUEL_CMD_SHOW_FUSION:
        Ov002_CommandShowFusion();
        return;
    case DUEL_CMD_HAND_SHUFFLE:
        Ov002_CommandHandShuffle();
        return;
    case DUEL_CMD_PLACE_MONSTER_FROM_HAND:
        Ov002_CommandPlaceMonsterFromHand();
        return;
    case DUEL_CMD_PLACE_SPELL_OR_TRAP:
        Ov002_CommandPlaceSpellOrTrap();
        return;
    case DUEL_CMD_SHOW_HAND_CARD:
        Ov002_CommandShowHandCard();
        return;
    case DUEL_CMD_SET_HAND_OPEN:
        Ov002_CommandSetHandOpen();
        return;
    case DUEL_CMD_CYCLE_HAND_HIGHLIGHT:
        Ov002_CommandCycleHandHighlight();
        return;
    case DUEL_CMD_DECK_SHUFFLE:
        Ov002_CommandDeckShuffle();
        return;
    case DUEL_CMD_DRAW_CARDS:
        Ov002_CommandDrawCards();
        return;
    case DUEL_CMD_SEND_DECK_TOP:
        Ov002_CommandSendDeckTop();
        return;
    case DUEL_CMD_REORDER_DECK_CARD:
        Ov002_CommandReorderDeckCard();
        return;
    case DUEL_CMD_FLIP_DECK_TOP_DISPLAY:
        Ov002_CommandFlipDeckTopDisplay();
        return;
    case DUEL_CMD_REVERSE_DECKS:
        Ov002_CommandReverseDecks();
        return;
    case DUEL_CMD_RETURN_GRAVE_TO_DECK:
        Ov002_CommandReturnGraveToDeck();
        return;
    case DUEL_CMD_SWAP_DECKS_AND_GRAVES:
        Ov002_CommandSwapDecksAndGraves();
        return;
    case DUEL_CMD_SHOW_COIN_TOSSES:
        Ov002_CommandShowCoinTosses();
        return;
    case DUEL_CMD_SHOW_DIE_ROLL:
        Ov002_CommandShowDieRoll();
        return;
    case DUEL_CMD_FRIENDSHIP:
        Ov002_CommandShowFriendshipScreen();
        return;
    case DUEL_CMD_SHOW_DESTINY_BOARD_LETTER:
        Ov002_CommandShowDestinyBoardLetter();
        return;
    case DUEL_CMD_SEND_SUMMON_NOTICE:
        Ov002_CommandSendSummonNotice();
        return;
    case DUEL_CMD_FLIP_EFFECT:
        Ov002_CommandSendFlipNotice();
        return;
    case DUEL_CMD_SEND_CHAIN_SIDE:
        Ov002_CommandSendChainSide();
        return;
    case DUEL_CMD_MARKER:
        Ov002_CommandMarkPosition();
        return;
    case DUEL_CMD_SEEK_MARKER:
        Ov002_CommandSeekMarker();
        return;
    case DUEL_CMD_SEEK_MARKER_ON_REPLY:
        Ov002_CommandSeekMarkerOnReply();
        return;
    case DUEL_CMD_SHOW_PROMPT:
        Ov002_CommandShowPrompt();
        return;
    case DUEL_CMD_SEND_SCREEN_3E:
        Ov002_CommandSendScreen3E();
        return;
    default:
        COMMAND_QUEUE.active = 0;
        return;
    }
}
