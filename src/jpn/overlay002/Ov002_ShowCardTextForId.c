#include "../game/ov002_view.h"
#include <nitro/mi.h>
#include <nitro/os_format.h>
#include <runtime/string.h>

extern int *CardText_GetState(void);
extern int Ov002_GetCardPictureOffsets(void *effects, void *pictureOffset, void *paletteOffset);
extern int func_ov002_022a1674(void *dialog);
extern int LoadQueue_AddOrReplace(void *entry);
extern void CardText_SetCard(int id);
extern void CardText_TurnPage(void);

extern char data_ov002_022d1a9c[];
extern char data_ov002_022ccad4[];
extern char data_ov002_022d10dc[];
extern struct { char pad[0x54]; unsigned short flags; } gKeys;

void Ov002_ShowCardTextForId(Ov002CardText *view, int cardId) {
    char path[0x20];
    char request[0x3c];

    if (CardText_GetState()[0] == 0) {
        return;
    }
    if (cardId >= 0) {
        Ov002_GetCardPictureOffsets(data_ov002_022d1a9c, &view->pictureOffset,
                &view->paletteOffset);
    }
    if (cardId >= 0 && cardId != CardText_GetState()[1]) {
        OS_SPrintf(path, data_ov002_022ccad4, cardId);
        if (func_ov002_022a1674(data_ov002_022d10dc) != 0) {
            Fill32(0, request, 0x3c);
            strcpy(request + 4, path);
            *(int *)(request + 0x24) = view->pictureOffset;
            *(int *)(request + 0x28) = view->paletteOffset;
            LoadQueue_AddOrReplace(request);
        }
    }
    CardText_SetCard(cardId);
    if (gKeys.flags & 0x800) {
        CardText_TurnPage();
    }
}
