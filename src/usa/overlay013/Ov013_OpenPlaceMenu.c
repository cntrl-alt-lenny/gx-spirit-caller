#include "../game/ov013_core.h"

/* Opens the menu "Where will you go?" with the open places of a page. If there are more, or this is
 * not the first page, the last choice is "Go to a different location". */
void Ov013_OpenPlaceMenu(int page) {
    unsigned long text = (unsigned long)gOv013_MenuText;    /* a number only to match */
    AcademyWork *work = &gOv013_Work;
    int places = (int)func_0201aaec();
    int count = 0;
    int i = 0;
    int place = page * PLACES_ON_PAGE;
    int first = place;
    int size;
    char *heading;

    *(char *)text = 0;
    places >>= place;
    while (places != 0 && count < MENU_CHOICES) {
        if (places & 1) {
            int message;

            if (count == MENU_CHOICES - 1 && (places & ~1)) {
                work->choices[count] = CHOICE_NEXT_PAGE;
                message = TEXT_ANOTHER_PLACE;
            } else {
                message = TEXT_PLACES + i + first;
                work->choices[count] = place;
            }
            STD_ConcatenateString((char *)text, func_0202c06c(message));
            STD_ConcatenateString((char *)text, gOv013_LineBreak);
            count++;
        }
        places >>= 1;
        place++;
        i++;
    }
    if (page != 0 && count < MENU_CHOICES) {
        STD_ConcatenateString((char *)text, func_0202c06c(TEXT_ANOTHER_PLACE));
        STD_ConcatenateString((char *)text, gOv013_LineBreak);
        work->choices[count] = CHOICE_NEXT_PAGE;
        count++;
    }
    switch (count) {
    case 2:
        size = 0;
        break;
    case 3:
        size = 1;
        break;
    case 4:
        size = 2;
        break;
    }
    heading = func_ov000_021b1d54(func_0202c06c(TEXT_WHERE_WILL_YOU_GO));
    func_ov000_021ae288(size, heading, func_ov000_021b1d54((char *)text), 1);
}
