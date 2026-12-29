#include "game/sound_commands.h"
#include "game/library_objects.h"

/* The fake-match baseline knows the volatile local by this type name and by its own, tmp. */
typedef SndInstCursor Obj02096040;

/* Sets the cursor to the first instrument. The bank is not used. */
void Snd_ResetInstrumentCursor(SndInstCursor *cursor, SndBank *bank) {
    /* written but never read, as in the original */
    volatile Obj02096040 tmp;

    tmp.instNo = 0;
    tmp.subNo = 0;
    cursor->instNo = 0;
    cursor->subNo = 0;
}
