#include "../game/ov002_view.h"
struct Ov002Rewards;
struct Ov002ActionMenu;
#include "../game/background_load.h"
#include "../game/ov002_dialog.h"

#include <nitro/g2.h>
#include <nitro/gx.h>
#include <nitro/mi.h>


typedef struct { u16 id:13, rest:3; u16 extra; } Card;

extern struct {
    char pad[0xd00];
    int winner, duelKind;
    char padd08[0x3c];
    int result;
} data_ov002_022d008c;
extern Card gOv002_DuelCardRecords[];
extern int gOv002_Duel_Phase;
extern char gOv002_HandPromptPicturePath[];
extern struct { int mode, player; } gOv002_DuelInfo;
extern int gOv002_PlayerTypes[];
extern struct { char pad[0xe64]; u32 bit0:1, flag:1, rest:30; } gSharedState;
extern struct { char pad[0x68]; u16 a, b, c; } data_02104dcc;
extern struct { char pad[0xa54]; int a, pad2, b, c; } gSave;

extern void *File_Load(const char *path, int alignment, int group);
extern void Task_Invoke(void *block);
extern int Duel_IsShadowDuel(void);
extern int Link_GetKind(void);
extern int Ov002_GetCardListCount(void);
extern void Ov002_InitDialogButton(Ov002DialogButton *button, int x, int y, int label,
        int tiles, int value);
extern void Ov002_DrawDialogFrame(Ov002Dialog *dialog, int rows);
extern void Ov002_DrawPhaseChoices(Ov002Dialog *self);
extern void Ov002_DrawTypeChoices(Ov002Dialog *dialog);
extern void Ov002_DrawAttributeChoices(Ov002Dialog *self);
extern void Ov002_DrawDieFaceChoices(Ov002Dialog *self);
extern int Ov002_MeasureLongestReply(Ov002Dialog *self);
extern void Ov002_DrawReplyFrame(Ov002Dialog *self, int lines);
extern void Ov002_DrawDialogText(Ov002Dialog *self, u32 text);
extern void Ov002_DrawDialogChoice(Ov002Dialog *dialog, int index);
extern int Ov002_IsDialogBlocking(Ov002Dialog *dialog);
extern void Ov002_SetActionMenuActive(struct Ov002ActionMenu *menu, unsigned short active);
extern void Ov002_InitDuelResults(struct Ov002Rewards *rewards);

/* Registers of the second screen. */
#define REG_SUB_DISPCNT  (*(volatile u32 *)0x04001000)
#define REG_SUB_BG2CNT   (*(volatile u16 *)0x0400100c)
#define REG_SUB_BG3CNT   (*(volatile u16 *)0x0400100e)
#define REG_SUB_BG2OFS   (*(volatile u32 *)0x04001018)
#define REG_SUB_BG3OFS   (*(volatile u32 *)0x0400101c)
#define REG_SUB_WIN1H    (*(volatile u16 *)0x04001042)
#define REG_SUB_WIN1V    (*(volatile u16 *)0x04001046)
#define REG_SUB_WININ    (*(volatile u16 *)0x04001048)
#define REG_SUB_WINOUT   (*(volatile u16 *)0x0400104a)

/* Opens the duel's message window: `text` is a string or its number, `mode`
 * picks the layout and the buttons. */

