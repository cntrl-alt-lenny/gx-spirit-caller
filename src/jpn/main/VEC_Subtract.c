typedef struct {
    int x, y, z;
} v3i_t;

void VEC_Subtract(v3i_t *left, v3i_t *right, v3i_t *result) {
    result->x = left->x - right->x;
    result->y = left->y - right->y;
    result->z = left->z - right->z;
}
