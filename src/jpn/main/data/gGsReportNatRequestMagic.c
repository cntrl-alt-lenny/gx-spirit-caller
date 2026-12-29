#include "../../game/network_tables.h"

extern char data_02101c6c[], data_02101c64[];

const NegotiationMagic gGsReportNatRequestMagic = { { 0xfd, 0xfc, 0x1e, 0x66, 0x6a, 0xb2 } };
const UnstoredKeys gGsServerUnstoredKeys = { { data_02101c6c, data_02101c64 } };
