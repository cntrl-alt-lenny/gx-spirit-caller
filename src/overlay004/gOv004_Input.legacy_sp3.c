#include "game/ov004_setup_state.h"
#include "ov004_wifi.h"

/* Of variables with the same size, the compiler places the first one last. */
u8 gOv004_StylusFrames;
u8 gOv004_ScreensOff;
InputWork *gOv004_Input;
u8 gOv004_KeyFrames[14];
