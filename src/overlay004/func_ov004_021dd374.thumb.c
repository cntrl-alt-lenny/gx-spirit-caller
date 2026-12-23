#pragma thumb on
#include "ov004_aoss.h"
/* Hands the networks received to the caller. Names and pass phrases must be
 * printable. */
/* The networks of data_ov004_02291d30[0]; the original names each one on its own. */
extern AossWepNetwork data_ov004_02291d38;
extern AossWepNetwork data_ov004_02291e68;
extern AossWpaNetwork data_ov004_02291f98;
extern AossWpaNetwork data_ov004_02292008;

int func_ov004_021dd374(AossParams *params) {
    AossSettings *out;
    AossWepNetwork *wep64;
    AossWepNetwork *wep128;
    AossWpaNetwork *tkip;
    AossWpaNetwork *aes;
    AossSession *session;

    out = &params->settings;
    wep64 = &data_ov004_02291d38;
    wep128 = &data_ov004_02291e68;
    tkip = &data_ov004_02291f98;
    aes = &data_ov004_02292008;

    if (out == 0) return -1;

    session = &data_ov004_02291630;
    params->security = session->wanted & session->received;
    func_ov004_021dbe5c(out, 0, sizeof(*out));

    if (params->security & 1) {
        func_ov004_021dbe68(out->wep64Keys[0], wep64->keys[0], wep64->keyLength);
        func_ov004_021dbe68(out->wep64Keys[1], wep64->keys[1], wep64->keyLength);
        func_ov004_021dbe68(out->wep64Keys[2], wep64->keys[2], wep64->keyLength);
        func_ov004_021dbe68(out->wep64Keys[3], wep64->keys[3], wep64->keyLength);
        if (func_ov004_021dd350(wep64->name, func_ov004_021dbd08(wep64->name)) != 0) goto fail;
        func_ov004_021dbe68(out->wep64Name, wep64->name, func_ov004_021dbd08(wep64->name));
    }

    if (params->security & 2) {
        func_ov004_021dbe68(out->wep128Keys[0], wep128->keys[0], wep128->keyLength);
        func_ov004_021dbe68(out->wep128Keys[1], wep128->keys[1], wep128->keyLength);
        func_ov004_021dbe68(out->wep128Keys[2], wep128->keys[2], wep128->keyLength);
        func_ov004_021dbe68(out->wep128Keys[3], wep128->keys[3], wep128->keyLength);
        if (func_ov004_021dd350(wep128->name, func_ov004_021dbd08(wep128->name)) != 0) goto fail;
        func_ov004_021dbe68(out->wep128Name, wep128->name, func_ov004_021dbd08(wep128->name));
    }

    if (params->security & 4) {
        if (func_ov004_021dd350(tkip->key, tkip->keyLength - 1) != 0) goto fail;
        func_ov004_021dbe68(out->tkipKey, tkip->key, tkip->keyLength);
        if (func_ov004_021dd350(tkip->name, func_ov004_021dbd08(tkip->name)) != 0) goto fail;
        func_ov004_021dbe68(out->tkipName, tkip->name, func_ov004_021dbd08(tkip->name));
    }

    if (params->security & 8) {
        if (func_ov004_021dd350(aes->key, aes->keyLength - 1) != 0) goto fail;
        func_ov004_021dbe68(out->aesKey, aes->key, aes->keyLength);
        if (func_ov004_021dd350(aes->name, func_ov004_021dbd08(aes->name)) != 0) goto fail;
        func_ov004_021dbe68(out->aesName, aes->name, func_ov004_021dbd08(aes->name));
    }

    params->result = 0;
    return 0;

fail:
    func_ov004_021dbe5c(out, 0, sizeof(*out));
    return -1;
}
