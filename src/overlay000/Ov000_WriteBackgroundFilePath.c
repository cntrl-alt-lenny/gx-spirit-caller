/* Writes the path of a picture. It is the first file that there is of these: number and part of the
 * day; number; number, variant and part of the day; number and variant. Otherwise it is picture 1.
 * With `effect` it is the picture behind. `kind` 1 starts at the fourth format; the file that it
 * finds is loaded, but nothing uses it. */
#include <nitro/os_format.h>
#include <runtime/string.h>

#include "game/ov000_story.h"

void Ov000_WriteBackgroundFilePath(int variant, int picture, int partOfDay, int effect, char *path,
    int kind) {
    BackgroundFormats formats = gOv000_BackgroundFormats;
    SpecialBackgroundFormats special = gOv000_SpecialBackgroundFormats;
    int first = kind * 3;

    switch (effect) {
    case EFFECT_SCROLLING:
    case EFFECT_SCROLLING_SWINGING:
    case EFFECT_TURNING:
        strcpy(path, special.formats[effect]);
        break;
    case EFFECT_4:
    case EFFECT_SWINGING:
        OS_SPrintf(path, special.formats[effect], picture, partOfDay);
        break;
    default:
        Ov000_AdjustBackground(&variant, &picture, &partOfDay);
        if (variant == BLACK_VARIANT) {
            OS_SPrintf(path, gOv000_BlackBackground);
            break;
        }
        OS_SPrintf(path, formats.formats[first + (picture > 99)], picture, partOfDay + 10);
        if (File_Exists(path)) {
            break;
        }
        OS_SPrintf(path, formats.formats[first + 2 + (picture > 99)], picture, partOfDay + 10);
        if (File_Exists(path)) {
            break;
        }
        OS_SPrintf(path, formats.formats[first + 4 + (picture > 99)], picture, variant,
            partOfDay + 10);
        if (File_Exists(path)) {
            break;
        }
        OS_SPrintf(path, formats.formats[first + 6 + (picture > 99)], picture, variant);
        break;
    }
    if (!File_Exists(path)) {
        OS_SPrintf(path, formats.formats[first], 1, 10);
    }
}
