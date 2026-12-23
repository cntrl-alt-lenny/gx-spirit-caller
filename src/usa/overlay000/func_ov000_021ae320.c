typedef struct {
    unsigned int low : 12;
    unsigned int value : 4;
    unsigned int high : 16;
} Field;
typedef struct {
    char pad[0x2a4];
    unsigned int flags;
    Field selection;
} State;
extern State data_ov000_021c74ac;
extern void func_ov000_021ae404(unsigned int value);
void func_ov000_021ae320(unsigned int value) {
    data_ov000_021c74ac.selection.value = value;
    data_ov000_021c74ac.flags = (data_ov000_021c74ac.flags & 0xffe01fff) | 0x2000;
    func_ov000_021ae404(data_ov000_021c74ac.selection.value);
}
