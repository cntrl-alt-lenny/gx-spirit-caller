#include "game/duelist_spots.h"

extern char data_020c5a30[], data_020c5a40[], data_020c5a50[], data_020c5a58[];
extern char data_020c5a60[], data_020c5a68[], data_020c5a70[], data_020c5a78[];
extern char data_020c5a80[], data_020c5a88[], data_020c5a98[], data_020c5aa8[];
extern char data_020c5b30[], data_020c5b3c[], data_020c5b54[], data_020c5b78[];

DuelistSpots gDuelistSpots = {
    { 10, 6, 45, 1 },
    {
        &data_020c5a78, &data_020c5a98, &data_020c5a30, &data_020c5a68,
        &data_020c5a88, &data_020c5b78, &data_020c5b3c, &data_020c5b30,
        &data_020c5b54, &data_020c5a58, &data_020c5a70, &data_020c5a40,
        &data_020c5a60, &data_020c5aa8, &data_020c5a80, &data_020c5a50,
    }
};
