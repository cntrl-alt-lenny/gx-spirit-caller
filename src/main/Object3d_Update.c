typedef struct {
    signed int on : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, loop : 1, done : 1, rest : 25;
} Flags;

typedef struct {
    signed int on : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, loop : 1, value : 16, done : 1, rest : 9;
} AnimFlags;

typedef struct {
    signed int q : 10, value : 10, rest : 12;
} TileValue;

typedef struct {
    Flags flags;
    TileValue values[13];
} TileEntry;

typedef struct {
    unsigned short width, height;
} Cell;

typedef struct {
    unsigned int count;
    char pad[8];
    Cell **cells;
} TileGroup;

typedef struct {
    unsigned int count;
    TileGroup **groups;
} TileData;

typedef struct {
    unsigned int count;
    char pad[8];
    unsigned short *lengths;
} Anim;

typedef struct {
    unsigned int count;
    int pad;
    Anim **anims;
} AnimGroup;

typedef struct {
    unsigned int count;
    AnimGroup **groups;
} AnimData;

typedef struct {
    short tick, index;
} AnimValue;

typedef struct {
    AnimFlags flags;
    AnimValue values[5];
} AnimEntry;

typedef struct {
    int pad;
    unsigned short count, length;
    int pad8;
    unsigned short *lengths;
} TrackB;

typedef struct {
    int pad;
    unsigned short count, length;
    int pad8, padc;
    unsigned short *lengths;
} TrackA;

typedef struct {
    unsigned int count;
    TrackA **tracks;
} TrackDataA;

typedef struct {
    unsigned int count;
    TrackB **tracks;
} TrackDataB;

typedef struct {
    signed int index : 10, previous : 10, tick : 10, rest : 2;
} TrackValue;

typedef struct {
    signed int on : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, loop : 1, done : 1, rest : 25;
    TrackValue pos;
} TrackEntry;

typedef struct Object3d {
    char pad0[0x60];
    unsigned int f0 : 1, disabled : 1, f2 : 1, reset : 1, rest : 28;
    char pad64[0x1c];
    int *simple;
    struct SimpleFlags {
        signed int on : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, loop : 1, value : 16, rest84 : 10;
    } simpleFlags;
    AnimData *animdata;
    AnimEntry *animentries;
    TileData *tiledata;
    TileEntry *tileentries;
    TrackDataA *trackdataA;
    int pad9c;
    TrackEntry *trackentriesA;
    TrackDataB *trackdataB;
    TrackEntry *trackentriesB;
    char padac[0x1d0];
    struct Object3d *parent;
    int end;
} Object3d;

typedef Object3d Obj_0200dd58;
extern void Object3d_ProcessRemoval(Obj_0200dd58 *object);
extern int Object3d_SetMatrixAnimationMode(Object3d *object, unsigned int mode, unsigned int val, int flag);
extern int Object3d_SetColourAnimationMode(Object3d *object, unsigned int mode, int val, int flag);
extern int Object3d_SetTextureFrameMode(Object3d *object, unsigned int mode, int val, int flag);
extern int Object3d_SetVisibilityFrameMode(Object3d *object, unsigned int mode, int val, int flag);
extern struct {
    char pad[12];
    int count;
    int pad10;
    Object3d *objects;
} gObject3dState;

