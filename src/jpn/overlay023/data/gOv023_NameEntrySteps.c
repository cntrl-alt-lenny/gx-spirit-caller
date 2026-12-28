#include "../../game/ov023_core.h"

extern int Ov023_StartNameEntry(void);
extern int Ov005_RunKeyboardScene(void);
extern int Ov023_FinishNameEntry(void);

NameEntrySteps gOv023_NameEntrySteps = {{
    Ov023_StartNameEntry,
    Ov005_RunKeyboardScene,
    Ov023_FinishNameEntry,
    0,
}};
