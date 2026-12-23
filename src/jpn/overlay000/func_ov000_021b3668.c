typedef struct {
    int x, y, z;
} Vec3;

extern void func_ov000_021b41bc(void *path, const Vec3 *point, int duration);

void func_ov000_021b3668(void *path, Vec3 point, int duration) {
    func_ov000_021b41bc(path, &point, duration);
}