void Object3d_Update(void) {
    int n, j;
    unsigned int i;

    for (n = 0; n < gObject3dState.count; n++) {
        Object3d *object = &gObject3dState.objects[n];

        if (object->reset) {
            Object3d_ProcessRemoval(object);
        }
        if ((object->parent && object->parent->disabled) || object->disabled) {
            continue;
        }
        Object3d_SetColourAnimationMode(object, 7, 0, -1);
        Object3d_SetMatrixAnimationMode(object, 7, 0, -1);
        Object3d_SetTextureFrameMode(object, 7, 0, -1);
        Object3d_SetVisibilityFrameMode(object, 7, 0, -1);
        if (object->simple && object->simpleFlags.on) {
            struct SimpleFlags *s = &object->simpleFlags;
            int old = s->value;
            int count = *object->simple;

            if (s->b1 || s->b3) {
                s->value++;
                if (s->value >= count) {
                    if (s->loop) {
                        s->value = 0;
                    } else {
                        s->value = old;
                    }
                }
            } else if (s->b2 || s->b4) {
                s->value--;
                if (s->value < 0) {
                    if (s->loop) {
                        s->value = count - 1;
                    } else {
                        s->value = old;
                    }
                }
            }
            if (s->b3 || s->b4) {
                s->b1 = 0;
                s->b2 = 0;
                s->b3 = 0;
                s->b4 = 0;
            }
        }
        if (object->tiledata) {
            for (i = 0; i < object->tiledata->count; i++) {
                TileEntry *e = &object->tileentries[i];
                TileGroup *g = object->tiledata->groups[i];

                if (g && g->count && !e->flags.done) {
                    for (j = 0; j < 13; j++) {
                        Cell *c = g->cells[j];
                        int old = e->values[j].value;

                        if (e->flags.b1 || e->flags.b3) {
                            e->values[j].value++;
                        }
                        if (e->flags.b2 || e->flags.b4) {
                            e->values[j].value--;
                        }
                        if (e->values[j].value < 0) {
                            if (e->flags.loop) {
                                e->values[j].value = c->width * c->height - 1;
                            } else {
                                e->values[j].value = old;
                            }
                        }
                        if (e->values[j].value >= c->width * c->height) {
                            if (e->flags.loop) {
                                e->values[j].value = 0;
                            } else {
                                e->values[j].value = old;
                            }
                        }
                    }
                    e->flags.done = 1;
                    if (e->flags.b3) {
                        e->flags.b3 = 0;
                        e->flags.b1 = 0;
                        e->flags.b4 = 0;
                        e->flags.b2 = 0;
                    }
                    if (e->flags.b4) {
                        e->flags.b3 = 0;
                        e->flags.b1 = 0;
                        e->flags.b4 = 0;
                        e->flags.b2 = 0;
                    }
                }
            }
        }
        if (object->animdata) {
            AnimGroup **groups = object->animdata->groups;

            if (!groups) {
                continue;
            }
            for (i = 0; i < object->animdata->count; i++) {
                AnimEntry *e = &object->animentries[i];

                if (groups[i] && groups[i]->count && !e->flags.done && e->flags.on) {
                    for (j = 0; j < 5; j++) {
                        if (e->flags.b1 || e->flags.b3) {
                            short tick = e->values[j].tick;
                            short index = e->values[j].index;

                            e->values[j].tick++;
                            if (e->values[j].tick >=
                                groups[i]->anims[j]->lengths[e->values[j].index]) {
                                e->values[j].tick = 0;
                                e->values[j].index++;
                                if (e->values[j].index >= groups[i]->anims[j]->count) {
                                    if (e->flags.loop) {
                                        e->values[j].index = 0;
                                    } else {
                                        e->values[j].tick = tick;
                                        e->values[j].index = index;
                                    }
                                }
                            }
                        } else if (e->flags.b2 || e->flags.b4) {
                            int wrapped = 0;
                            short tick = e->values[j].tick;
                            short index = e->values[j].index;

                            e->values[j].tick--;
                            if (e->values[j].tick < 0) {
                                e->values[j].index--;
                                if (e->values[j].index < 0) {
                                    wrapped = 1;
                                    e->values[j].index = groups[i]->anims[j]->count - 1;
                                }
                                e->values[j].tick =
                                    groups[i]->anims[j]->lengths[e->values[j].index] - 1;
                                if (!e->flags.loop && wrapped) {
                                    e->values[j].tick = tick;
                                    e->values[j].index = index;
                                }
                            }
                        }
                    }
                    e->flags.done = 1;
                    if (e->flags.b3 || e->flags.b4) {
                        e->flags.b3 = 0;
                        e->flags.b4 = 0;
                        e->flags.b1 = 0;
                        e->flags.b2 = 0;
                    }
                }
            }
        }
        if (object->trackdataA) {
            for (i = 0; i < object->trackdataA->count; i++) {
                TrackA *t = object->trackdataA->tracks[i];
                TrackEntry *e = &object->trackentriesA[i];

                if (e->on && !e->done) {
                    if (t) {
                        TrackValue *pos = &e->pos;

                        if (e->b1 || e->b3) {
                            int limit;

                            pos->tick++;
                            if (pos->index < t->count - 1) {
                                limit = t->lengths[pos->index + 1];
                            } else {
                                limit = t->length;
                            }
                            if (pos->tick >= limit) {
                                pos->index++;
                                pos->previous = 0;
                                if (pos->index >= t->count) {
                                    pos->index = t->count - 1;
                                    if (e->loop) {
                                        pos->tick = 0;
                                        pos->index = 0;
                                    } else {
                                        pos->tick--;
                                    }
                                }
                            }
                        } else if (e->b2 || e->b4) {
                            int limit;

                            pos->previous--;
                            pos->tick--;
                            if (pos->index > 0) {
                                limit = t->lengths[pos->index];
                            } else {
                                limit = 0;
                            }
                            if (pos->tick < limit) {
                                pos->index--;
                                if (pos->index < 0) {
                                    pos->index = 0;
                                    if (e->loop) {
                                        pos->tick = t->length;
                                        pos->index = t->count - 1;
                                    } else {
                                        pos->tick++;
                                    }
                                }
                                pos->previous = 0;
                            }
                        }
                    }
                    e->done = 1;
                    if (e->b3 || e->b4) {
                        e->b3 = 0;
                        e->b4 = 0;
                        e->b1 = 0;
                        e->b2 = 0;
                    }
                }
            }
        }
        if (object->trackdataB) {
            TrackB *t;
            unsigned int i;

            for (i = 0; i < object->trackdataB->count; i++) {
                t = object->trackdataB->tracks[i];
                TrackEntry *e = &object->trackentriesB[i];

                if (e->on && !e->done) {
                    if (t) {
                        TrackValue *pos = &e->pos;

                        if (e->b1 || e->b3) {
                            int limit;

                            pos->tick++;
                            if (pos->index < t->count - 1) {
                                limit = t->lengths[pos->index + 1];
                            } else {
                                limit = t->length;
                            }
                            if (pos->tick >= limit) {
                                pos->index++;
                                pos->previous = 0;
                                if (pos->index >= t->count) {
                                    pos->index = t->count - 1;
                                    if (e->loop) {
                                        pos->tick = 0;
                                        pos->index = 0;
                                    } else {
                                        pos->tick--;
                                    }
                                }
                            }
                        } else if (e->b2 || e->b4) {
                            int limit;

                            pos->previous--;
                            pos->tick--;
                            if (pos->index > 0) {
                                limit = t->lengths[pos->index];
                            } else {
                                limit = 0;
                            }
                            if (pos->tick < limit) {
                                pos->index--;
                                if (pos->index < 0) {
                                    pos->index = 0;
                                    if (e->loop) {
                                        pos->tick = t->length;
                                        pos->index = t->count - 1;
                                    } else {
                                        pos->tick++;
                                    }
                                }
                                pos->previous = 0;
                            }
                        }
                    }
                    e->done = 1;
                    if (e->b3 || e->b4) {
                        e->b3 = 0;
                        e->b4 = 0;
                        e->b1 = 0;
                        e->b2 = 0;
                    }
                }
            }
        }
    }
}
