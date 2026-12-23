struct Settings {
    unsigned int pad0[2];
    int result;
    unsigned int pad1[7];
    unsigned int low : 12;
    unsigned int first : 8;
    unsigned int second : 8;
    unsigned int high : 4;
    unsigned int third : 5;
};
extern struct Settings data_ov000_021c74ac;
extern void func_ov000_021b10e4_unk(unsigned int, unsigned int, unsigned int, int, void *);
extern int func_02006bf0(void *, int, int);
void func_ov000_021af634(void) {
    char buffer[32];
    func_ov000_021b10e4_unk(data_ov000_021c74ac.first, data_ov000_021c74ac.second, data_ov000_021c74ac.third, 0, buffer);
    data_ov000_021c74ac.result = func_02006bf0(buffer, 4, 0);
}
