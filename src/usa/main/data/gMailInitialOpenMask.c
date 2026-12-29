#include "../../game/mail_tables.h"
#include "../../game/ov019_core.h"

const unsigned int gMailInitialOpenMask[4] = { 0x0e7fff7e, 0xdf82100f, 0x03c39fff, 0x02ffe084 };

const SpecialMailTable gSpecialMailIds = {
    {
        109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 121,
    },
};

const SpecialMailTable gSpecialMailDuelists = {
    {
        24, 24, 24, DUELIST_JADEN, 31, 31, 24, 24, 30, DUELIST_JADEN, 0, 4,
    },
};

const MailTable gPersonMailIds = {
    {
        0, 1, 2, 3, 4, 5, 6, 0, 8, 9, 0, 0,
        10, 11, 12, 13, 0, 14, 0, 15, 0, 0, 0, 0,
        0, 25, 0, 26, 27, 0, 0, 0, 0, 0, 0, 0,
        0, 32, 33, 0, 0, 34, 0, 0, 0, 35, 0, 0,
        0, 0, 0, 0, 0, 0, 44, 0, 0, 0, 0, 49,
        16, 17, 18, 19, 20, 21, 22, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0,
    },
};

const MailTable gMailThirtyDuelsIds = {
    {
        0, 55, 56, 57, 58, 59, 60, 0, 62, 63, 0, 0,
        64, 65, 66, 67, 0, 68, 0, 69, 0, 0, 0, 0,
        0, 79, 0, 80, 81, 0, 0, 0, 0, 0, 0, 0,
        0, 86, 87, 0, 0, 88, 0, 0, 0, 89, 0, 0,
        0, 0, 0, 0, 0, 0, 98, 0, 0, 0, 0, 103,
        70, 71, 72, 73, 74, 75, 76, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0,
    },
};
