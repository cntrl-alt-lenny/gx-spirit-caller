#include "../game/ov002_list_view.h"

void Ov002_SetSliderPosition(Ov002Slider *slider, int offset) {
    int span;
    int base;

    if (offset <= 0) {
        slider->thumbOffset = 0;
        slider->top = slider->min;
        return;
    }
    span = slider->trackLength - slider->thumbSize;
    if (offset >= span) {
        slider->thumbOffset = span;
        slider->top = slider->max;
        return;
    }
    slider->thumbOffset = offset;
    base = slider->min;
    slider->top = base + (offset * (slider->max - base) + (slider->trackLength -
            slider->thumbSize) / 2) / (slider->trackLength - slider->thumbSize);
}
