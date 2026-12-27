#include "../game/ov005_local.h"
#include <nnsys/g2d.h>

#define ROW_HEIGHT 16
#define SCREENS_SWAPPED() (((REG_POWCNT1 & LCD_SWAP) >> 15) == 1)

int Ov005_UpdateTreeList(TreeList *list, int time, void *manager, void *out) {
    int available = NNS_G2dGetOamManagerOamCapacity(manager);
    int scrolls = 0;
    int distance;

    if (list->timer > 0) {
        switch (list->direction) {
        case LIST_GOES_UP:
            distance = -ROW_HEIGHT;
            break;
        case LIST_GOES_DOWN:
            distance = ROW_HEIGHT;
            break;
        }
        list->timer -= time;
        if (list->timer < 0) {
            list->timer = 0;
        }
        list->y = list->startY + distance * (list->duration - list->timer) / list->duration;
        if (list->timer == 0) {
            list->duration = 0;
            list->direction = LIST_STILL;
            list->y = list->startY + distance;
            if (list->onScrolled) {
                list->onScrolled();
            }
        }
        scrolls = 1;
    }
    /* The list can only be touched while the sub engine has the lower screen. */
    if (list->rowAreas && list->onTouch && SCREENS_SWAPPED() && Touch_IsPressed()) {
        int x, y;
        ListRowArea *row = list->rowAreas;
        int i;

        Touch_GetPoint(&x, &y);
        for (i = 0; i < list->height * 8 / ROW_HEIGHT + 2; i++, row++) {
            if (row->id && x >= row->area.left && x <= row->area.right && y >= row->area.top
                && y <= row->area.bottom) {
                list->onTouch(row->id, &row->area);
                break;
            }
        }
    }
    list->spriteCount = 0;
    if (list->iconsPerRow) {
        ListIcon *icon = list->icons;
        int i;
        int position[2];

        for (i = 0; i < list->iconsPerRow * (list->height * 8 / ROW_HEIGHT + 2); i++, icon++) {
            if (icon->icon != NO_ICON) {
                int used;

                position[0] = FX(icon->x);
                position[1] = FX(icon->y);
                used = NNS_G2dMakeCellToOams(*(Sprite **)out, (u16)available,
                    list->iconCells[icon->icon], 0, position, 0, 0);
                available -= used;
                *(Sprite **)out += used;
                list->spriteCount += used;
            }
        }
    }
    return scrolls;
}
