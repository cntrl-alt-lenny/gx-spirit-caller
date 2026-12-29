/* The same 640 by 928 card quad as in the pack meshes, centred vertically. */
#include "game/script_assets.h"

struct {
    short vertices[4][3];
    char pad18[8];
} gCard128MeshVertices = {
    {
        { -320,  464, 0 },
        { -320, -464, 0 },
        {  320, -464, 0 },
        {  320,  464, 0 },
    },
};

struct {
    short texCoords[4][2];
    char texture[32];
} gCard128MeshTexCoordsAndPath = {
    {
        {    0,    0 },
        {    0, 4096 },
        { 4096, 4096 },
        { 4096,    0 },
    },
    "/card128/0000.5tx",
};

struct PackPictureMesh data_020f7dd0 = {
    {
        { MESH_QUADS, 1, (const u16 *)gCard128MeshVertices.vertices, &gCard128MeshTexCoordsAndPath.texCoords[0][0],
          gCard128MeshTexCoordsAndPath.texture, 5, 4, 4, 0, 0x17000, 0, { 0, 0, 0 }, 0 },
    },
};
