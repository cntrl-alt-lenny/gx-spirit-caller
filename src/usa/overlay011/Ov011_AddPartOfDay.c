/* The field of a duel on the map, by where the player is and by the time of the day. The numbers
 * are those of the fields in main; which field each one is, is not known here. */
#include "../game/ov011_core.h"

/* By the number that a place has in main, from PLACE_NUMBER + 1 on. The two after the places of the
 * map are for the ships; what the last two are for is not known. */
const u8 gOv011_PlaceFields[] = {
    0x00, 0x0c, 0x03, 0x1c, 0x16, 0x09, 0x0f, 0x2b, 0x2c, 0x1f, 0x22, 0x12, 0x13,
    0x16, 0x2d,
    0, 0, 0, 0, 0, 0, 0, 0, 0x7d, 0x7e, 0, 0, 0,
};

const u8 gOv011_SpotFields[AREAS][AREA_FIELDS] = {
    { 0x13, 0x13, 0x13, 0x13 },
    { 0x13, 0x13, 0x16, 0x16, 0x13, 0x06, 0x06 },
    { 0x13, 0x19, 0x16, 0x16, 0x16, 0x19, 0x16, 0x13, 0x13, 0x13 },
    { 0x13, 0x16, 0x13, 0x28 },
    { 0x13, 0x16, 0x25 },
};

/* Most fields come in three: for the day, the evening and the night. */
int Ov011_AddPartOfDay(int field, int time) {
    switch (field) {
    case 0x12:
    case 0x2b:
    case 0x2c:
    case 0x2d:
    case 0x2e:
    case 0x2f:
    case 0x30:
    case 0x35:
    case 0x3a:
    case 0x3b:
    case 0x3c:
    case 0x3d:
    case 0x3e:
    case 0x3f:
    case 0x40:
        return field;
    }
    return Time_GetPartOfDay(time) + field;
}

int Ov011_GetSpotField(int area, int spot, int time) {
    return Ov011_AddPartOfDay(gOv011_SpotFields[area - 1][spot - 1], time);
}

/* number: PLACE_ + PLACE_NUMBER */
int Ov011_GetPlaceField(int number, int time) {
    if (SysWork_CheckSecondShip() != 0 && number == PLACE_LIGHT_HOUSE + PLACE_NUMBER) {
        return FIELD_LIGHT_HOUSE;
    }
    return Ov011_AddPartOfDay(gOv011_PlaceFields[number - (PLACE_NUMBER + 1)], time);
}
