#include "../game/ov002_view.h"
#include <nitro/mi.h>
#include <nitro/os_format.h>
#include <runtime/string.h>

enum { KEY_Y = 0x800 };             /* as in scene2d.h */

typedef struct {
    int unk0;
    char path[32];
    int pictureOffset, paletteOffset;
    char pad2C[0x10];
} PictureRequest;                   /* 0x3c bytes */

/* The first words of CardTextState: visible and id. */
extern int *CardText_GetState(void);
extern int Ov002_GetCardPictureOffsets(void *effects, void *pictureOffset, void *paletteOffset);
extern int func_ov002_022a1674(void *dialog);
extern int LoadQueue_AddOrReplace(void *entry);
extern void CardText_SetCard(int id);
extern void CardText_TurnPage(void);

extern char gOv002_DuelEffects[];
extern char gOv002_CardTextPicturePathFormat[];
extern char gOv002_Dialog[];
extern struct { char pad[0x54]; unsigned short pressed; } gKeys;

/* Shows the text of the card and asks for its picture if it is a new card. Y turns the page. */
void Ov002_ShowCardTextForId(Ov002CardText *view, int cardId) {
    char path[32];
    PictureRequest request;

    if (CardText_GetState()[0] == 0) {
        return;
    }
    if (cardId >= 0) {
        Ov002_GetCardPictureOffsets(gOv002_DuelEffects, &view->pictureOffset,
                &view->paletteOffset);
    }
    if (cardId >= 0 && cardId != CardText_GetState()[1]) {
        OS_SPrintf(path, gOv002_CardTextPicturePathFormat, cardId);
        if (func_ov002_022a1674(gOv002_Dialog) != 0) {
            Fill32(0, &request, sizeof(request));
            strcpy(request.path, path);
            request.pictureOffset = view->pictureOffset;
            request.paletteOffset = view->paletteOffset;
            LoadQueue_AddOrReplace(&request);
        }
    }
    CardText_SetCard(cardId);
    if (gKeys.pressed & KEY_Y) {
        CardText_TurnPage();
    }
}
