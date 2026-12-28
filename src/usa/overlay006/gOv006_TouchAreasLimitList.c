#include "../game/ov006_tables.h"

TouchArea gOv006_TouchAreasLimitList[9] = {
    { { 231, 167, 254, 190 }, BUTTON_BACK },
    { {   0,   1,  28,  28 }, BUTTON_VIEW },
    { {  31,   1,  51,  28 }, BUTTON_SORT },
    { {  53,   1,  71,  28 }, BUTTON_JUMP },
    { { 227,   0, 255,  14 }, BUTTON_MORE_TEXT },
    { {  11, 167,  68, 191 }, BUTTON_FIRST_LIST },
    { {  73, 167, 118, 191 }, BUTTON_FIRST_LIST + 1 },
    { { 123, 167, 168, 191 }, BUTTON_FIRST_LIST + 2 },
    { { 173, 167, 218, 191 }, BUTTON_LAST_LIST },
};
