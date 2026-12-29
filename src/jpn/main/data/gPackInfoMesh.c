/* Pack picture quad. */
#include "../../game/script_assets.h"

extern unsigned char gPackInfoMeshVertices[];
extern unsigned char gPackInfoMeshTexCoords[];
extern char gPackInfoMeshTexturePath[];

struct PackPictureMesh gPackInfoMesh = {
    {
        { MESH_QUADS, 1, (const u16 *)gPackInfoMeshVertices, (const short *)gPackInfoMeshTexCoords,
          gPackInfoMeshTexturePath, 5, 3, 4, 0, 0x0, 0x0,
          { 0, 0, 0 }, 0 },
    },
};
