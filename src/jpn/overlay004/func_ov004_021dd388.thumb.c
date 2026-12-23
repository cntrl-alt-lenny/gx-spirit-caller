#pragma thumb on
#include "ov004_aoss.h"
/* Starts a session with the caller's parameters. */
void func_ov004_021dd388(AossParams *params) {
    AossSession *session;
    func_ov004_021dbc48(&data_ov004_022913bc, 0, 8);
    data_ov004_022913b4 = 1;
    func_ov004_021dbc48(&data_ov004_022913d0, 0, sizeof(data_ov004_022913d0));
    session = &data_ov004_022913d0;
    session->name = params->user.name;
    session->nameLength = params->user.nameLength;
    session->wanted = params->security & 15;
    session->kind = params->user.kind;
    session->received = 0;
    session->address = 0xc0a80b01;
    session->joined = 0;
}
