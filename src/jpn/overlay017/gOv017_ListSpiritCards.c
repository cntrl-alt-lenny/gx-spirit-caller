#include "../game/ov017_core.h"

/* The cards of the 16 spirits: 0 is no spirit. gOv017_StatusSpiritCards is the same. */
const u32 gOv017_ListSpiritCards[SPIRITS + 1] = {
    0,
    0x0fce,     /* Dragon Piper */
    0x0fd3,     /* Oscillo Hero #2 */
    0x11b2,     /* Star Boy */
    0x11c2,     /* Skelengel */
    0x11c3,     /* Hane-Hane */
    0x1649,     /* Acrobat Monkey */
    CARD_WHITE_MAGICIAN_PIKERU,
    0x190b,     /* Soitsu */
    CARD_JERRY_BEANS_MAN,
    0x191c,     /* Batteryman C */
    0x191d,     /* Ebon Magician Curran */
    0x19bd,     /* Adhesive Explosive */
    0x19cc,     /* Beelze Frog */
    0x1a2f,     /* Batteryman D */
    0x1a8f,     /* Babycerasaurus */
    0x1ae0,     /* Blast Asmodian */
};
