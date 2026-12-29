#include "../../game/model_matrices.h"
#include "../../game/ov004_core.h"

const Vec3 gOv004_OldGameCardBaseScale = { 40960, -40960, 40960 };
const Vec3 gOv004_TradeCardBaseScale = { 40960, -40960, 40960 };
const Vec3 gOv004_NewCardBaseScale = { 40960, -40960, 40960 };
const Vec3 gOv004_TradeCardBasePosition = { 526336, 393216, 0 };

const CursorFlips gOv004_TradeCursorFlips = {
    { 0, 0x10000000, ATTR01_FLIP_Y, 0x10000000 | ATTR01_FLIP_Y },
};
const FriendCodeTable gOv004_FriendCodeDigits = {
    {
        100000000000ULL, 10000000000ULL, 1000000000, 100000000, 10000000, 1000000,
        100000, 10000, 1000, 100, 10, 1,
    },
    128,
};
