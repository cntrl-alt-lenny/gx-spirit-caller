#include "../game/library_objects.h"

extern G3dGlobal gG3dGlobal;

/* The word goes to the SPE_EMI geometry command, where bit 15 asks for the shininess table to be
 * used. */
void NNS_G3dGlbMaterialColorSpecEmi(int specular, int emission, int useShininessTable) {
    gG3dGlobal.specEmi = specular | (emission << 16) | ((useShininessTable != 0) << 15);
}
