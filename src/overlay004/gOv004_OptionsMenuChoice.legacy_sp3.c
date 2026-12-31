#include "game/ov004_setup_geometry.h"
#include "game/ov004_setup_state.h"
#include "ov004_wifi.h"

/* Of variables with the same size, the compiler places the first one last. */
u8 gOv004_OptionsMenuChosen;
u8 gOv004_OptionsMenuChoice;
UiOam *gOv004_OptionsMenuPicture;
void *gOv004_OptionsMenuLitPalettes;
