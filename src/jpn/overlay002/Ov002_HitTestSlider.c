#include "../game/ov002_list_view.h"

int Ov002_HitTestSlider(Ov002Slider *slider, int x, int y) {
    int result;
    int pos;
    int span;
    int border;

    x -= slider->x;
    y -= slider->y;
    if (slider->horizontal) {
        int t = x;
        x = y;
        y = t;
    }
    result = SLIDER_NONE;
    if (x >= 0) {
        if (x < slider->width) {
            if (y >= 0) {
                border = slider->border;
                span = slider->trackLength;
                if (y < span + border * 2) {
                    if (slider->dragPart == SLIDER_THUMB) {
                        pos = slider->thumbOffset;
                    } else {
                        pos = ((span - slider->thumbSize) * (slider->top - slider->min) +
                                (slider->max - slider->min) / 2) / (slider->max - slider->min);
                    }
                    if (y < border) {
                        result = SLIDER_BACK;
                    } else if (y >= span + border) {
                        result = SLIDER_NEXT;
                    } else if (y < border + pos) {
                        result = SLIDER_PAGE_BACK;
                    } else if (y >= border + pos + slider->thumbSize) {
                        result = SLIDER_PAGE_NEXT;
                    } else {
                        result = SLIDER_THUMB;
                    }
                }
            }
        }
    }
    return result;
}
