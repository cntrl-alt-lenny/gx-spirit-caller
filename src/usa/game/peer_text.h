#ifndef GAME_PEER_TEXT_H_
#define GAME_PEER_TEXT_H_

extern char gGpiPeerConnectError[28];
extern char gGpiPeerNonBlockingError[52];
extern char gGpiPeerLogNamePr[4];
extern char gGpiPeerOutOfMemoryText[16];
extern char gGpiPeerPongText[4];
extern char gGpiPeerFileName[12];
extern char gGpiPeerWaitingAssertText[32];
extern char gGpiPeerFinalTag[8];    /* \final\ */
extern char gGpiPeerAuthTag[8];    /* \auth\ */
extern char gGpiPeerProfileIdKey[8];    /* \pid\ */
extern char gGpiPeerNickKey[8];    /* \nick\ */
extern char gGpiPeerSignatureKey[8];    /* \sig\ */
extern char gGpiPeerAuthHashFormat[8];    /* %s%d%d */
extern char gGpiPeerAnackTag[8];    /* \anack\ */
extern char gGpiPeerAuthAckCommand[8];    /* \aack\ */
extern char gGpiPeerAssertText[16];
extern char gGpiPeerMessageAssertText[16];
extern char gGpiPeerMessageKey[4];    /* \m\, \len\ and \msg\ */
extern char gGpiPeerWriteLengthKey[8];
extern char gGpiPeerMessageTextKey[8];
extern char gGpiPeerHeaderEndKey[8];    /* \msg\ */
extern char gGpiPeerMessageTypeKey[4];
extern char gGpiPeerReadLengthKey[8];
extern char gGpiPeerFalseAssertText[4];
extern char gGpiPeerOutputBufferAssertText[36];
extern char gGpiPeerLogNamePt[4];
extern char gGpiPeerStateAssertText[40];

#endif /* GAME_PEER_TEXT_H_ */
