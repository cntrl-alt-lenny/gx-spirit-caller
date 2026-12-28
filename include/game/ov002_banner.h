#ifndef GAME_OV002_BANNER_H_
#define GAME_OV002_BANNER_H_

enum {
    BANNER_NONE, BANNER_ROUND, BANNER_OPENING, BANNER_PHASE, BANNER_NEXT_TURN,
    BANNER_PICTURE, BANNER_SURRENDER, BANNER_TIME_0, BANNER_TIME_1, BANNER_TIME_2,
    BANNER_LEVEL_UP
};

typedef struct Ov002Banner {
    int mode, index;
    int step;                    /* frame number for picture and level up */
    int timer;
} Ov002Banner;

typedef struct {
    void *task;
    int unk4, unk8, offset;
    short unk10, unk12;
    unsigned short bg : 4, enable : 1, unused : 11;
    unsigned short unk16;
    unsigned int low : 14, bank : 3, high : 15;
    unsigned int a : 8, b : 8;
    char pad20[8];
} Ov002BannerLoad;

#endif /* GAME_OV002_BANNER_H_ */
