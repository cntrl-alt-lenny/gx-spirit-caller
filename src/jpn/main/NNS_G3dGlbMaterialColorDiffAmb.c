#include "../game/model_globals.h"
#include "../game/library_objects.h"

/* The word goes to the DIF_AMB geometry command, where bit 15 asks for the diffuse colour to be
 * the vertex colour too. */
void NNS_G3dGlbMaterialColorDiffAmb(int diffuse, int ambient, int isVertexColour) {
    gG3dGlobal.diffAmb = diffuse | (ambient << 16) | ((isVertexColour != 0) << 15);
}
