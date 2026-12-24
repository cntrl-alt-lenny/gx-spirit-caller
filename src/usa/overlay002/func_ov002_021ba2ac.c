extern char data_ov002_022cf08c[];
extern unsigned int data_ov002_022cf09c[];
extern void Ov002_CopyCardWord(int *dst, const int *src);
int func_ov002_021ba2ac(int player, unsigned int index, int *out) {
    int offset = (player & 1) * 0x868;
    int *slot;
    if (index < *(unsigned int *)((char *)data_ov002_022cf09c + offset)) {
        slot = (int *)(data_ov002_022cf08c + offset + 0x260) + index;
        Ov002_CopyCardWord(out, slot);
        --*(unsigned int *)((char *)data_ov002_022cf09c + offset);
        if (index < *(unsigned int *)((char *)data_ov002_022cf09c + offset)) {
            do {
                Ov002_CopyCardWord((int *)(data_ov002_022cf08c + offset + 0x260) + index, (int *)(data_ov002_022cf08c + offset + 0x260) + (index + 1));
                ++index;

            } while (index < *(unsigned int *)(data_ov002_022cf08c + offset + 0x10));
        }
        return 1;
    }
    return 0;
}

