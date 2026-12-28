/* gRecipeFrameScript -- tag + 5-entry (ptr,kind) table + terminator (48 bytes).
 *
 * Consumed by Script_Open.s (scans for the leading 0xf1000000 tag
 * word) which hands off to Script_CreateObjects.s, the real structural
 * consumer: a computed-stride (+8/iteration) walk over 5 (ptr,kind)
 * pairs, terminated by a runtime sentinel-word check (`cmp r0,#0xf0`),
 * not a fixed trip count. `kind` (0-6) dispatches through a 7-entry
 * jump table to one of 7 distinct handler functions. Confirmed via 3
 * independent facts: the sentinel scan naturally stops at exactly 48
 * bytes with zero slack; one embedded pointer (entries[1].ptr) is
 * itself the address of the very next symbol, data_020fb5f0; and every
 * `ptr` value resolves to a real, already-known symbol in
 * config/eur/arm9/symbols.txt. Not `const`: the original lives in
 * `.data`, not `.rodata` (verified via delinks.txt).
 */

extern char gRecipeFrameMainBlendScript;
extern char data_020fb5f0;
extern char gRecipeFrameFirstBackgroundScript;
extern char data_020fb73c;
extern char gRecipeFrameSpriteScript;

typedef struct {
    void *ptr;
    unsigned int kind;
} SubEntry020fb5c0;

struct {
    unsigned int tag;
    SubEntry020fb5c0 entries[5];
    unsigned int terminator;
} gRecipeFrameScript = {
    .tag = 0xf1000000,
    .entries = {
        { &gRecipeFrameMainBlendScript, 6 },
        { &data_020fb5f0, 6 },
        { &gRecipeFrameFirstBackgroundScript, 4 },
        { &data_020fb73c, 4 },
        { &gRecipeFrameSpriteScript, 5 },
    },
    .terminator = 0xf0000000,
};
