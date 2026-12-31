#include "../game/dwc_login_state.h"

/* Of variables with the same size, the compiler places the first one last. */
DwcAuthCallback gDwcLoginAuthCallback;
int gDwcLoginCallbackArg;
DwcLoginWork *gDwcLogin;
