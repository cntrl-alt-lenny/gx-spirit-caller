#ifndef GAME_TIME_FORMATS_H_
#define GAME_TIME_FORMATS_H_

typedef struct {
    unsigned int unk00, unk04, unk08;
    unsigned short *weights;
} CharacterOrder;

typedef struct {
    char *amPm, *dateTime, *time, *date, *time24, *weekdays, *months, *unk1C;
} TimeFormats;

extern CharacterOrder gAsciiCharacterOrder;
extern TimeFormats gTimeFormats;

#endif
