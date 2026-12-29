#include "../game/object3d.h"

ModelNode gObject3dSampledTransform;
Matrix43 gObject3dSavedPositionMatrices[NODE_MATRICES];
Matrix43 gObject3dNodeVectorMatrices[NODE_MATRICES];
Matrix43 gObject3dNodeMatrices[NODE_MATRICES];
Matrix43 gObject3d_IncomingNodeMatrices[NODE_MATRICES];
