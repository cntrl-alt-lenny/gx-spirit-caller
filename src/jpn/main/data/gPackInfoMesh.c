/* Pack picture quad. */
#include "../../game/script_assets.h"

extern char gPackInfoMeshTexturePath[];

struct PackPictureMesh gPackInfoMesh = {
    {
        { MESH_QUADS, 1, gPackInfoMeshVertices.vertices, gPackInfoMeshTexCoords,
          gPackInfoMeshTexturePath, 5, 3, 4, 0, 0x0, 0x0,
          { 0, 0, 0 }, 0 },
    },
};
