#include "../game/ov000_story.h"

int Ov000_IsPortraitMoving(Portrait *portrait) {
    return portrait->moveTime != portrait->moveLength;
}
