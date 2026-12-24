#include "game/ov006_core.h"

extern const u16 gOv006_WideDigits[], gOv006_Letters[], gOv006_PlainLetters[];
extern const s8 gOv006_LetterSections[];

const u16 *gOv006_LetterTables[4] = {
    gOv006_WideDigits,
    gOv006_Letters,
    gOv006_PlainLetters,
    (const u16 *)gOv006_LetterSections,
};
