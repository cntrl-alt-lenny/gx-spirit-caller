#include "game/ov002_dialog.h"

#include <nitro/g2.h>
#include <nitro/gx.h>
#include <nitro/mi.h>

typedef struct {
    void *task;
    int f4, src, dst;
    short size;
    u16 f12;
    u16 kind:4, bit4:1, rest:11;
    u16 f16;
    u32 a:7, b:7, layer:3, r:15;
    char tail[0xc];
} LoadRequest;

typedef struct { u16 id:13, rest:3; u16 extra; } Card;

typedef struct {
    u16 f0;
    u16 flag0:1, field:5, :10;
    int pad4[6];
    int slots[3];
    int pad28[4];
    int f38, a, pad40, b;
} DuelPanel;

extern DuelPanel data_ov002_022d1a9c;
extern struct {
    char pad[0xd00];
    int winner, duelKind;
    char padd08[0x3c];
    int result;
} data_ov002_022d016c;
extern struct { char pad[0xd0]; int state, busy, padd8, delay; } data_ov002_022d0f2c;
extern Card data_ov002_022d0250[];
extern int data_ov002_022d0e64;
extern char data_ov002_022cbc20[];
extern struct { int mode, player; } data_ov002_022cd73c;
extern int data_ov002_022cd744[];
extern struct { char pad[0xe64]; u32 bit0:1, flag:1, rest:30; } gSharedState;
extern struct { char pad[0x68]; u16 a, b, c; } data_02104eac;
extern struct { char pad[0xa54]; int a, pad2, b, c; } gSave;

extern void *File_Load(void *path, int alignment, int group);
extern void Task_Invoke(void *block);
extern int Duel_IsShadowDuel(void);
extern int GraphicsLoad_Init(LoadRequest *load);
extern int GraphicsLoad_Run(LoadRequest *load);
extern int Link_GetKind(void);
extern int Ov002_GetCardListCount(void);
extern void Ov002_InitDialogButton(Ov002DialogButton *button, int x, int y, int label,
        int tiles, int value);
extern void Ov002_DrawDialogFrame(Ov002Dialog *dialog, int rows);
extern void Ov002_DrawPhaseChoices(Ov002Dialog *self);
extern void Ov002_DrawTypeChoices(Ov002Dialog *self);
extern void Ov002_DrawAttributeChoices(Ov002Dialog *self);
extern void Ov002_DrawDieFaceChoices(Ov002Dialog *self);
extern int Ov002_MeasureLongestReply(Ov002Dialog *self);
extern void Ov002_DrawReplyFrame(Ov002Dialog *self, int lines);
extern void Ov002_DrawDialogText(Ov002Dialog *self, u32 text);
extern void Ov002_DrawDialogChoice(Ov002Dialog *dialog, int index);
extern int Ov002_IsDialogBlocking(Ov002Dialog *dialog);
extern void Ov002_SetActionMenuActive(DuelPanel *menu, u16 active);
extern void Ov002_InitDuelResults(Ov002Dialog *self);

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
    LoadRequest request;

    if (mode == PROMPT_REPLY) {
        int side = (data_ov002_022d1a9c.f38 == 2) - (data_ov002_022d1a9c.f38 == 3);
        if ((side < 0 && bits < 3) || (side <= 0 && bits < 2)) {
            data_ov002_022d016c.result = 0;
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
        int busy = data_ov002_022d0f2c.busy;
        if (busy < DIALOG_INPUT_DELAY) {
            busy = DIALOG_INPUT_DELAY;
        }
        data_ov002_022d0f2c.busy = busy;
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
        self->choice = data_ov002_022d0250[(u16)self->bits].id;
        break;
    case PROMPT_PHASE:
        Ov002_DrawDialogFrame(self, self->row + 5);
        Ov002_DrawPhaseChoices(self);
        for (i = 0, x = 4; i < 7; i++, x += 4) {
            if ((self->bits >> i) & 1) {
                Ov002_InitDialogButton(&self->buttons[self->options], x, self->row,
                        DIALOG_PHASE_BUTTON, 0, i);
                if (i == data_ov002_022d0e64) {
                    self->selection = self->cancel = self->options;
                }
                self->options++;
            }
        }
        break;
    case PROMPT_HAND:
        GraphicsLoad_Init(&request);
        request.task = File_Load(data_ov002_022cbc20, 4, 0);
        request.src = -1;
        request.dst = 0xa040;
        request.kind = 7;
        request.layer = 7;
        request.size = 0x400;
        request.bit4 = 1;
        GraphicsLoad_Run(&request);
        Task_Invoke(request.task);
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
        if ((Duel_IsShadowDuel() || data_ov002_022d016c.duelKind == 3) &&
                data_ov002_022d016c.winner != 1) {
            self->active = 0;
            return;
        }
        if (data_ov002_022cd744[data_ov002_022cd73c.player] == 1 && !gSharedState.flag) {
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
        Ov002_InitDuelResults(self);
        MIi_CpuClearFast(0, self->work, sizeof(self->work));
        Ov002_InitDialogButton(&self->buttons[0], 13, 20, 9, 0xd040, 1);
        self->options = 1;
        self->selection = 0;
        self->bits = 0;
        if (Link_GetKind() == 2) {
            gSave.b += data_02104eac.a;
            gSave.a += data_02104eac.b;
            gSave.c += data_02104eac.c;
            data_02104eac.a = 0;
            data_02104eac.b = 0;
            data_02104eac.c = 0;
        }
        data_ov002_022d0f2c.delay = 1800;
        break;
    }
    if (!Ov002_IsDialogBlocking(self)) {
        return;
    }
    Ov002_SetActionMenuActive(&data_ov002_022d1a9c, 1);
    data_ov002_022d0f2c.state = 2;
}
