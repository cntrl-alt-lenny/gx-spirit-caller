/* Each channel loops independently. The track gives the step, period and first sample. */
typedef unsigned short u16;
typedef struct Track {
    u16 pad;
    u16 step0, period0, start0, step1, period1, start1, step2, period2, start2;
    u16 step3, period3, start3, step4, period4, start4, step5, period5, start5;
    u16 step6, period6, start6, step7, period7, start7, step8, period8, start8;
} Track;

typedef struct Data {
    int pad;
    int *t0, *t1, *t2;
    int pad10;
    Track *tracks;
} Data;

typedef struct Object {
    char pad[0x80];
    Data *data;
} Object;

typedef struct Output {
    char pad[0x48];
    int x, y, z;
    u16 a, b, c;
    int d, e, f;
} Output;

void Object3d_SampleNodeTransform(Object *obj, int index, int frame, Output *out) {
    Track *track;
    Data *data = obj->data;

    track = &data->tracks[index];
    out->x = data->t0[track->start0 + frame * track->step0 % track->period0];
    out->y = data->t0[track->start1 + frame * track->step1 % track->period1];
    out->z = data->t0[track->start2 + frame * track->step2 % track->period2];
    out->a = data->t1[track->start3 + frame * track->step3 % track->period3];
    out->b = data->t1[track->start4 + frame * track->step4 % track->period4];
    out->c = data->t1[track->start5 + frame * track->step5 % track->period5];
    out->d = data->t2[track->start6 + frame * track->step6 % track->period6];
    out->e = data->t2[track->start7 + frame * track->step7 % track->period7];
    out->f = data->t2[track->start8 + frame * track->step8 % track->period8];
}
