extern struct {
    char pad[0x2a4];
    unsigned int low:5, value:4, high:23;
} data_ov011_021d4000;
struct Coord { unsigned short value, next; };
struct CoordRow { struct Coord coords[8]; char pad[82]; };
struct IdRow { unsigned char entries[8]; char pad[106]; };
extern const struct CoordRow data_ov011_021d3374[];
extern const struct CoordRow data_ov011_021d3376[];
extern const struct IdRow data_ov011_021d3394[];
extern int func_ov011_021cd268(int arg0);
int func_ov011_021cd2d4(int arg0, int *x, int *y) {
    int area = data_ov011_021d4000.value - 1;
    int index = func_ov011_021cd268(arg0);
    if (index != -1) {
        *x = data_ov011_021d3374[area].coords[index].value << 12;
        *y = data_ov011_021d3376[area].coords[index].value << 12;
        return data_ov011_021d3394[area].entries[index];
    }
    return 0;
}
