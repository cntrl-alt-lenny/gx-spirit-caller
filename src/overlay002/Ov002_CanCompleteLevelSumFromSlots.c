struct ce288 {
    char pad[0x494];
    int head;
    unsigned short ring[128];
};
extern struct ce288 gOv002_Chain;

int Ov002_CanCompleteLevelSumFromSlots(int a, int b)
{
    int i;
    for (i = a; i >= 0; i--) {
        int v = gOv002_Chain.ring[(gOv002_Chain.head + i) & 0x7f];
        if (v < b) {
            if (i != 0 && Ov002_CanCompleteLevelSumFromSlots(i - 1, b - v)) return 1;
        } else if (v == b) {
            return 1;
        }
    }
    return b == 0;
}
