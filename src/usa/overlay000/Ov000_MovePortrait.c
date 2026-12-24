/* Sends a portrait to another place; it is there after `frames` frames. */
#include "../game/ov000_story.h"

void Ov000_MovePortrait(Portrait *portrait, int x, int y, int frames) {
    portrait->moveLength = (u8)frames;
    portrait->moveTime = 0;
    portrait->deltaX = x - portrait->x;
    portrait->deltaY = y - portrait->y;
    portrait->startX = portrait->x;
    portrait->startY = portrait->y;
}
