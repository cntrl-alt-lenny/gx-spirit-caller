#ifndef GAME_ANGLE_TABLES_H_
#define GAME_ANGLE_TABLES_H_

extern const short gAtanTable[130];
/* One turn is 4096 pairs. Interior labels divide it into five spans. */
typedef struct {
    short sine, cosine;  /* 4096 represents one */
} SinCosPair;

/* Indexing the base by halfword keeps the two loads in the rotation functions. */
extern const short gSinCosTable[];
extern const SinCosPair gSinCosTable_From192[832];
extern const SinCosPair gSinCosTable_QuarterTurn[1476];
extern const SinCosPair gSinCosTable_From2500[572];
extern const SinCosPair gSinCosTable_Deg270[1024];

#endif
