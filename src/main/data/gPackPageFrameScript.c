/* gPackPageFrameScript (48 bytes, 4-aligned): per-screen resource manifest --
 * tag 0xf1000000, 5x {void *ptr; unsigned int kind;} entries, terminator
 * 0xf0000000. Same family as src/main/gRecipeFrameScript.c / gMonsterViewScript.c;
 * local per-file typedef mirrors that precedent.
 * Consumer: src/overlay006/Ov006_OpenPackPage.c:13,15,61
 * (already-matched C):
 *     extern char gPackPageFrameScript[];
 *     extern int Script_Open(void *);
 *     obj->f_4 = Script_Open(gPackPageFrameScript);
 * Cross-module reloc: config/eur/arm9/overlays/ov006/relocs.txt:2839
 *   `from:0x021c53b4 kind:load to:0x020fdb90 module:main`.
 * Entry pointers all confirmed real relocs (config/eur/arm9/relocs.txt:
 *   27042-27046): from:0x020fdb94->to:0x020fdbc0, 0x020fdb9c->0x020fdc0c,
 *   0x020fdba4->0x020fdc74, 0x020fdbac->0x020fdca4, 0x020fdbb4->0x020fdcc0.
 *   All 5 targets are still default `kind:data(any)` placeholders,
 *   referenced here by name.
 * Not const: inside main's .data span (delinks.txt line 4). 4-aligned.
 */
extern char gPackPageFrameCameraCommands;
extern char gPackPageFrameLightSetCommands;
extern char gPackPageFrameEffectCommands0;
extern char gPackPageFrameEffectCommands1;
extern char gPackPageFrameModelCommands;

typedef struct {
    void *ptr;
    unsigned int kind;
} SubEntry020fdb90;

struct {
    unsigned int tag;
    SubEntry020fdb90 entries[5];
    unsigned int terminator;
} gPackPageFrameScript = {
    .tag = 0xf1000000,
    .entries = {
        { &gPackPageFrameCameraCommands, 1 },
        { &gPackPageFrameLightSetCommands, 2 },
        { &gPackPageFrameEffectCommands0, 6 },
        { &gPackPageFrameEffectCommands1, 6 },
        { &gPackPageFrameModelCommands, 3 },
    },
    .terminator = 0xf0000000,
};
