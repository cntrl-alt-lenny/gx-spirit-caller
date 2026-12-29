#include "../game/peer_socket.h"

void Gt2_WriteBigEndian16(char *p, int idx, int hw) {
    p[idx]     = (char)(hw >> 8);
    p[idx + 1] = (char)hw;
}
