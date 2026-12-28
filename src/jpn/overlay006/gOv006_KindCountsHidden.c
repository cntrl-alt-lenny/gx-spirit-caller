#include "../game/ov006_tables.h"

/* In the order of KIND_...: a fusion monster is never in the deck, and only that in LIST_FUSION. */
short gOv006_KindCountsHidden[LISTS][KINDS] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },   /* LIST_TRUNK */
    { 0, 0, 0, 1, 0, 0, 0, 0, 0 },   /* LIST_DECK */
    { 0, 0, 0, 1, 0, 0, 0, 0, 0 },   /* LIST_SIDE */
    { 1, 1, 1, 0, 1, 1, 0, 0, 0 },   /* LIST_FUSION */
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },   /* LIST_RELATED */
};
