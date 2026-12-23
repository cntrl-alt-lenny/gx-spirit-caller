#pragma thumb on
#include "ov004_aoss.h"

static inline int Fail(AossParams *params, int result) {
    params->result = result;
    func_ov004_021dd3dc();
    return -1;
}

/* The whole set-up: finds and joins the access point's set-up network, then
 * exchanges the three requests with it, joining again whenever the answer
 * brought a new address. The result goes to params->result. */
int func_ov004_021dd434(AossParams *params) {
    AossAttempts scan = data_ov004_0220a038;
    AossAttempts retry = {0, 0};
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

    func_ov004_021dbc48(ids, 0, sizeof(ids));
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

    func_ov004_021dd388(params);
    if ((data_ov004_022913d0.wanted & 1) != 1) {
        func_ov004_021dd37c(19);
        return Fail(params, 15);
    }
    i = 0;
    func_ov004_021dcff8(0);
    for (;; i++) {
        if (data_ov004_022913a8 != 0) {
            func_ov004_021de028(data_ov004_022913a8);
            data_ov004_022913a8 = 0;
        }
        if (func_ov004_021de258(&data_ov004_022913a8) == -1) return Fail(params, 15);
        found = func_ov004_021dd0b4(data_ov004_022913a8);
        if (found == 4) return Fail(params, 2);
        if (found == 0) break;
        if (i >= scan.count) return Fail(params, 1);
        func_ov004_021de06c(scan.interval);
    }
    func_ov004_021dcff8(1);
    func_ov004_021dbc48(&join, 0, sizeof(join));
    if (func_ov004_021dd068(&join) != 0) return Fail(params, 15);
    data_ov004_022913b0 = func_ov004_021de03c(sizeof(AossScanList));
    if (data_ov004_022913b0 == 0) return Fail(params, 15);
    func_ov004_021dbc48(data_ov004_022913b0, 0, sizeof(AossScanList));
    for (i = 0; i < scan.count; i++) {
        result = func_ov004_021de074(&join, data_ov004_022913b0);
        if (result == -1) return Fail(params, 15);
        if (result != 0 || (result == 0 && data_ov004_022913b0->count != 1))
            func_ov004_021de06c(scan.interval);
        else
            break;
    }
    if (i == scan.count) return Fail(params, 15);
    if (func_ov004_021dbcb8(0xc0a80b65, 0xffffff00, 0xc0a80b65) != 0) {
        func_ov004_021dd37c(12);
        return Fail(params, 15);
    }
    func_ov004_021dd3dc();
    func_ov004_021dd030(3, ids, params->mac);
    data_ov004_0220a034 = func_ov004_021dbbbc(2, 2, 0);
    if (data_ov004_0220a034 < 0) return Fail(params, 15);
    if (func_ov004_021dbbc4(data_ov004_0220a034, 0xffff, 1, &enable, 4) < 0) {
        func_ov004_021dd37c(11);
        return Fail(params, 15);
    }
    func_ov004_021dbc48(&local, 0, sizeof(local));
    local.family = 2;
    local.address = func_ov004_021dbb70(0xc0a80b65);
    local.port = func_ov004_021dbb58(0x5790);
    if (func_ov004_021dbbb0(data_ov004_0220a034, &local, 8) < 0) return Fail(params, 15);

    for (;;) {
        packet = data_ov004_022913b8;
        func_ov004_021dbc48(&peer, 0, sizeof(peer));
        peer.ownAddress = 0xc0a80b65;
        peer.address = 0xc0a80b01;
        for (;;) {
            if (state == 1 && data_ov004_022913d0.joined != 1) {
                if (data_ov004_0220a034 != -1) func_ov004_021dbba8(data_ov004_0220a034);
                data_ov004_0220a034 = -1;
                if (func_ov004_021dbc8c() != 0) return Fail(params, 15);
                data_ov004_022913a8 = func_ov004_021de03c(sizeof(AossScanList));
                if (data_ov004_022913a8 == 0) return Fail(params, 15);
                for (;; i++) {
                    if (data_ov004_022913a8 != 0) {
                        func_ov004_021de028(data_ov004_022913a8);
                        data_ov004_022913a8 = 0;
                    }
                    result = func_ov004_021de258(&data_ov004_022913a8);
                    if (result == -1) return Fail(params, 15);
                    found = func_ov004_021dd0b4(data_ov004_022913a8);
                    if (found == 4) return Fail(params, 2);
                    if (found == 0) break;
                    if (i >= scan.count) return Fail(params, 1);
                    func_ov004_021de06c(scan.interval);
                }
                if (result == -1) return Fail(params, 15);
                data_ov004_022913b0 = func_ov004_021de03c(sizeof(AossScanList));
                if (data_ov004_022913b0 == 0) return Fail(params, 15);
                func_ov004_021dbc48(data_ov004_022913b0, 0, sizeof(AossScanList));
                for (i = 0; i < scan.count; i++) {
                    result = func_ov004_021de074(&join, data_ov004_022913b0);
                    if (result == -1) return Fail(params, 15);
                    if (result != 0 || (result == 0 && data_ov004_022913b0->count != 1))
                        func_ov004_021de06c(scan.interval);
                    else
                        break;
                }
                if (i == scan.count) return Fail(params, 15);
                address = func_ov004_021dd414(data_ov004_022913d0.address, data_ov004_022913d0.netmask);
                if (func_ov004_021dbcb8(address, data_ov004_022913d0.netmask, address) != 0) {
                    func_ov004_021dd37c(12);
                    return Fail(params, 15);
                }
                data_ov004_022913d0.joined = 1;
                func_ov004_021dd3dc();
                data_ov004_0220a034 = func_ov004_021dbbbc(2, 2, 0);
                if (data_ov004_0220a034 < 0) return Fail(params, 15);
                if (func_ov004_021dbbc4(data_ov004_0220a034, 0xffff, 1, &enable, 4) < 0) {
                    func_ov004_021dd37c(11);
                    return Fail(params, 15);
                }
                func_ov004_021dbc48(&local, 0, sizeof(local));
                local.family = 2;
                local.address = func_ov004_021dbb70(address);
                local.port = func_ov004_021dbb58(0x5790);
                if (func_ov004_021dbbb0(data_ov004_0220a034, &local, 8) < 0) return Fail(params, 15);
            }
            if (func_ov004_021dc5a8(state, &peer, ids, data_ov004_0220a034) == -1) {
                func_ov004_021dd37c(state + 0x1000);
                return Fail(params, 15);
            }
            func_ov004_021dbc48(packet, 0, sizeof(AossPacket));
            func_ov004_021dba6c(&poll);
            func_ov004_021dba64(data_ov004_0220a034, &poll);
            timeval.seconds = timeout / 1000;
            timeval.microseconds = timeout % 1000 * 1000;
            if (func_ov004_021dbbe0(data_ov004_0220a034 + 1, &poll, 0, 0, &timeval) > 0) break;
            failures++;
            if (failures > retry.count) {
                if (state == 0) func_ov004_021dd37c(15);
                else if (state == 1) func_ov004_021dd37c(16);
                else func_ov004_021dd37c(17);
                result = -1;
                goto done;
            }
            func_ov004_021de06c(retry.interval);
        }
        fromLength = 8;
        length = func_ov004_021dbc2c(data_ov004_0220a034, packet->data, 1500, 0, &from, &fromLength);
        packet->socket = data_ov004_0220a034;
        packet->length = func_ov004_021dbb08(length);
        next = func_ov004_021dcf3c(state, packet, &failures, ids, data_ov004_0220a034);
        if (next == 100) {
            result = 0;
            break;
        }
        if (next == -1) {
            result = -1;
            break;
        }
        if (state != next) {
            if (next == 2) {
                if (data_ov004_0220a034 != -1) func_ov004_021dbba8(data_ov004_0220a034);
                data_ov004_0220a034 = -1;
                if (func_ov004_021dbc8c() != 0) return Fail(params, 15);
                i = 0;
                func_ov004_021dcff8(4);
                for (;; i++) {
                    if (data_ov004_022913a8 != 0) {
                        func_ov004_021de028(data_ov004_022913a8);
                        data_ov004_022913a8 = 0;
                    }
                    if (func_ov004_021de258(&data_ov004_022913a8) == -1) return Fail(params, 15);
                    found = func_ov004_021dd0b4(data_ov004_022913a8);
                    if (found == 4) return Fail(params, 2);
                    if (found == 0) break;
                    if (i >= scan.count) return Fail(params, 1);
                    func_ov004_021de06c(scan.interval);
                }
                data_ov004_022913b0 = func_ov004_021de03c(sizeof(AossScanList));
                if (data_ov004_022913b0 == 0) return Fail(params, 15);
                func_ov004_021dbc48(data_ov004_022913b0, 0, sizeof(AossScanList));
                for (i = 0; i < scan.count; i++) {
                    result = func_ov004_021de074(&join, data_ov004_022913b0);
                    if (result == -1) return Fail(params, 15);
                    if (result != 0 || (result == 0 && data_ov004_022913b0->count != 1))
                        func_ov004_021de06c(scan.interval);
                    else
                        break;
                }
                if (i == scan.count) return Fail(params, 15);
                if (func_ov004_021dbcb8(address, data_ov004_022913d0.netmask, address) != 0) {
                    func_ov004_021dd37c(12);
                    return Fail(params, 15);
                }
                func_ov004_021dd3dc();
                data_ov004_0220a034 = func_ov004_021dbbbc(2, 2, 0);
                if (data_ov004_0220a034 < 0) return Fail(params, 15);
                if (func_ov004_021dbbc4(data_ov004_0220a034, 0xffff, 1, &enable, 4) < 0) {
                    func_ov004_021dd37c(11);
                    return Fail(params, 15);
                }
                func_ov004_021dbc48(&local, 0, sizeof(local));
                local.family = 2;
                local.address = func_ov004_021dbb70(address);
                local.port = func_ov004_021dbb58(0x5790);
                if (func_ov004_021dbbb0(data_ov004_0220a034, &local, 8) < 0) return Fail(params, 15);
            }
            state = next;
            continue;
        }
        state = next;
        if (failures > retry.count) {
            if (next == 0) func_ov004_021dd37c(15);
            else if (next == 1) func_ov004_021dd37c(16);
            else func_ov004_021dd37c(17);
            result = -1;
            break;
        }
        func_ov004_021de06c(retry.interval);
    }

done:
    if (data_ov004_0220a034 != -1) func_ov004_021dbba8(data_ov004_0220a034);
    data_ov004_0220a034 = -1;
    if (func_ov004_021dbc8c() != 0) return Fail(params, 15);
    if (result != 0) {
        switch (func_ov004_021dd370()) {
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
    if (func_ov004_021dd160(params) != 0) return Fail(params, 6);
    return 0;
}
