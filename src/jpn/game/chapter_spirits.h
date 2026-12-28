#ifndef GAME_CHAPTER_SPIRITS_H_
#define GAME_CHAPTER_SPIRITS_H_

typedef struct {
    unsigned char spirits[3];
} SpiritChoices;

typedef struct {
    SpiritChoices choices;
    unsigned char unexplained;
} ChapterSpirits;
extern const ChapterSpirits gStoryChapter7Spirits;

#endif
