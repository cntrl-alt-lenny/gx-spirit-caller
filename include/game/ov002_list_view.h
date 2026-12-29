#ifndef GAME_OV002_LIST_VIEW_H_
#define GAME_OV002_LIST_VIEW_H_

#include "ov002_dialog.h"

enum {
    SORT_LIST_ORDER, SORT_NAME, SORT_ATTACK, SORT_DEFENCE, SORT_LEVEL,
    SORT_FRAME, SORT_ATTRIBUTE, SORT_TYPE, SORT_COUNT
};

enum { SLIDER_PAGE_BACK = -2, SLIDER_BACK, SLIDER_NONE, SLIDER_NEXT,
       SLIDER_PAGE_NEXT, SLIDER_THUMB };

void Ov002_CopyListGlyphTiles(unsigned char *dst, int x, int width, unsigned char *src);
void Ov002_HandleCardListKeys(Ov002Dialog *dialog);
void Ov002_HandleCardListTouch(Ov002Dialog *dialog);
int Ov002_HandleSliderTouch(Ov002Slider *slider);
int Ov002_HitTestSlider(Ov002Slider *slider, int x, int y);
void Ov002_MergeSortCardList(Ov002ListView *list, int lo, int hi);
void Ov002_OpenCardListDialog(Ov002Dialog *dialog, int kind);
void Ov002_SetSliderPosition(Ov002Slider *slider, int offset);
void Ov002_SortCardList(Ov002Dialog *dialog, int mode);

#endif /* GAME_OV002_LIST_VIEW_H_ */
