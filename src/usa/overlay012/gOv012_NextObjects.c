#include "../game/ov012_core.h"

/* The object where the cross keys go: up, down, right, left, for each object from the door on. */
const NextObjects gOv012_NextObjects = {
    {
        { OBJECT_CHEST, OBJECT_DISK, OBJECT_BED, OBJECT_CHEST },            /* door */
        { OBJECT_CHEST, OBJECT_CHEST, OBJECT_DOOR, OBJECT_PDA },            /* disk */
        { OBJECT_DISK, OBJECT_DISK, OBJECT_DOOR, OBJECT_BED },              /* chest */
        { OBJECT_COMPUTER, OBJECT_COMPUTER, OBJECT_CHEST, OBJECT_DOOR },    /* bed */
        { OBJECT_BED, OBJECT_BED, OBJECT_DISK, OBJECT_COMPUTER },           /* PDA */
        { OBJECT_BED, OBJECT_BED, OBJECT_PDA, OBJECT_DOOR },                /* computer */
    },
};
