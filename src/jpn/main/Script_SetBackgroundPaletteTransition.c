#include "../game/script_objects.h"

struct GraphicsFile;
extern u16 *GraphicsFile_GetPalette(struct GraphicsFile *file);
extern int Script_StepBackgroundPalette(ScriptBackground *background);

/* Negative duration releases saved colours. Zero applies full brightness adjustment once
 * if a palette is available or can be made. Otherwise only the settings are saved. */
int Script_SetBackgroundPaletteTransition(ScriptBackground *background, int amount, int duration) {
    background->paletteFading = 0;
    if (duration < 0) {
        if (background->paletteBuffer != 0) {
            Memory_FreeBlock(background->paletteBuffer);
            background->paletteBuffer = 0;
        }
    } else {
        if (background->paletteBuffer == 0 && background->hasData) {
            int size = (background->data.colourMode == 1 ? 0x100 : 0x10) * 2;
            void *handle;
            void *dest;
            void *source;

            background->paletteBuffer = Memory_AllocForGroup(size, 4, 0);
            Fill32(0, background->paletteBuffer, size);
            handle = File_Load(background->data.file, 4, 0);
            dest = background->paletteBuffer;
            source = GraphicsFile_GetPalette(handle);
            Copy32(source, dest, size);
            Memory_FreeBlock(handle);
        }
        background->fadeAmount = amount;
        background->fadeDuration = duration;
        background->fadeStep = 0;
        background->paletteFading = (unsigned short)(duration != 0);
        if (duration == 0 && background->paletteBuffer != 0) {
            ScriptLoadCancel request;

            request.match = 0;
            request.owner = background;
            request.parts = CANCEL_PALETTE;
            LoadQueue_CancelParts(&request);
            background->fadeDuration = 2;
            background->fadeStep = 1;
            Script_StepBackgroundPalette(background);
            background->fadeDuration = 0;
            background->fadeStep = 0;
        }
    }
    return 1;
}
