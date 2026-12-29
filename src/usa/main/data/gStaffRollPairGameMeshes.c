#include "../../game/script_assets.h"

extern char gPath_duel3d_cursor_blue_5tx[];

struct StaffRollMeshes gStaffRollPairGameMeshes = {
    {
        { MESH_QUADS, 1, gStaffRollPairGameCursorVertices, gStaffRollPairGameTexCoords,
          gPath_duel3d_cursor_blue_5tx, 3, 2, 2, 1, 0x0, 0x2c00, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, gStaffRollPairGamePictureVertices, gStaffRollPairGameTexCoords,
          0, 5, 4, 4, 0, 0x15000, 0xb700, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, gStaffRollPairGamePictureVertices, gStaffRollPairGameTexCoords,
          0, 5, 4, 4, 0, 0x14000, 0xa200, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, gStaffRollPairGamePictureVertices, gStaffRollPairGameTexCoords,
          0, 5, 4, 4, 0, 0x13000, 0x8d00, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, gStaffRollPairGamePictureVertices, gStaffRollPairGameTexCoords,
          0, 5, 4, 4, 0, 0x12000, 0x7800, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, gStaffRollPairGamePictureVertices, gStaffRollPairGameTexCoords,
          0, 5, 4, 4, 0, 0x11000, 0x6300, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, gStaffRollPairGamePictureVertices, gStaffRollPairGameTexCoords,
          0, 5, 4, 4, 0, 0x10000, 0x4e00, { 0, 0, 0 }, 0 },
    },
};
