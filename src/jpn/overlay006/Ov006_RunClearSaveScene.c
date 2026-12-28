/* Saving when the game is cleared: a dialog that asks, one while the game is saved, and one that
 * says how it went. */
#include "../game/ov006_scene.h"

enum {
    STEP_INIT, STEP_FINISH, STEP_OPEN_DIALOG, STEP_CLOSE_DIALOG, STEP_DIALOG, STEP_END
};

/* What the next frame has to do. */
typedef struct {
    int kind;                       /* REQUEST_... */
    int dialog;                     /* DIALOG_... */
} Request;
enum { REQUEST_NONE, REQUEST_SAVE, REQUEST_DIALOG };

typedef struct {
    int step;
    int unk4;                       /* 0 at the start of each step */
    int uses3d;                     /* the 3D engine has the upper screen */
    Request request;                /* 0x0c */
    int saved;                      /* 0x14: without an error */
} ClearSave;                        /* 0x18 bytes */
extern ClearSave gOv006_ClearSave;
/* gOv006_ClearSave.request; as a Request the code of the original does not come out. */
extern int gOv006_ClearSave_Request[];
extern SceneStep gOv006_ClearSaveSteps[];

extern int Save_Write(void);                 /* saves the game; returns 1 without an error */
extern int Ov006_RunClearSaveRequest(void);

int Ov006_RunClearSaveScene(void) {
    SceneStep step = gOv006_ClearSaveSteps[gOv006_ClearSave.step];

    if (step != 0) {
        if (step() != 0) {
            gOv006_ClearSave.unk4 = 0;
        }
        return 0;
    }
    return 1;
}

int Ov006_InitClearSave(void) {
    CardData_SetWork(&gOv006_ClearSaveTexts);
    CardData_Load(gSave.language);
    GameText_Load(gSave.language);
    Text_LoadFontsTo(FONT_IN_MEMORY, gOv006_FontMemory, FONT_MEMORY_SIZE);
    Text_SetLanguage(gSave.language);
    gOv006_ClearSave.step = STEP_OPEN_DIALOG;
    return 1;
}

int Ov006_FinishClearSave(void) {
    Text_FreeFonts();
    GameText_Free();
    CardData_Free();
    Memory_FreeGroups();
    gOv006_ClearSave.step = STEP_END;
    return 1;
}

/* Sets both screens up. The upper one belongs to the 3D engine or to the 2D one. */
int Ov006_InitClearSaveScreens(int use3d) {
    InitScreens(use3d);
    ScriptPlayer_SetObjectLimit(OBJECT_3D, 8);
    Init3dAndKeys(use3d);
    gOv006_ClearSave.uses3d = use3d;
    gOv006_ClearSave.request.kind = REQUEST_NONE;
    gOv006_ClearSave.request.dialog = 0;
    return 1;
}

int Ov006_CloseClearSaveScreens(void) {
    CloseScreens((CardScene *)&gOv006_ClearSave);
    return 1;
}

int Ov006_UpdateClearSaveScripts(void) {
    UpdateScripts((CardScene *)&gOv006_ClearSave);
    return 1;
}

int Ov006_DrawClearSaveScripts(void) {
    DrawScripts((CardScene *)&gOv006_ClearSave);
    return 1;
}

int Ov006_OpenClearSaveDialog(void) {
    Request *request = (Request *)gOv006_ClearSave_Request;

    Ov006_InitClearSaveScreens(1);
    Ov006_InitDialog(&gOv006_Dialog);
    request->kind = REQUEST_DIALOG;
    request->dialog = DIALOG_SAVE_GAME;
    gOv006_ClearSave.step = STEP_DIALOG;
    return 1;
}

int Ov006_CloseClearSaveDialog(void) {
    Ov006_FinishDialog(&gOv006_Dialog);
    Ov006_CloseClearSaveScreens();
    gOv006_ClearSave.step = STEP_FINISH;
    return 1;
}

/* One frame. In the questions the first button, 0, saves; anything else leaves. */
int Ov006_UpdateClearSaveDialog(void) {
    Dialog *dialog = &gOv006_Dialog;
    Request *request = (Request *)gOv006_ClearSave_Request;
    int done = 0;

    if (request->kind != REQUEST_NONE) {
        Ov006_RunClearSaveRequest();
    } else if (IsDialogOpen(dialog)) {
        if (Ov006_UpdateDialog(dialog)) {
            int answer = dialog->answer;

            switch (dialog->number) {
            case DIALOG_SAVE_GAME:
                if (answer != 0) {
                    done = 1;
                } else {
                    request->kind = REQUEST_SAVE;
                    request->dialog = 0;
                }
                break;
            case DIALOG_SAVING:
                request->kind = REQUEST_DIALOG;
                request->dialog = gOv006_ClearSave.saved != 0 ? DIALOG_SAVED : DIALOG_SAVE_AGAIN;
                break;
            case DIALOG_SAVED:
            case DIALOG_SAVE_FAILED:
                done = 1;
                break;
            case DIALOG_SAVE_AGAIN:
                if (answer != 0) {
                    done = 1;
                } else {
                    request->kind = REQUEST_SAVE;
                    request->dialog = 0;
                }
                break;
            }
            Ov006_CloseDialog(dialog);
        }
    } else {
        done = 1;
    }
    Ov006_UpdateClearSaveScripts();
    Ov006_DrawClearSaveScripts();
    if (done) {
        gOv006_ClearSave.step = STEP_CLOSE_DIALOG;
    }
    return done;
}

int Ov006_RunClearSaveRequest(void) {
    Request copy;
    Dialog *dialog = &gOv006_Dialog;
    Request *request = &copy;
    int kind;

    Copy32(gOv006_ClearSave_Request, request, sizeof(Request));
    kind = *(volatile int *)&request->kind;     /* volatile: read before the request is cleared */
    gOv006_ClearSave.request.kind = REQUEST_NONE;
    gOv006_ClearSave.request.dialog = 0;
    switch (kind) {
    case REQUEST_NONE:
        break;
    case REQUEST_SAVE:
        Ov006_OpenDialog(dialog, DIALOG_SAVING, 0);
        gOv006_ClearSave.saved = Save_Write();
        break;
    case REQUEST_DIALOG:
        Ov006_SetDialogWindowTiles(dialog, 2, 1);
        Ov006_SetDialogTextTiles(dialog, 11, 2);
        Ov006_OpenDialog(dialog, request->dialog, 0);
        break;
    }
    return 1;
}

SceneStep gOv006_ClearSaveSteps[STEP_END + 1] = {
    Ov006_InitClearSave, Ov006_FinishClearSave,
    Ov006_OpenClearSaveDialog, Ov006_CloseClearSaveDialog, Ov006_UpdateClearSaveDialog,
    0,
};
