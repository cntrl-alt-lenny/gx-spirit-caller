#include "../game/card_text.h"
#include "../game/script_load_request.h"

struct Ov002Animation;
struct Ov002Dialog;
#include "../game/ov002_view.h"
#include <nitro/mi.h>
#include <nitro/os_format.h>
#include <runtime/string.h>

extern CardTextState *CardText_GetState(void);
extern int Ov002_GetCardPictureOffsets(struct Ov002Animation *unusedEffects, u32 *pictureOffset, u32 *paletteOffset);
extern int Ov002_IsDialogVisible(struct Ov002Dialog *dialog);
extern void CardText_SetCard(int id);
extern void CardText_TurnPage(void);

extern struct Ov002Animation gOv002_DuelEffects;
extern char gOv002_CardTextPicturePathFormat[];
extern struct Ov002Dialog gOv002_Dialog;

/* Shows the text of the card and asks for its picture if it is a new card. Y turns the page. */
void Ov002_ShowCardTextForId(Ov002CardText *view, int cardId) {
    char path[32];
    ScriptLoadRequest request;

    if (CardText_GetState()->visible == 0) {
        return;
    }
    if (cardId >= 0) {
        Ov002_GetCardPictureOffsets(&gOv002_DuelEffects, &view->pictureOffset,
                &view->paletteOffset);
    }
    if (cardId >= 0 && cardId != CardText_GetState()->id) {
        OS_SPrintf(path, gOv002_CardTextPicturePathFormat, cardId);
        if (Ov002_IsDialogVisible(&gOv002_Dialog) != 0) {
            Fill32(0, &request, sizeof(request));
            strcpy(request.name, path);
            request.texture = view->pictureOffset;
            request.palette = view->paletteOffset;
            LoadQueue_AddOrReplace(&request);
        }
    }
    CardText_SetCard(cardId);
    if (gKeys.pressed & KEY_Y) {
        CardText_TurnPage();
    }
}
