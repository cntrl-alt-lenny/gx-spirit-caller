#include "game/ov004_setup_state.h"
#include "ov004_wifi.h"

/* Of variables with the same size, the compiler places the first one last. */
u8 gOv004_SlotSettingsRow;
u8 gOv004_SlotSettingsItem;
u8 gOv004_SlotSettingsOrigin;
u16 gOv004_SlotSettingsScroll;
SlotSettings *gOv004_SlotSettings;
