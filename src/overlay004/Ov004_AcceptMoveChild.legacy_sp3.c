#include "ov004_wifi.h"

int Ov004_AcceptMoveChild(HostNotice *notice) {
    int index = Ov004_FindMbChild(notice->peerAddress);

    if (index == 0) {
        return 0;
    }
    gOv004_MoveWork->children[index - 1] = Ov004_GetMbChildInfo(index);
    return 1;
}
