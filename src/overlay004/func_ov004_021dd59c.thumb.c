#pragma thumb on
#include "ov004_aoss.h"
/* Starts a session with the caller's parameters. */
void func_ov004_021dd59c(AossParams *params) {
    AossSession *session;
    func_ov004_021dbe5c(&data_ov004_0229161c, 0, 8);
    data_ov004_02291614 = 1;
    func_ov004_021dbe5c(&data_ov004_02291630, 0, sizeof(data_ov004_02291630));
    session = &data_ov004_02291630;
    session->name = params->user.name;
    session->nameLength = params->user.nameLength;
    session->wanted = params->security & 15;
    session->kind = params->user.kind;
    session->received = 0;
    session->address = 0xc0a80b01;
    session->joined = 0;
}
