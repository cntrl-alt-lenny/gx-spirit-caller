typedef unsigned short u16;
typedef struct Track {
    u16 pad;
    u16 a0, b0, c0, a1, b1, c1, a2, b2, c2;
    u16 a3, b3, c3, a4, b4, c4, a5, b5, c5;
    u16 a6, b6, c6, a7, b7, c7, a8, b8, c8;
} Track;
typedef struct Data {
    int pad;
    int *t0, *t1, *t2;
    int pad10;
    Track *tracks;
} Data;
typedef struct Object { char pad[0x80]; Data *data; } Object;
typedef struct Output {
    char pad[0x48];
    int x, y, z;
    u16 a, b, c;
    int d, e, f;
} Output;
void func_0200bd74(Object *obj, int index, int frame, Output *out) {
    Track *track;
    Data *data = obj->data;
    track = &data->tracks[index];
    out->x = data->t0[track->c0 + frame * track->a0 % track->b0];
    out->y = data->t0[track->c1 + frame * track->a1 % track->b1];
    out->z = data->t0[track->c2 + frame * track->a2 % track->b2];
    out->a = data->t1[track->c3 + frame * track->a3 % track->b3];
    out->b = data->t1[track->c4 + frame * track->a4 % track->b4];
    out->c = data->t1[track->c5 + frame * track->a5 % track->b5];
    out->d = data->t2[track->c6 + frame * track->a6 % track->b6];
    out->e = data->t2[track->c7 + frame * track->a7 % track->b7];
    out->f = data->t2[track->c8 + frame * track->a8 % track->b8];
}
