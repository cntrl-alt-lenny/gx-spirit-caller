#ifndef GAME_NETWORK_TABLES_H_
#define GAME_NETWORK_TABLES_H_

typedef struct { unsigned char order[24]; } ShapByteOrder;
typedef struct { unsigned char bytes[16]; } ClosedMessage;
typedef struct { unsigned char b[6]; } NegotiationMagic;
typedef struct { char *s[2]; } UnstoredKeys;

extern const ShapByteOrder gDwcApShapByteOrder;
extern const ClosedMessage gGsDataClosedMessageEncoded;
extern const NegotiationMagic gGsReportNatRequestMagic;
extern const UnstoredKeys gGsServerUnstoredKeys;

extern const unsigned char gDwcApKeyByteOrder[16]; /* 13 used, then padding */
extern const unsigned char gDwcApKeyNibbleTable[16];
extern const unsigned char gDwcAuthWifiByteOrder[8], gDwcAuthNibbleSubstitution[16];
extern const unsigned char gDwcApFreeSpotName[8], gDwcApWayportNetworkName[8];
extern const unsigned char gDwcApWfcNetworkName[12];
extern const char gDwcBmZeroAddress[4];

/* Default address and name when the caller supplies no filter. */
extern const unsigned char gWcmAnyBssid[6], gWcmAnyNetworkName[32];
extern const signed char gGsBase64BracketSymbols[4], gGsBase64UrlSafeSymbols[4];
extern const signed char gBase64DefaultSymbols[4];

#endif
