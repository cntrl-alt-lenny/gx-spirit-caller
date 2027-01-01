#pragma thumb on
#include "ov004_aoss.h"

/* Starts a session with the caller's parameters. */
void Ov004_StartAossSession(AossParams *params) {
    AossSession *session;

    Ov004_AossMemset(&gOv004_AossPeerId, 0, 8);
    gOv004_AossError = 1;
    Ov004_AossMemset(&gOv004_AossSession, 0, sizeof(gOv004_AossSession));
    session = &gOv004_AossSession;
    session->name = params->user.name;
    session->nameLength = params->user.nameLength;
    session->wanted = params->security & 15;
    session->kind = params->user.kind;
    session->received = 0;
    session->address = AOSS_PEER_ADDRESS;
    session->joined = 0;
}
