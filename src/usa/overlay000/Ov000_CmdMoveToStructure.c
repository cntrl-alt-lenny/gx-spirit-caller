/* MoveToStructure(structure): on the map */
#include "../game/ov000_story.h"

int Ov000_CmdMoveToStructure(int *args) {
    Ov011_GoToGoal(args[0]);
    return 1;
}
