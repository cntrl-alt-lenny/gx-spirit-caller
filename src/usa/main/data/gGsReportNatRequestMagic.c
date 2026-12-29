#include "../../game/gs_report_data.h"
#include "../../game/network_tables.h"

const NegotiationMagic gGsReportNatRequestMagic = { { 0xfd, 0xfc, 0x1e, 0x66, 0x6a, 0xb2 } };
const UnstoredKeys gGsServerUnstoredKeys = { { gGsServerUnstoredQueryIdKey, gGsServerUnstoredFinalKey } };
