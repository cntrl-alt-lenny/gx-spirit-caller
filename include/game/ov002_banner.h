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

void Ov002_AnimateOpeningBanner(Ov002Banner *banner);
void Ov002_AnimateRoundBanner(Ov002Banner *banner);
void Ov002_DrawDuelBanner(Ov002Banner *banner);
void Ov002_InitDuelBanners(Ov002Banner *banner);
int Ov002_IsDuelBannerActive(Ov002Banner *banner);
void Ov002_StartDuelBannerMode(Ov002Banner *banner, unsigned int mode, int index);
void Ov002_StartNextTurnBanner(Ov002Banner *banner);
void Ov002_StartOpeningBanner(void);
void Ov002_StartPhaseBanner(Ov002Banner *banner);
void Ov002_StartRoundBanner(Ov002Banner *banner);
void Ov002_UpdateDuelBanner(Ov002Banner *banner);
void Ov002_UpdateDuelNotice(Ov002Banner *banner);
void Ov002_UpdateNextTurnBanner(Ov002Banner *banner);
void Ov002_UpdatePhaseBanner(Ov002Banner *banner);

#endif /* GAME_OV002_BANNER_H_ */
