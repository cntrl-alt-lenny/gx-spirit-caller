struct Settings {
    unsigned int pad[10];
    unsigned int low : 12;
    unsigned int first : 8;
    unsigned int second : 8;
    unsigned int high : 4;
    unsigned int third : 5;
};
extern struct Settings data_ov000_021c74ac;
extern void func_ov000_021b0a4c(int, int, int);
void func_ov000_021af474(int a, int b, int c) {
    func_ov000_021b0a4c(a, b, c);
    data_ov000_021c74ac.first = (unsigned char)a;
    data_ov000_021c74ac.second = (unsigned char)b;
    data_ov000_021c74ac.third = (unsigned char)c;
}
