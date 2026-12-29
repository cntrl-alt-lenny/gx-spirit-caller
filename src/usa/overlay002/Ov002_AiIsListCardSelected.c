#include "../game/ov002_ai_targets.h"
#include "../game/ov002_list_actions.h"

int Ov002_AiIsListCardSelected(int index) {
    return Ov002_GetListSelectionOrder(index) > 0;
}
