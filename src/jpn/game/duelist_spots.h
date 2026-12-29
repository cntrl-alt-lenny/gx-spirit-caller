#ifndef GAME_DUELIST_SPOTS_H_
#define GAME_DUELIST_SPOTS_H_

typedef struct {
    unsigned int chapter : 8;
    unsigned int part : 4;
    unsigned int duelist : 8;
    unsigned int spot : 4;
    unsigned int : 8;
} DuelistSpot;

typedef struct {
    DuelistSpot entry;
    const char *timeLabels[16];  /* noon, after school, evening, night */
} DuelistSpots;
extern DuelistSpots gDuelistSpots;

#endif
