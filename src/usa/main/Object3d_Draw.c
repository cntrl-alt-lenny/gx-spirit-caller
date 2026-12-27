typedef struct {
    int m[12];
} Mtx;

typedef struct {
    int m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23;
} mtx33_t;
struct s_020115a8 {
    int a, z0, z1, z2, b, z3, z4, z5, c, z6, z7, z8;
};
struct M43 {
    int m[12];
};

typedef struct Object3d Object3d;
struct Object3d {
    char p0[0x34];
    int tx, ty, tz;
    unsigned short rx, ry, rz;
    char p46[2];
    int sx, sy, sz;
    void (*callback)(Object3d *, int);
    char p58[8];
    unsigned int enabled : 1, hidden : 1, active : 1, rest : 9, order : 1, rest2 : 19;
    char p64[0x18];
    unsigned int pbits : 21, group : 4, special : 1, rest3 : 6;
    int model;
    signed int flag : 1;
    unsigned int rest4 : 31;
    char p88[0x1f4];
    Object3d *parent;
    char p280[4];
};

typedef struct {
    char p[2];
    unsigned short field;
    char p4[8];
    int count;
    char p10[4];
    Object3d *objects;
} Global;

typedef struct {
    Mtx a, b;
    char p60[0x48];
    int enabled;
    char pac[4];
    void (*callback)(void *);
} Camera;

extern Global gObject3dState;
extern struct M43 data_02186a20;
extern void *Object3d_GetView(int index);
extern void Object3d_UpdateFade(void);
extern void Object3d_CopyMatrix(Mtx *src, Mtx *dst);
extern void Object3d_MultiplyMatrices(Mtx *, Mtx *, Mtx *dst);
extern void Object3d_MakeTranslationMatrix(mtx33_t *m, int tx, int ty, int tz);
extern void Object3d_MakeScaleMatrix(struct s_020115a8 * p, int v1, int v2, int v3);
extern void Object3d_MakeRotationX(int *m, int angle);
extern void Object3d_MakeRotationY(int *m, int angle);
extern void Object3d_MakeRotationZ(int *m, int angle);
extern void MTX_Concat43(struct M43 *left, struct M43 *right, struct M43 *out);
extern void Object3d_TransformNodes(Object3d *obj, int idx, Mtx *a, Mtx *b);
extern void Object3d_TransformAnimatedNodes(Object3d *obj, int idx, Mtx *a, Mtx *b);

void Object3d_Draw(void) {
    int group, i;
    Camera *camera;
    Object3d *object;
    Mtx a, b, temp, baseA, baseB;

    Object3d_GetView(0);
    Object3d_UpdateFade();
    gObject3dState.field = 0;
    for (group = 0; group < 2; group++) {
        camera = Object3d_GetView(group);
        if (camera->enabled) {
            if (camera->callback) {
                camera->callback(camera);
            }
            *(volatile int *)0x04000440 = 3;
            *(volatile int *)0x04000454 = 0;
            *(volatile int *)0x04000440 = 2;
            Object3d_CopyMatrix(&camera->a, &baseA);
            Object3d_CopyMatrix(&camera->b, &baseB);
            for (i = 0; i < gObject3dState.count; i++) {
                object = &gObject3dState.objects[i];
                if (object->group == group && (!object->parent || !object->parent->hidden) &&
                    !object->hidden && object->enabled && object->active) {
                    Object3d_CopyMatrix(&baseA, &a);
                    Object3d_CopyMatrix(&baseB, &b);
                    if (object->tx || object->ty || object->tz) {
                        Object3d_MakeTranslationMatrix((mtx33_t *)& temp, object->tx, object->ty, object->tz);
                        Object3d_MultiplyMatrices(&a, &temp, &a);
                    }
                    if (object->special) {
                        MTX_Concat43(&data_02186a20, (struct M43 *)& a, (struct M43 *)& a);
                    }
                    if (object->order) {
                        if (object->rx) {
                            Object3d_MakeRotationX(temp.m, object->rx);
                            Object3d_MultiplyMatrices(&a, &temp, &a);
                            Object3d_MultiplyMatrices(&b, &temp, &b);
                        }
                        if (object->ry) {
                            Object3d_MakeRotationY(temp.m, object->ry);
                            Object3d_MultiplyMatrices(&a, &temp, &a);
                            Object3d_MultiplyMatrices(&b, &temp, &b);
                        }
                        if (object->rz) {
                            Object3d_MakeRotationZ(temp.m, object->rz);
                            Object3d_MultiplyMatrices(&a, &temp, &a);
                            Object3d_MultiplyMatrices(&b, &temp, &b);
                        }
                    } else {
                        if (object->rz) {
                            Object3d_MakeRotationZ(temp.m, object->rz);
                            Object3d_MultiplyMatrices(&a, &temp, &a);
                            Object3d_MultiplyMatrices(&b, &temp, &b);
                        }
                        if (object->ry) {
                            Object3d_MakeRotationY(temp.m, object->ry);
                            Object3d_MultiplyMatrices(&a, &temp, &a);
                            Object3d_MultiplyMatrices(&b, &temp, &b);
                        }
                        if (object->rx) {
                            Object3d_MakeRotationX(temp.m, object->rx);
                            Object3d_MultiplyMatrices(&a, &temp, &a);
                            Object3d_MultiplyMatrices(&b, &temp, &b);
                        }
                    }
                    if (object->sx != 0x1000 || object->sy != 0x1000 || object->sz != 0x1000) {
                        Object3d_MakeScaleMatrix((struct s_020115a8 *)& temp, object->sx, object->sy,
                            object->sz);
                        Object3d_MultiplyMatrices(&a, &temp, &a);
                    }
                    if (object->model) {
                        if (object->flag) {
                            Object3d_TransformAnimatedNodes(object, 0, &a, &b);
                        }
                    } else {
                        Object3d_TransformNodes(object, 0, &a, &b);
                    }
                    object->callback(object, 0);
                }
            }
        }
    }
}
