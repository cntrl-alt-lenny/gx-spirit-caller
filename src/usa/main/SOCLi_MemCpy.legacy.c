#include "../game/sockets.h"

int SOCLi_MemCpy(char *dst, int size, CommandPacket *packet) {
    int firstSize = packet->args.write.firstSize;
    int secondSize = packet->args.write.secondSize;

    if (firstSize > size) {
        firstSize = size;
        secondSize = 0;
    } else if (secondSize > size - firstSize) {
        secondSize = size - firstSize;
    }
    if (firstSize > 0) {
        MI_CpuCopyBytes(packet->args.write.first, dst, firstSize);
        packet->args.write.first += firstSize;
        packet->args.write.firstSize -= firstSize;
    }
    if (secondSize > 0) {
        MI_CpuCopyBytes(packet->args.write.second, dst + firstSize, secondSize);
        packet->args.write.second += secondSize;
        packet->args.write.secondSize -= secondSize;
    }
    return firstSize + secondSize;
}
