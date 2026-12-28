#include "../game/ov002_list_view.h"

extern void Touch_GetPoint(int *out_a, int *out_b);
extern void Touch_GetStartPoint(int *out_a, int *out_b);
extern unsigned int Touch_IsPressed(void);
extern unsigned int Touch_IsHeld(void);
extern void Ov002_SetSliderPosition(Ov002Slider *slider, int offset);
extern int Ov002_HitTestSlider(Ov002Slider *slider, int x, int y);

static inline int position(Ov002Slider *slider) {
    if (slider->dragPart == SLIDER_THUMB) {
        return slider->thumbOffset;
    }
    return ((slider->trackLength - slider->thumbSize) * (slider->top - slider->min) + (slider->max -
            slider->min) / 2) / (slider->max - slider->min);
}

int Ov002_HandleSliderTouch(Ov002Slider *slider) {
    int x, y;

    if (slider->shown == 0) {
        return 0;
    }
    Touch_GetStartPoint(&x, &y);
    if (Ov002_HitTestSlider(slider, x, y) == 0) {
        return 0;
    }
    Touch_GetPoint(&x, &y);
    slider->hit = Ov002_HitTestSlider(slider, x, y);
    if (slider->hit == SLIDER_THUMB) {
        slider->thumbOffset = position(slider);
    }
    x -= slider->x;
    y -= slider->y;
    if (slider->horizontal) {
        int t = x;
        x = y;
        y = t;
    }
    slider->pressed = 0;
    if (Touch_IsHeld()) {
        if (slider->dragPart == SLIDER_THUMB) {
            slider->hit = SLIDER_THUMB;
            y -= slider->border + slider->grabOffset;
            Ov002_SetSliderPosition(slider, y);
        } else {
            if (slider->hit != 0 && Touch_IsPressed()) {
                slider->dragPart = slider->hit;
                slider->repeatTicks = 0;
                if (slider->hit == SLIDER_THUMB) {
                    slider->grabOffset = y - (slider->border + position(slider));
                }
            }
            if (slider->dragPart == slider->hit) {
                if ((slider->repeatTicks & 15) == 0) {
                    switch (slider->hit) {
                    case SLIDER_NEXT:
                        if (slider->shown) {
                            slider->top += slider->top < slider->max;
                        }
                        break;
                    case SLIDER_BACK:
                        if (slider->shown) {
                            slider->top -= slider->top > slider->min;
                        }
                        break;
                    case SLIDER_PAGE_NEXT:
                        if (slider->shown) {
                            int nextTop = slider->top + slider->pageSize;
                            slider->top = nextTop < slider->max ? nextTop : slider->max;
                        }
                        break;
                    case SLIDER_PAGE_BACK:
                        if (slider->shown) {
                            int nextTop = slider->top - slider->pageSize;
                            slider->top = nextTop > slider->min ? nextTop : slider->min;
                        }
                        break;
                    }
                }
                slider->pressed = slider->hit;
                if (slider->repeatTicks < 16) {
                    slider->repeatTicks++;
                } else {
                    slider->repeatTicks = 14;
                }
            }
        }
    } else {
        slider->dragPart = SLIDER_NONE;
        slider->thumbOffset = 0;
        slider->grabOffset = -1;
    }
    return 1;
}
