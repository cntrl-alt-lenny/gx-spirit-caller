#include "../game/dwc_match.h"

/* Of variables with the same size, the compiler places the first one last. */
char *gDwcMatchExtraFilter;
DwcMatchTimeout *gDwcMatchTimer;
DwcMatchWork *gDwcMatchWork;
DwcMatchOnce gDwcMatchOnce;
