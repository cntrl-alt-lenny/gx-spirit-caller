#ifndef GAME_SCRIPT_MESH_H_
#define GAME_SCRIPT_MESH_H_

/* Script_DrawModelVertices sends x, y and z as raw halfwords and scales signed u and v. */
typedef struct {
    short x, y, z;
} ScriptVertex;

typedef struct {
    short u, v;
} ScriptUV;

typedef struct {
    ScriptVertex vertices[4];
    char pad18[8];
} PaddedScriptQuad;

extern PaddedScriptQuad gDuelEffectSubMeshVertices3;
extern PaddedScriptQuad gPackInfoMeshVertices;
extern ScriptUV gDuelEffectSubMeshTexCoords0[4];
extern ScriptUV gDuelEffectSubMeshTexCoords1[4];
extern ScriptUV gDuelEffectSubMeshTexCoords2[4];
extern ScriptUV gDuelEffectsMesh0TexCoords[4];
extern ScriptUV gDuelEffectsMesh14TexCoords[12];
extern ScriptUV gDuelEffectsMesh1TexCoords[4];
extern ScriptUV gDuelEffectsMesh2TexCoords[4];
extern ScriptUV gDuelEffectsMesh3TexCoords[4];
extern ScriptUV gDuelEffectsMesh8TexCoords[12];
extern ScriptUV gEffectNumberQuadTexCoords[4];
extern ScriptUV gPackInfoMeshTexCoords[4];
extern ScriptUV gPackMeshTexCoords0[4];
extern ScriptUV gStaffRollPairGameTexCoords[4];
extern ScriptVertex gDuelEffectSubMeshVertices0[4];
extern ScriptVertex gDuelEffectSubMeshVertices1[4];
extern ScriptVertex gDuelEffectsMesh0Vertices[4];
extern ScriptVertex gDuelEffectsMesh10Vertices[40];
extern ScriptVertex gDuelEffectsMesh14Vertices[12];
extern ScriptVertex gDuelEffectsMesh15Vertices[12];
extern ScriptVertex gDuelEffectsMesh16Vertices[12];
extern ScriptVertex gDuelEffectsMesh1Vertices[4];
extern ScriptVertex gDuelEffectsMesh2Vertices[4];
extern ScriptVertex gDuelEffectsMesh3Vertices[4];
extern ScriptVertex gDuelEffectsMesh4Vertices[4];
extern ScriptVertex gDuelEffectsMesh6Vertices[4];
extern ScriptVertex gDuelEffectsMesh7Vertices[4];
extern ScriptVertex gEffectNumberQuadVertices0[4];
extern ScriptVertex gEffectNumberQuadVertices1[4];
extern ScriptVertex gPackMeshVertices0[4];
extern ScriptVertex gPackMeshVertices1[4];
extern ScriptVertex gStaffRollPairGameCursorVertices[4];
extern ScriptVertex gStaffRollPairGamePictureVertices[4];

#endif
