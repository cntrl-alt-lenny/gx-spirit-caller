struct QueueState { int pad[3]; volatile unsigned int count; };
extern struct QueueState data_ov002_022cdb98;
struct CardWord { unsigned int bits; };
extern struct CardWord data_ov002_022cdba8[];
extern unsigned short data_ov002_022cdfa8[];
extern char data_ov002_022cf0bc[];
extern char data_ov002_022cf1ac[];
extern char data_ov002_022cf2ec[];
extern char data_ov002_022cf42c[];
extern char data_ov002_022cf4a4[];
extern char data_ov002_022cf65c[];
void func_ov002_02253370(int player, int kind, int idx) {
    struct CardWord value;
    unsigned int index;

    switch (kind) {
    case 12:
        value = ((struct CardWord *)(data_ov002_022cf42c + (player & 1) * 0x868))[idx];
        index = data_ov002_022cdb98.count;
        data_ov002_022cdba8[index] = value;
        data_ov002_022cdfa8[data_ov002_022cdb98.count] = 12;
        break;
    case 13:
        value = ((struct CardWord *)(data_ov002_022cf2ec + (player & 1) * 0x868))[idx];
        index = data_ov002_022cdb98.count;
        data_ov002_022cdba8[index] = value;
        data_ov002_022cdfa8[data_ov002_022cdb98.count] = 13;
        break;
    case 14:
        value = ((struct CardWord *)(data_ov002_022cf4a4 + (player & 1) * 0x868))[idx];
        index = data_ov002_022cdb98.count;
        data_ov002_022cdba8[index] = value;
        data_ov002_022cdfa8[data_ov002_022cdb98.count] = 14;
        break;
    case 15:
        value = ((struct CardWord *)(data_ov002_022cf65c + (player & 1) * 0x868))[idx];
        index = data_ov002_022cdb98.count;
        data_ov002_022cdba8[index] = value;
        data_ov002_022cdfa8[data_ov002_022cdb98.count] = 15;
        break;
    case 11:
        value = ((struct CardWord *)(data_ov002_022cf1ac + (player & 1) * 0x868))[idx];
        index = data_ov002_022cdb98.count;
        data_ov002_022cdba8[index] = value;
        data_ov002_022cdfa8[data_ov002_022cdb98.count] = 11;
        break;
    default:
        value = *(struct CardWord *)(data_ov002_022cf0bc + (player & 1) * 0x868 + kind * 20);
        index = data_ov002_022cdb98.count;
        data_ov002_022cdba8[index] = value;
        data_ov002_022cdfa8[data_ov002_022cdb98.count] = kind;
        break;
    }
    data_ov002_022cdb98.count += data_ov002_022cdb98.count < 255 ? 1 : 0;
}
















