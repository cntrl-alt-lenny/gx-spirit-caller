/* gShopInfoBackgroundScript (40 bytes, 4-aligned): per-screen resource manifest --
 * tag 0xf1000000, 4x {void *ptr; unsigned int kind;} entries, terminator
 * 0xf0000000. Same family as src/main/gRecipeFrameScript.c / gMonsterViewScript.c;
 * local per-file typedef mirrors that precedent. Kind sequence (1,2,6,6)
 * is identical to sibling gKeypadSceneScript.c -- parallel manifests for
 * structurally similar screens, different resource pointers.
 * Consumer: src/overlay008/Ov008_InitInfo.c:
 *     gOv008_InfoPointer->background = Script_Open(gShopInfoBackgroundScript);
 * Cross-module reloc: config/eur/arm9/overlays/ov008/relocs.txt:918
 *   `from:0x021b2198 kind:load to:0x020f85d0 module:main`.
 * Entry pointers all confirmed real relocs (config/eur/arm9/relocs.txt:
 *   25719-25722): from:0x020f85d4->to:0x020f85f8, 0x020f85dc->0x020f8644,
 *   0x020f85e4->0x020f86ac, 0x020f85ec->0x020f86dc. All 4 targets are
 *   still default `kind:data(any)` placeholders, referenced here by name.
 * Not const: inside main's .data span (delinks.txt line 4). 4-aligned.
 */
extern char gShopInfoBackgroundCameraCommands;
extern char gShopInfoBackgroundLightSetCommands;
extern char gShopInfoBackgroundEffect0Commands;
extern char gShopInfoBackgroundEffect1Commands;

typedef struct {
    void *ptr;
    unsigned int kind;
} SubEntry020f85d0;

struct {
    unsigned int tag;
    SubEntry020f85d0 entries[4];
    unsigned int terminator;
} gShopInfoBackgroundScript = {
    .tag = 0xf1000000,
    .entries = {
        { &gShopInfoBackgroundCameraCommands, 1 },
        { &gShopInfoBackgroundLightSetCommands, 2 },
        { &gShopInfoBackgroundEffect0Commands, 6 },
        { &gShopInfoBackgroundEffect1Commands, 6 },
    },
    .terminator = 0xf0000000,
};
