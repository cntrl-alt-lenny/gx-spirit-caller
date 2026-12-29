/* Start field selections, test available actions and record the choice. */
#ifndef GAME_OV002_FIELD_SELECTION_H_
#define GAME_OV002_FIELD_SELECTION_H_

#include "game/ov002_ai_filter.h"
#include "game/types.h"

int Ov002_CanCancelFieldSelection(int allowForKindsTwoAndThree);
void Ov002_CancelAttackSelection(int player, int slot);
void Ov002_ClearSelectionAction(void);
int Ov002_GetActiveSelectionKind(void);
int Ov002_GetFirstSelectionSide(void);
int Ov002_GetPhaseChoiceMask(void);
int Ov002_GetSelectionActionMask(int player, int area, u32 index);
int Ov002_IsKind1SelectionActive(unsigned short *active);
void Ov002_RecordSelectedAction(int player, int area, int index, int action);
int Ov002_RejectRevealSelection(int player, int area, int index);
int Ov002_RunFieldSelectionScreen(void);
void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);
void Ov002_StartKind9CardSelection(int filter);
void Ov002_StartLocalSelection(int kind);

#endif /* GAME_OV002_FIELD_SELECTION_H_ */
