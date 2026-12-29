#include "../../game/digest_tables.h"

/* The final callback lies beyond the template. The next word is gRtcDaysBeforeMonth[0]. */
DigestTemplate gDgtHash2HmacTemplate[1] = {
    { 20, 64, 0, 0, 0, 0 },
};