void Ov002_OpenDialog(Ov002Dialog *self, int mode, u32 text, u32 bits) {
    int i, x;
    GraphicsLoadRequest request;

    if (mode == PROMPT_REPLY) {
        int side = (gOv002_ActionMenu.hover == 2) - (gOv002_ActionMenu.hover == 3);
        if ((side < 0 && bits < 3) || (side <= 0 && bits < 2)) {
            data_ov002_022d008c.result = 0;
            return;
        }
    }
    self->active = 1;
    self->mode = mode;
    self->bits = bits;
    self->choice = 0;
    self->fade = 0;
    self->closing = 0;
    self->cycleChoices = 0;
    self->index = 0;
    self->selection = -1;
    self->count = 0;
    self->scroll = 0;
    self->total = 0;
    self->mask = 0;
    self->unk50 = 0;
    self->unk54 = 0;
    self->bar.unk0 = 0;
    self->bar.unk4 = -1;
    self->bar.shown = 0;
    self->bar.top = 0;
    {
        int busy = gOv002_DuelScene.inputDelay;
        if (busy < DIALOG_INPUT_DELAY) {
            busy = DIALOG_INPUT_DELAY;
        }
        gOv002_DuelScene.inputDelay = busy;
    }
    GXS_SetGraphicsMode(0);
    REG_SUB_BG2OFS = 0;
    REG_SUB_BG2CNT &= ~3;
    if (self->mode < 0 || self->mode == PROMPT_RESULT) {
        REG_SUB_BG2CNT = (REG_SUB_BG2CNT & 0x43) | 0x1e10;
    } else {
        REG_SUB_BG2CNT = (REG_SUB_BG2CNT & 0x43) | 0x1e90;
    }
    MIi_CpuClearFast(0, (void *)G2S_GetBG2CharPtr(), 0x40);
    MIi_CpuClearFast(0, (void *)G2S_GetBG2ScrPtr(), 0x800);
    REG_SUB_BG3OFS = 0;
    REG_SUB_BG3CNT &= ~3;
    REG_SUB_BG3CNT = (REG_SUB_BG3CNT & 0x43) | 0x1f90;
    MIi_CpuClearFast(0, (void *)G2S_GetBG3ScrPtr(), 0x800);
    Ov002_DrawDialogText(self, text);
    self->opening = 1;
    self->options = 0;
    self->cancel = -1;
    switch (self->mode) {
    case PROMPT_MESSAGE:
    case PROMPT_RITUAL:
        Ov002_DrawDialogFrame(self, self->row + 4);
        Ov002_InitDialogButton(&self->buttons[0], 14, self->row, 0, 0xa040, 1);
        self->options = 1;
        self->selection = 0;
        break;
    case PROMPT_YES_NO:
    case PROMPT_REPLY:
        Ov002_DrawDialogFrame(self, self->row + 4);
        Ov002_InitDialogButton(&self->buttons[0], 10, self->row, (self->mode == PROMPT_REPLY) + 2,
                0xa040, 1);
        Ov002_InitDialogButton(&self->buttons[1], 18, self->row, (self->mode == PROMPT_REPLY) + 4,
                0xac40, 0);
        self->options = 2;
        self->selection = 0;
        self->cancel = 1;
        break;
    case PROMPT_COIN:
        Ov002_DrawDialogFrame(self, self->row + 4);
        Ov002_InitDialogButton(&self->buttons[0], 10, self->row, 7, 0xa040, 1);
        Ov002_InitDialogButton(&self->buttons[1], 18, self->row, 8, 0xac40, 0);
        self->options = 2;
        self->selection = 0;
        break;
    case PROMPT_POSITION:
        Ov002_DrawDialogFrame(self, self->row + 5);
        Ov002_InitDialogButton(&self->buttons[0], 10, self->row, 6, 0xa040, 0);
        Ov002_InitDialogButton(&self->buttons[1], 18, self->row, 6, 0xac40, 1);
        self->options = 2;
        self->selection = 0;
        self->choice = gOv002_DuelCardRecords[(u16)self->bits].id;
        break;
    case PROMPT_PHASE:
        Ov002_DrawDialogFrame(self, self->row + 5);
        Ov002_DrawPhaseChoices(self);
        for (i = 0, x = 4; i < 7; i++, x += 4) {
            if ((self->bits >> i) & 1) {
                Ov002_InitDialogButton(&self->buttons[self->options], x, self->row,
                        DIALOG_PHASE_BUTTON, 0, i);
                if (i == gOv002_Duel_Phase) {
                    self->selection = self->cancel = self->options;
                }
                self->options++;
            }
        }
        break;
    case PROMPT_HAND:
        GraphicsLoad_Init(&request);
        request.file = File_Load(gOv002_HandPromptPicturePath, 4, 0);
        request.map = -1;
        request.tileOffset = 0xa040;
        request.layer = 7;
        request.extendedSlot = 7;
        request.paletteOffset = 0x400;
        request.useExtendedPalette = 1;
        GraphicsLoad_Run(&request);
        Task_Invoke(request.file);
        Ov002_DrawDialogFrame(self, self->row + 4);
        break;
    case PROMPT_REMAINING_LEVEL:
        Ov002_DrawDialogFrame(self, self->row + 1);
        break;
    case PROMPT_TYPE:
        self->count = 20;
        Ov002_DrawDialogFrame(self, self->row + 10);
        Ov002_DrawTypeChoices(self);
        Ov002_DrawDialogChoice(self, 0);
        Ov002_InitDialogButton(&self->buttons[0], 7, self->row + 6, DIALOG_PREVIOUS, 0xac40, 0);
        Ov002_InitDialogButton(&self->buttons[1], 14, self->row + 6, 0, 0xb840, 0);
        Ov002_InitDialogButton(&self->buttons[2], 21, self->row + 6, DIALOG_NEXT, 0xc440, 0);
        self->options = 3;
        self->selection = 1;
        self->cycleChoices = 1;
        break;
    case PROMPT_ATTRIBUTE:
        self->count = 6;
        Ov002_DrawDialogFrame(self, self->row + 8);
        Ov002_DrawAttributeChoices(self);
        Ov002_DrawDialogChoice(self, 0);
        Ov002_InitDialogButton(&self->buttons[0], 7, self->row + 4, DIALOG_PREVIOUS, 0xa040, 0);
        Ov002_InitDialogButton(&self->buttons[1], 14, self->row + 4, 0, 0xac40, 0);
        Ov002_InitDialogButton(&self->buttons[2], 21, self->row + 4, DIALOG_NEXT, 0xb840, 0);
        self->options = 3;
        self->selection = 1;
        self->cycleChoices = 1;
        break;
    case PROMPT_DIE:
        self->count = 6;
        Ov002_DrawDialogFrame(self, self->row + 7);
        Ov002_DrawDieFaceChoices(self);
        Ov002_InitDialogButton(&self->buttons[0], 7, self->row + 3, DIALOG_PREVIOUS, 0xa040, 0);
        Ov002_InitDialogButton(&self->buttons[1], 14, self->row + 3, 0, 0xac40, 0);
        Ov002_InitDialogButton(&self->buttons[2], 21, self->row + 3, DIALOG_NEXT, 0xb840, 0);
        self->options = 3;
        self->selection = 1;
        self->cycleChoices = 1;
        break;
    case PROMPT_NUMBER:
        self->index = (u16)(self->bits >> 16) & 15;
        Ov002_DrawDialogFrame(self, self->row + 7);
        Ov002_DrawDialogChoice(self, self->index);
        Ov002_InitDialogButton(&self->buttons[0], 7, self->row + 3, DIALOG_PREVIOUS, 0xa040, 0);
        Ov002_InitDialogButton(&self->buttons[1], 14, self->row + 3, 0, 0xac40, 0);
        Ov002_InitDialogButton(&self->buttons[2], 21, self->row + 3, DIALOG_NEXT, 0xb840, 0);
        self->options = 3;
        self->selection = 1;
        self->cycleChoices = 1;
        break;
    case PROMPT_OPTIONS: {
        int lines;
        self->count = Ov002_GetCardListCount();
        lines = Ov002_MeasureLongestReply(self);
        Ov002_DrawDialogFrame(self, self->row + 8 + lines);
        Ov002_DrawReplyFrame(self, lines);
        Ov002_DrawDialogChoice(self, 0);
        Ov002_InitDialogButton(&self->buttons[0], 7, self->row + 4 + lines, DIALOG_PREVIOUS, 0xa040,
                0);
        Ov002_InitDialogButton(&self->buttons[1], 14, self->row + 4 + lines, 0, 0xac40, 0);
        Ov002_InitDialogButton(&self->buttons[2], 21, self->row + 4 + lines, DIALOG_NEXT, 0xb840,
                0);
        self->options = 3;
        self->selection = 1;
        self->cycleChoices = 1;
        break;
    }
    case PROMPT_RESULT:
        if ((Duel_IsShadowDuel() || data_ov002_022d008c.duelKind == 3) &&
                data_ov002_022d008c.winner != 1) {
            self->active = 0;
            return;
        }
        if (gOv002_PlayerTypes[gOv002_DuelInfo.player] == 1 && !gSharedState.flag) {
            self->active = 0;
            return;
        }
        REG_SUB_WININ = (REG_SUB_WININ & ~0x3f00) | 0x3f00;
        REG_SUB_WINOUT = (REG_SUB_WINOUT & ~0x3f) | (0x3f & ~DIALOG_TEXT_LAYER);
        REG_SUB_WIN1H = 0x10de;
        REG_SUB_WIN1V = 0x1177;
        {
            u32 windows = (REG_SUB_DISPCNT & 0xe000) >> 13;
            REG_SUB_DISPCNT = (REG_SUB_DISPCNT & ~0xe000) | ((windows | 2) << 13);
        }
        Ov002_DrawDialogFrame(self, 0);
        Ov002_InitDuelResults(&self->rewards);
        MIi_CpuClearFast(0, self->work, sizeof(self->work));
        Ov002_InitDialogButton(&self->buttons[0], 13, 20, 9, 0xd040, 1);
        self->options = 1;
        self->selection = 0;
        self->bits = 0;
        if (Link_GetKind() == 2) {
            gSave.b += data_02104dcc.a;
            gSave.a += data_02104dcc.b;
            gSave.c += data_02104dcc.c;
            data_02104dcc.a = 0;
            data_02104dcc.b = 0;
            data_02104dcc.c = 0;
        }
        gOv002_DuelScene.clock = 1800;
        break;
    }
    if (!Ov002_IsDialogBlocking(self)) {
        return;
    }
    Ov002_SetActionMenuActive(&gOv002_ActionMenu, 1);
    gOv002_DuelScene.inputState = 2;
}
