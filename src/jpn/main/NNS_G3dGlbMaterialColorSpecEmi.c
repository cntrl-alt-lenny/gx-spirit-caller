#include "../game/model_globals.h"
#include "../game/library_objects.h"

/* The word goes to the SPE_EMI geometry command, where bit 15 asks for the shininess table to be
 * used. */
void NNS_G3dGlbMaterialColorSpecEmi(int specular, int emission, int useShininessTable) {
    gG3dGlobal.specEmi = specular | (emission << 16) | ((useShininessTable != 0) << 15);
}
