#include "../game/datagrams.h"

/* The report that GsReport_InitReporting uses when it is given no pointer to put a new one in.
 * gGsReportDefault points here. Stopped at the start. */
GsReport gGsReportStaticObject = { -1 };
