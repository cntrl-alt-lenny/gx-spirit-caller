#include "../game/script_objects.h"

struct GraphicsFile;
extern u16 *GraphicsFile_GetPalette(struct GraphicsFile *file);
extern int String_Find(const char *text, const char *pattern);
extern void *Card_LoadSmallPicture(int id);
extern char gScriptCardPictureDir[];

typedef struct {
    char pad[12];
    void *data;
} Palette;

int Script_SetSpritePaletteTransition(ScriptSprite *sprite, int amount, int duration) {
    Palette *pal;
    ScriptLoadCancel cancel;

    sprite->paletteFading = 0;
    if (duration < 0) {
        if (sprite->paletteBuffer != 0) {
            Memory_FreeBlock(sprite->paletteBuffer);
            sprite->paletteBuffer = 0;
        }
    } else {
        if (sprite->paletteBuffer == 0) {
            int size;
            void *handle;

            if (sprite->isStill) {
                size = (sprite->still.data.colourMode == 1 ? 0x100 : 0x10) * 2;
                sprite->paletteBuffer = Memory_AllocForGroup(size, 4, 0);
                Fill32(0, sprite->paletteBuffer, size);
                if (String_Find(sprite->still.data.file, gScriptCardPictureDir) >= 0) {
                    handle = Card_LoadSmallPicture((sprite->still.data.file[11] - '0') + ((sprite->still.data.file[10] - '0') *
                        10 + ((sprite->still.data.file[8] - '0') * 1000 + (sprite->still.data.file[9] - '0') * 100)));
                } else {
                    handle = File_Load(sprite->still.data.file, 4, 0);
                }
                {
                    void *dst = sprite->paletteBuffer;
                    void *src = GraphicsFile_GetPalette(handle);

                    Copy32(src, dst, size);
                }
                Memory_FreeBlock(handle);
            } else {
                size = (sprite->animated.data.colourMode == 1 ? 0x100 : 0x10) * 2;
                sprite->paletteBuffer = Memory_AllocForGroup(size, 4, 0);
                Fill32(0, sprite->paletteBuffer, size);
                handle = SpriteFile_LoadPalette((void **)&pal, sprite->animated.data.nclr);
                Copy32(pal->data, sprite->paletteBuffer, size);
                Memory_FreeBlock(handle);
            }
        }
        sprite->fadeAmount = amount;
        sprite->fadeDuration = duration;
        sprite->fadeStep = 0;
        sprite->paletteFading = (unsigned short)(duration != 0);
        if (duration == 0 && sprite->paletteBuffer != 0) {
            cancel.match = 0;
            cancel.owner = sprite;
            cancel.parts = CANCEL_PALETTE;
            LoadQueue_CancelParts(&cancel);
            sprite->fadeDuration = 2;
            sprite->fadeStep = 1;
            Script_StepSpritePalette(sprite);
            sprite->fadeDuration = 0;
            sprite->fadeStep = 0;
        }
    }
    return 1;
}
