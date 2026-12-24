#include "../game/ov007_core.h"

/* The script player calls this when it closes the script. */
void Ov007_OnAttackEnd(Script **effect) {
    *effect = 0;
}
