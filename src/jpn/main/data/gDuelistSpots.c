#include "../../game/duelist_spots.h"

extern char data_020c5950[], data_020c5960[], data_020c5970[], data_020c5978[];
extern char data_020c5980[], data_020c5988[], data_020c5990[], data_020c5998[];
extern char data_020c59a0[], data_020c59a8[], data_020c59b8[], data_020c59c8[];
extern char data_020c5a50[], data_020c5a5c[], data_020c5a74[], data_020c5a98[];

DuelistSpots gDuelistSpots = {
    { 10, 6, 45, 1 },
    {
        &data_020c5998, &data_020c59b8, &data_020c5950, &data_020c5988,
        &data_020c59a8, &data_020c5a98, &data_020c5a5c, &data_020c5a50,
        &data_020c5a74, &data_020c5978, &data_020c5990, &data_020c5960,
        &data_020c5980, &data_020c59c8, &data_020c59a0, &data_020c5970,
    }
};
