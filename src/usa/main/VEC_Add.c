typedef struct {
    int x, y, z;
} v3i_t;

void VEC_Add(v3i_t *a, v3i_t *b, v3i_t *result) {
    result->x = a->x + b->x;
    result->y = a->y + b->y;
    result->z = a->z + b->z;
}
