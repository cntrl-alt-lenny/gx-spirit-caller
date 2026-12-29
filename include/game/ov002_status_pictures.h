/* Pictures loaded into duel status sprite tiles. */
#ifndef GAME_OV002_STATUS_PICTURES_H_
#define GAME_OV002_STATUS_PICTURES_H_

typedef struct {
    const char *path;
    int offset;
} Ov002DuelPicture;

extern const Ov002DuelPicture gOv002_DuelStatusPictures[11];

#endif
