#ifndef GAME_PLAYER_REWARDS_H_
#define GAME_PLAYER_REWARDS_H_

/* Check title requirements and record player rewards. */

extern void Closet_AddItem(int bit);
extern void PlayerTitle_CheckDuelists(int unusedDuelist);
extern void PlayerTitle_CheckRecipes(void);
/* The caller supplies a duelist ID which the function ignores. */
extern void PlayerTitle_CheckSpirits(int unused0);
extern int PlayerTitle_IsUnlocked(int title);
extern unsigned int Player_GetNextLevelExp(int level);
extern int Spirit_IsObtained(int duelist);
extern void Spirit_Obtain(int duelist);

#endif /* GAME_PLAYER_REWARDS_H_ */
