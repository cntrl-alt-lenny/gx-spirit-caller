#pragma thumb on
#include "ov004_aoss.h"
/* The whole set-up: finds and joins the access point's set-up network, then
 * exchanges the three requests with it, joining again whenever the answer
 * brought a new address. The result goes to params->result. */
typedef struct {
    s16 count;
    s16 interval;
} Attempts;

extern Attempts data_ov004_0220a298;    /* {-1, -1} */

static inline int Fail(AossParams *params, int result) {
    params->result = result;
    func_ov004_021dd5f0();
    return -1;
}

int func_ov004_021dd648(AossParams *params) {
    Attempts scan = data_ov004_0220a298;
    Attempts retry = {0, 0};
    int enable = 1;
    int failures = 0;
    AossSockaddr from;
    int fromLength;
    AossPoll poll;
    AossTimeval timeval;
    AossSockaddr local;
    AossId ids[3];
    AossJoin join;
    AossPeer peer;
    s16 timeout;
    int state = 0;
    int next;
    u32 address = 0;
    AossPacket *packet;
    int length;
    int found;
    int result;
    s16 i;

    func_ov004_021dbe5c(ids, 0, sizeof(ids));
    scan.count = params->scanCount;
    if (scan.count == -1) scan.count = 10;
    retry.count = params->retryCount;
    if (retry.count == -1) retry.count = 10;
    scan.interval = params->scanInterval;
    if (scan.interval == -1) scan.interval = 100;
    retry.interval = params->retryInterval;
    if (retry.interval == -1) retry.interval = 100;
    timeout = params->timeout;
    if (timeout == -1) timeout = 2000;

    func_ov004_021dd59c(params);
    if ((data_ov004_02291630.wanted & 1) != 1) {
        func_ov004_021dd590(19);
        return Fail(params, 15);
    }
    i = 0;
    func_ov004_021dd20c(0);
    for (;; i++) {
        if (data_ov004_02291608 != 0) {
            func_ov004_021de23c(data_ov004_02291608);
            data_ov004_02291608 = 0;
        }
        if (func_ov004_021de46c(&data_ov004_02291608) == -1) return Fail(params, 15);
        found = func_ov004_021dd2c8(data_ov004_02291608);
        if (found == 4) return Fail(params, 2);
        if (found == 0) break;
        if (i >= scan.count) return Fail(params, 1);
        func_ov004_021de280(scan.interval);
    }
    func_ov004_021dd20c(1);
    func_ov004_021dbe5c(&join, 0, sizeof(join));
    if (func_ov004_021dd27c(&join) != 0) return Fail(params, 15);
    data_ov004_02291610 = func_ov004_021de250(sizeof(AossScanList));
    if (data_ov004_02291610 == 0) return Fail(params, 15);
    func_ov004_021dbe5c(data_ov004_02291610, 0, sizeof(AossScanList));
    for (i = 0; i < scan.count; i++) {
        result = func_ov004_021de288(&join, data_ov004_02291610);
        if (result == -1) return Fail(params, 15);
        if (result != 0 || (result == 0 && data_ov004_02291610->count != 1))
            func_ov004_021de280(scan.interval);
        else
            break;
    }
    if (i == scan.count) return Fail(params, 15);
    if (func_ov004_021dbecc(0xc0a80b65, 0xffffff00, 0xc0a80b65) != 0) {
        func_ov004_021dd590(12);
        return Fail(params, 15);
    }
    func_ov004_021dd5f0();
    func_ov004_021dd244(3, ids, params->mac);
    data_ov004_0220a294 = func_ov004_021dbdd0(2, 2, 0);
    if (data_ov004_0220a294 < 0) return Fail(params, 15);
    if (func_ov004_021dbdd8(data_ov004_0220a294, 0xffff, 1, &enable, 4) < 0) {
        func_ov004_021dd590(11);
        return Fail(params, 15);
    }
    func_ov004_021dbe5c(&local, 0, sizeof(local));
    local.family = 2;
    local.address = func_ov004_021dbd84(0xc0a80b65);
    local.port = func_ov004_021dbd6c(0x5790);
    if (func_ov004_021dbdc4(data_ov004_0220a294, &local, 8) < 0) return Fail(params, 15);

    for (;;) {
        packet = data_ov004_02291618;
        func_ov004_021dbe5c(&peer, 0, sizeof(peer));
        peer.ownAddress = 0xc0a80b65;
        peer.address = 0xc0a80b01;
        for (;;) {
            if (state == 1 && data_ov004_02291630.joined != 1) {
                if (data_ov004_0220a294 != -1) func_ov004_021dbdbc(data_ov004_0220a294);
                data_ov004_0220a294 = -1;
                if (func_ov004_021dbea0() != 0) return Fail(params, 15);
                data_ov004_02291608 = func_ov004_021de250(sizeof(AossScanList));
                if (data_ov004_02291608 == 0) return Fail(params, 15);
                for (;; i++) {
                    if (data_ov004_02291608 != 0) {
                        func_ov004_021de23c(data_ov004_02291608);
                        data_ov004_02291608 = 0;
                    }
                    result = func_ov004_021de46c(&data_ov004_02291608);
                    if (result == -1) return Fail(params, 15);
                    found = func_ov004_021dd2c8(data_ov004_02291608);
                    if (found == 4) return Fail(params, 2);
                    if (found == 0) break;
                    if (i >= scan.count) return Fail(params, 1);
                    func_ov004_021de280(scan.interval);
                }
                if (result == -1) return Fail(params, 15);
                data_ov004_02291610 = func_ov004_021de250(sizeof(AossScanList));
                if (data_ov004_02291610 == 0) return Fail(params, 15);
                func_ov004_021dbe5c(data_ov004_02291610, 0, sizeof(AossScanList));
                for (i = 0; i < scan.count; i++) {
                    result = func_ov004_021de288(&join, data_ov004_02291610);
                    if (result == -1) return Fail(params, 15);
                    if (result != 0 || (result == 0 && data_ov004_02291610->count != 1))
                        func_ov004_021de280(scan.interval);
                    else
                        break;
                }
                if (i == scan.count) return Fail(params, 15);
                address = func_ov004_021dd628(data_ov004_02291630.address, data_ov004_02291630.netmask);
                if (func_ov004_021dbecc(address, data_ov004_02291630.netmask, address) != 0) {
                    func_ov004_021dd590(12);
                    return Fail(params, 15);
                }
                data_ov004_02291630.joined = 1;
                func_ov004_021dd5f0();
                data_ov004_0220a294 = func_ov004_021dbdd0(2, 2, 0);
                if (data_ov004_0220a294 < 0) return Fail(params, 15);
                if (func_ov004_021dbdd8(data_ov004_0220a294, 0xffff, 1, &enable, 4) < 0) {
                    func_ov004_021dd590(11);
                    return Fail(params, 15);
                }
                func_ov004_021dbe5c(&local, 0, sizeof(local));
                local.family = 2;
                local.address = func_ov004_021dbd84(address);
                local.port = func_ov004_021dbd6c(0x5790);
                if (func_ov004_021dbdc4(data_ov004_0220a294, &local, 8) < 0) return Fail(params, 15);
            }
            if (func_ov004_021dc7bc(state, &peer, ids, data_ov004_0220a294) == -1) {
                func_ov004_021dd590(state + 0x1000);
                return Fail(params, 15);
            }
            func_ov004_021dbe5c(packet, 0, sizeof(AossPacket));
            func_ov004_021dbc80(&poll);
            func_ov004_021dbc78(data_ov004_0220a294, &poll);
            timeval.seconds = timeout / 1000;
            timeval.microseconds = timeout % 1000 * 1000;
            if (func_ov004_021dbdf4(data_ov004_0220a294 + 1, &poll, 0, 0, &timeval) > 0) break;
            failures++;
            if (failures > retry.count) {
                if (state == 0) func_ov004_021dd590(15);
                else if (state == 1) func_ov004_021dd590(16);
                else func_ov004_021dd590(17);
                result = -1;
                goto done;
            }
            func_ov004_021de280(retry.interval);
        }
        fromLength = 8;
        length = func_ov004_021dbe40(data_ov004_0220a294, packet->data, 1500, 0, &from, &fromLength);
        packet->socket = data_ov004_0220a294;
        packet->length = func_ov004_021dbd1c(length);
        next = func_ov004_021dd150(state, packet, &failures, ids, data_ov004_0220a294);
        if (next == 100) {
            result = 0;
            goto done;
        }
        if (next == -1) {
            result = -1;
            goto done;
        }
        if (state != next) {
            if (next == 2) {
                if (data_ov004_0220a294 != -1) func_ov004_021dbdbc(data_ov004_0220a294);
                data_ov004_0220a294 = -1;
                if (func_ov004_021dbea0() != 0) return Fail(params, 15);
                i = 0;
                func_ov004_021dd20c(4);
                for (;; i++) {
                    if (data_ov004_02291608 != 0) {
                        func_ov004_021de23c(data_ov004_02291608);
                        data_ov004_02291608 = 0;
                    }
                    if (func_ov004_021de46c(&data_ov004_02291608) == -1) return Fail(params, 15);
                    found = func_ov004_021dd2c8(data_ov004_02291608);
                    if (found == 4) return Fail(params, 2);
                    if (found == 0) break;
                    if (i >= scan.count) return Fail(params, 1);
                    func_ov004_021de280(scan.interval);
                }
                data_ov004_02291610 = func_ov004_021de250(sizeof(AossScanList));
                if (data_ov004_02291610 == 0) return Fail(params, 15);
                func_ov004_021dbe5c(data_ov004_02291610, 0, sizeof(AossScanList));
                for (i = 0; i < scan.count; i++) {
                    result = func_ov004_021de288(&join, data_ov004_02291610);
                    if (result == -1) return Fail(params, 15);
                    if (result != 0 || (result == 0 && data_ov004_02291610->count != 1))
                        func_ov004_021de280(scan.interval);
                    else
                        break;
                }
                if (i == scan.count) return Fail(params, 15);
                if (func_ov004_021dbecc(address, data_ov004_02291630.netmask, address) != 0) {
                    func_ov004_021dd590(12);
                    return Fail(params, 15);
                }
                func_ov004_021dd5f0();
                data_ov004_0220a294 = func_ov004_021dbdd0(2, 2, 0);
                if (data_ov004_0220a294 < 0) return Fail(params, 15);
                if (func_ov004_021dbdd8(data_ov004_0220a294, 0xffff, 1, &enable, 4) < 0) {
                    func_ov004_021dd590(11);
                    return Fail(params, 15);
                }
                func_ov004_021dbe5c(&local, 0, sizeof(local));
                local.family = 2;
                local.address = func_ov004_021dbd84(address);
                local.port = func_ov004_021dbd6c(0x5790);
                if (func_ov004_021dbdc4(data_ov004_0220a294, &local, 8) < 0) return Fail(params, 15);
            }
            state = next;
            continue;
        }
        state = next;
        if (failures > retry.count) {
            if (next == 0) func_ov004_021dd590(15);
            else if (next == 1) func_ov004_021dd590(16);
            else func_ov004_021dd590(17);
            result = -1;
            goto done;
        }
        func_ov004_021de280(retry.interval);
    }

done:
    if (data_ov004_0220a294 != -1) func_ov004_021dbdbc(data_ov004_0220a294);
    data_ov004_0220a294 = -1;
    if (func_ov004_021dbea0() != 0) return Fail(params, 15);
    if (result != 0) {
        switch (func_ov004_021dd584()) {
        case 15:
            result = 3;
            break;
        case 16:
            result = 4;
            break;
        case 17:
            result = 5;
            break;
        case 20:
            result = 7;
            break;
        case 21:
            result = 8;
            break;
        default:
            result = 15;
            break;
        }
        return Fail(params, result);
    }
    if (func_ov004_021dd374(params) != 0) return Fail(params, 6);
    return 0;
}
