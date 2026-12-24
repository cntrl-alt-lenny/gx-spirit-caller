#pragma thumb on
#include "ov004_aoss.h"

/* Hands the networks received to the caller. Names and pass phrases must be
 * printable. */
/* The networks of gOv004_AossNetworks[0]; the original names each one on its own. */
extern AossWepNetwork gOv004_AossWep64;
extern AossWepNetwork gOv004_AossWep128;
extern AossWpaNetwork gOv004_AossWpaTkip;
extern AossWpaNetwork gOv004_AossWpaAes;

int Ov004_StoreAossSettings(AossParams *params) {
    AossSettings *out;
    AossWepNetwork *wep64;
    AossWepNetwork *wep128;
    AossWpaNetwork *tkip;
    AossWpaNetwork *aes;
    AossSession *session;

    out = &params->settings;
    wep64 = &gOv004_AossWep64;
    wep128 = &gOv004_AossWep128;
    tkip = &gOv004_AossWpaTkip;
    aes = &gOv004_AossWpaAes;

    if (out == 0) {
        return -1;
    }

    session = &gOv004_AossSession;
    params->security = session->wanted & session->received;
    Ov004_AossMemset(out, 0, sizeof(*out));

    if (params->security & 1) {
        Ov004_AossMemcpy(out->wep64Keys[0], wep64->keys[0], wep64->keyLength);
        Ov004_AossMemcpy(out->wep64Keys[1], wep64->keys[1], wep64->keyLength);
        Ov004_AossMemcpy(out->wep64Keys[2], wep64->keys[2], wep64->keyLength);
        Ov004_AossMemcpy(out->wep64Keys[3], wep64->keys[3], wep64->keyLength);
        if (Ov004_CheckAossText(wep64->name, Ov004_AossStrlen(wep64->name)) != 0) {
            goto fail;
        }
        Ov004_AossMemcpy(out->wep64Name, wep64->name, Ov004_AossStrlen(wep64->name));
    }

    if (params->security & 2) {
        Ov004_AossMemcpy(out->wep128Keys[0], wep128->keys[0], wep128->keyLength);
        Ov004_AossMemcpy(out->wep128Keys[1], wep128->keys[1], wep128->keyLength);
        Ov004_AossMemcpy(out->wep128Keys[2], wep128->keys[2], wep128->keyLength);
        Ov004_AossMemcpy(out->wep128Keys[3], wep128->keys[3], wep128->keyLength);
        if (Ov004_CheckAossText(wep128->name, Ov004_AossStrlen(wep128->name)) != 0) {
            goto fail;
        }
        Ov004_AossMemcpy(out->wep128Name, wep128->name, Ov004_AossStrlen(wep128->name));
    }

    if (params->security & 4) {
        if (Ov004_CheckAossText(tkip->key, tkip->keyLength - 1) != 0) {
            goto fail;
        }
        Ov004_AossMemcpy(out->tkipKey, tkip->key, tkip->keyLength);
        if (Ov004_CheckAossText(tkip->name, Ov004_AossStrlen(tkip->name)) != 0) {
            goto fail;
        }
        Ov004_AossMemcpy(out->tkipName, tkip->name, Ov004_AossStrlen(tkip->name));
    }

    if (params->security & 8) {
        if (Ov004_CheckAossText(aes->key, aes->keyLength - 1) != 0) {
            goto fail;
        }
        Ov004_AossMemcpy(out->aesKey, aes->key, aes->keyLength);
        if (Ov004_CheckAossText(aes->name, Ov004_AossStrlen(aes->name)) != 0) {
            goto fail;
        }
        Ov004_AossMemcpy(out->aesName, aes->name, Ov004_AossStrlen(aes->name));
    }

    params->result = 0;
    return 0;

fail:
    Ov004_AossMemset(out, 0, sizeof(*out));
    return -1;
}
