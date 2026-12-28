#ifndef GAME_CARD_TEXT_H_
#define GAME_CARD_TEXT_H_

#include "text.h"

enum { PAGE_IDLE, PAGE_WAIT, PAGE_PREPARE, PAGE_DRAW };
enum { CARD_SHOW_ALL, CARD_NAME_ONLY, CARD_HIDE_DESCRIPTION };

typedef struct CardTextState {
    int visible, id;
    int nameWidth, availableWidth, scroll;   /* pixels */
    int phase, hasMore;
    int attribute, icon;
    int hasCard, mode, redraw;
    TextState description;                  /* 0x30, also addressed as gCardTextTextState */
    int frame;
    int background, foreground;
} CardTextState;                            /* 0x70 bytes */
extern CardTextState gCardText;

extern u16 *Layer_GetMap(int layer);
extern void *Layer_GetTiles(int layer);
extern int Layer_IsOnSubEngine(int layer);
extern int Layer_GetPlaneBit(int layer);
extern int Link_GetKind(void);
extern void CardText_StartPage(int nextPage);
extern int Card_IsMonster(int id);
/* Show or clear the animated page marker. */
extern void CardText_DrawPageIndicator(int enabled);

#endif /* GAME_CARD_TEXT_H_ */
