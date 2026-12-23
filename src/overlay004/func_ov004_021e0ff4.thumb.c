#pragma thumb on
#include "ov004_warp.h"

#define PACKET_SIZE 0x800

/* The whole set-up, one step every half second: finds the access point, joins its
 * network and exchanges the messages. Returns 1, or the error below 0. */
int func_ov004_021e0ff4(void) {
    int socket = 0;
    int result = -5;
    u32 sentAt = 0;
    int tries = 0;
    int done = 0;
    WarpSockaddr local;
    WarpSockaddr from;
    int type;
    int length;
    u32 now;
    u8 *value;
    data_ov004_022925ac = 1;
    while (!done && data_ov004_022925a0 == 0) {
        func_02091768(500);
        switch (data_ov004_022925ac) {
        case 1:         /* find the access point */
            result = func_ov004_021e1e14();
            if (result != 1) {
                done = 1;
                break;
            }
            data_ov004_022925c8 = 3;
            func_ov004_021df114();
            data_ov004_022925ac = 2;
            break;
        case 2:         /* join its network */
            result = func_ov004_021e233c();
            if (result != 1) {
                done = 1;
                break;
            }
            data_ov004_022925ac = 3;
            break;
        case 3:         /* open the socket */
            socket = func_0206eecc(2, 2, 0);
            if (socket < 0) {
                result = -2;
                done = 1;
                break;
            }
            __builtin__clear(&local, sizeof(local));
            local.length = sizeof(local);
            local.family = 2;
            local.port = WARP_SWAP16(0xe601);
            local.address = 0;
            result = func_0206eea0(socket, &local);
            if (result < 0) {
                result = -2;
                done = 1;
                break;
            }
            data_ov004_022925ac = 4;
            break;
        case 4:         /* wait for the first message */
            if (func_ov004_021df42c() >= data_ov004_0220a348) {
                func_0206ecb4(socket);
                result = -3;
                done = 1;
                break;
            }
            from.length = sizeof(from);
            func_ov004_021e1840(&data_ov004_0229263c, &from);
            if (func_0206ed7c(socket, &data_ov004_022932c4, PACKET_SIZE, 4, &from) <= 0) break;
            if (func_ov004_021e1a70(&data_ov004_022932c4, &data_ov004_022925e0) == 0) break;
            data_ov004_0220a348 = func_ov004_021df42c() + 30000;
            data_ov004_022925ac = 5;
            data_ov004_022925c8 = 4;
            func_ov004_021df114();
            break;
        case 5:         /* answer it */
            data_ov004_022925a4 = func_ov004_021e196c(&data_ov004_022932c4);
            func_ov004_021e1da4(socket, &from, &data_ov004_022932c4, data_ov004_022925a4);
            sentAt = func_ov004_021df42c();
            data_ov004_022925ac = 6;
            break;
        case 6:         /* wait for the access point's half of the key */
            if (func_ov004_021df42c() >= data_ov004_0220a348) {
                func_0206ecb4(socket);
                result = -4;
                done = 1;
                break;
            }
            if (func_0206ed7c(socket, &data_ov004_022932c4, PACKET_SIZE, 4, &from) > 0
                && func_ov004_021e1a10(&data_ov004_022932c4, 3, (u8 *)&data_ov004_02292ac4,
                                       (u8 *)&data_ov004_0229263c) != 0) {
                value = func_ov004_021e1ca8(&data_ov004_02292ac4, &type, &length);
                if (type != 0x101) break;
                now = func_ov004_021df42c();
                __memcpy(data_ov004_02292664, value, 8);
                func_ov004_021df450(data_ov004_0229266c, &now, sizeof(now));
                tries = 0;
                data_ov004_022925ac = 7;
                data_ov004_022925c8 = 5;
                data_ov004_0220a348 = -1;
                func_ov004_021df114();
                break;
            }
            if (func_ov004_021df42c() >= sentAt + 1000) data_ov004_022925ac = 5;
            break;
        case 7:         /* send our half */
            data_ov004_022925c4 = func_ov004_021e1b50(&data_ov004_02292ac4, 0x102,
                                                      data_ov004_0229266c, 8);
            data_ov004_022925a4 = func_ov004_021e1be4(&data_ov004_022932c4, 4, &data_ov004_02292ac4,
                                                      data_ov004_022925c4,
                                                      (u8 *)&data_ov004_0229263c);
            func_ov004_021e1da4(socket, &from, &data_ov004_022932c4, data_ov004_022925a4);
            sentAt = func_ov004_021df42c();
            __builtin__clear(&data_ov004_02292870, sizeof(data_ov004_02292870));
            data_ov004_022925ac = 8;
            break;
        case 8:         /* wait for the settings */
            if (func_0206ed7c(socket, &data_ov004_022932c4, PACKET_SIZE, 4, &from) > 0
                && (data_ov004_022925c4 = func_ov004_021e1a10(&data_ov004_022932c4, 5,
                                                               (u8 *)&data_ov004_02292ac4,
                                                               data_ov004_02292664)) != 0
                && func_ov004_021e1674(&data_ov004_02292ac4) != 0) {
                if (data_ov004_02292870.settings.name[0] != 0) {
                    data_ov004_02292590 = 1;
                } else {
                    data_ov004_02292590 = 0;
                }
                tries = 0;
                data_ov004_022925ac = 9;
                break;
            }
            if (func_ov004_021df42c() >= sentAt + 1000) {
                tries++;
                if (tries >= 10) {
                    func_0206ecb4(socket);
                    result = -2;
                    done = 1;
                    break;
                }
                data_ov004_022925ac = 7;
            }
            break;
        case 9:         /* confirm them */
            data_ov004_022925c4 = func_ov004_021e1b50(&data_ov004_02292ac4, 0x301,
                                                      &data_ov004_02292590, 1);
            data_ov004_022925a4 = func_ov004_021e1be4(&data_ov004_022932c4, 6, &data_ov004_02292ac4,
                                                      data_ov004_022925c4, data_ov004_02292664);
            if (func_ov004_021e26dc() != 7) {
                sentAt = func_ov004_021df42c() + 1000;
                tries = 10;
                data_ov004_022925ac = 10;
                break;
            }
            func_ov004_021e1da4(socket, &from, &data_ov004_022932c4, data_ov004_022925a4);
            sentAt = func_ov004_021df42c();
            data_ov004_022925ac = 10;
            break;
        case 10:        /* confirm again until all tries are used, then hand the settings out */
            if (func_ov004_021df42c() >= sentAt + 1000) {
                tries++;
                if (tries >= 10) {
                    done = 1;
                    result = func_ov004_021e1410();
                    break;
                }
                data_ov004_022925ac = 9;
            }
            break;
        }
    }
    if (socket != 0) func_0206ecb4(socket);
    if (data_ov004_022925a0 != 0) result = -8;
    return result;
}
