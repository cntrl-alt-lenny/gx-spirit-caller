typedef unsigned char u8;
typedef struct { void (*fn)(void *, void *, int); int user; } Pair;
typedef struct { signed char *data; int unk4; int size; int used; } SendBuffer;
typedef struct { char *data; int size; int used; } Buffer;
typedef struct {
    char p0[0x198]; int f198; int f19c; int f1a0;
    char p1a4[0x274]; int f418; char p41c[0x50]; int f46c; int f470;
} Owner;
typedef struct {
    int kind; int socket; Buffer response; int unk14; SendBuffer send;
    char a28[0x1f]; char a47[0x15]; char a5c[0x33]; char a8f[0x1f]; char aae[0x1f]; char acd[0x1f]; char aec[0x44];
    int f130; int f134; int f138; int f13c; int done;
} Detail;
typedef struct Src { int kind; Detail *detail; int wait; Pair callback; int state; int f18; } Src;
typedef struct { int id; char a[0x1f]; char b[0x15]; char c[0x1f]; char d[0x1f]; char e[0x33]; } Entry;
typedef struct { int zero; int count; int status; Entry *entries; } Result;
typedef struct { int zero; char name[0x34]; int flag; } Flag;
typedef struct { int zero; char name[0x34]; int count; char **names; char **values; } List;
typedef struct { int id; char name[0x20]; int value; char text[0x100]; } Record;
typedef struct { int zero; int value; int count; Record *records; } Records;
typedef struct { int a; int b; } Numbers;
typedef struct { int zero; int count; Entry *entries; } Entries;
typedef struct { int zero; int count; char **names; } Names;

/* The original supplies only r0 to the free thunk. */
extern int func_02045364();
extern void *func_0204537c(void *p, int size);
extern int func_02045398(int a);
extern void func_020552b0(void *p);
extern int func_0205790c(void *ctx, int sock, SendBuffer *buf, int *out, int compact, char *name);
extern int func_02057a8c(int *ctx, int sock, Buffer *buf, int *out, int *done, char *name);
extern void func_02057fc4(void *a0, void *a1, int unused2);
extern int func_02057ffc(void *ctx, void *buf, char *s);
extern int func_020584b4(Owner **pp, Pair key, int a3, Src *src, int a5);
extern void func_02058560(Owner **pp, int arg, int kind);
extern int func_0205f7d0(void *pp, char *a, char *b, char *c, char *d, char *e, int f, int g, int h, int i, int j);
extern int func_0205ff4c(void *p, char *msg);
extern void func_0205ff60(int *a0, int a1, int a2);
extern int func_0205ff8c(int *ctx, char *text, int *offset, char *key, char *value);
extern int func_0206015c(int *ctx, int arg, int *status);
extern int func_02060250(char *line, char *key, char *out, int size);
extern int func_02060358(char **ctx, char *line, int check);
extern void func_0206043c(char *dst, char *src, int n);
extern void func_020a6c60(const char *expr, const char *file, const char *func, int line);
extern void *func_020a72e0(void *dst, int value, int size);
extern char *func_020aad04(char *dst, const char *src);
extern int func_020aae4c(const u8 *a, const u8 *b);
extern unsigned char *func_020aafd0(unsigned char *haystack, const unsigned char *needle);
extern int func_020acd0c(const char *s);

extern char data_02100d40[], data_02100d70[], data_02100d7c[], data_02100d80[];
extern char data_02100dac[], data_02100db8[], data_02100dc4[], data_02100dd0[];
extern char data_02100de0[], data_02100de8[], data_02100df8[], data_02100e00[];
extern char data_02100e0c[], data_02100e18[], data_02100e24[], data_02100e2c[];
extern char data_02100e34[], data_02100e3c[], data_02100e44[], data_02100e50[];
extern char data_02100e5c[], data_02100e64[], data_02100e70[], data_02100e7c[];
extern char data_02100e84[], data_02100e90[], data_02100ea0[], data_02100eb0[];
extern char data_02100eb4[], data_02100ec0[], data_02100ec8[], data_02100ef4[];
extern char data_02100efc[], data_02100f04[], data_02100f08[], data_02100f10[];
extern char data_02100f1c[], data_02100f28[], data_02100f34[], data_02100f3c[];
extern char data_02100f64[], data_02100f68[], data_02100f6c[], data_02100f74[];
extern char data_02100f7c[], data_02100f80[], data_02100f88[], data_02100f94[];
extern char data_02100f98[], data_02100fa0[], data_02100fa4[], data_02100fac[];
extern char data_02100fb4[], data_02100fb8[], data_02100fc0[], data_02100fc8[];
extern char data_02100fcc[], data_02100fd4[], data_0219e354[];

int func_0205db30(Owner **ctx, Src *req) {
    int searchDone;
    Owner *owner = *ctx;
    Detail *d = req->detail;
    Records *records;
    Entries *entriesResult;
    int entriesDone;
    int recordsDone;
    int inner;
    Entry *entry;
    int again;
    int r, status, pos;
    Pair cb;
    int received, sent;
    Pair cb8;
    Pair cb7;
    Pair cb6;
    Pair cb5;
    Pair cb4;
    Pair cb3;
    Pair cb2;
    char key[0x200], value[0x200];

    if (req->wait) again = 1;
    else again = 0;

    do {
        r = func_0205790c(ctx, d->socket, &d->send, &sent, 1, data_02100d7c);
        if (r != 0) return r;
        if (req->state == 1) {
            r = func_0206015c((int *)ctx, d->socket, &status);
            if (r != 0) return r;
            if (status == 4) {
                func_0205ff60((int *)ctx, 0xd01, (int)data_02100d80);
                func_02058560(ctx, 4, 0);
                return 4;
            }
            if (status == 3) {
                if (d->kind == 1) {
                    func_02057ffc(ctx, &d->send, data_02100dac);
                    func_02057ffc(ctx, &d->send, data_02100db8);
                    func_02057fc4(ctx, &d->send, owner->f198);
                    func_02057ffc(ctx, &d->send, data_02100dc4);
                    func_02057fc4(ctx, &d->send, owner->f1a0);
                    func_02057ffc(ctx, &d->send, data_02100dd0);
                    func_02057fc4(ctx, &d->send, owner->f470);
                    if (d->a28[0] != 0) {
                        func_02057ffc(ctx, &d->send, data_02100de0);
                        func_02057ffc(ctx, &d->send, d->a28);
                    }
                    if (d->a47[0] != 0) {
                        func_02057ffc(ctx, &d->send, data_02100de8);
                        func_02057ffc(ctx, &d->send, d->a47);
                    }
                    if (d->a5c[0] != 0) {
                        func_02057ffc(ctx, &d->send, data_02100df8);
                        func_02057ffc(ctx, &d->send, d->a5c);
                    }
                    if (d->a8f[0] != 0) {
                        func_02057ffc(ctx, &d->send, data_02100e00);
                        func_02057ffc(ctx, &d->send, d->a8f);
                    }
                    if (d->aae[0] != 0) {
                        func_02057ffc(ctx, &d->send, data_02100e0c);
                        func_02057ffc(ctx, &d->send, d->aae);
                    }
                    if (d->f130 != 0) {
                        func_02057ffc(ctx, &d->send, data_02100e18);
                        func_02057fc4(ctx, &d->send, d->f130);
                    }
                    if (d->f134 > 0) {
                        func_02057ffc(ctx, &d->send, data_02100e24);
                        func_02057fc4(ctx, &d->send, d->f134);
                    }
                } else if (d->kind == 2) {
                    func_02057ffc(ctx, &d->send, data_02100e2c);
                    func_02057ffc(ctx, &d->send, data_02100df8);
                    func_02057ffc(ctx, &d->send, d->a5c);
                } else if (d->kind == 3) {
                    func_02057ffc(ctx, &d->send, data_02100e34);
                    func_02057ffc(ctx, &d->send, data_02100df8);
                    func_02057ffc(ctx, &d->send, d->a5c);
                    func_02057ffc(ctx, &d->send, data_02100e3c);
                    func_02057ffc(ctx, &d->send, d->acd);
                    func_02057ffc(ctx, &d->send, data_02100dd0);
                    func_02057fc4(ctx, &d->send, owner->f470);
                } else if (d->kind == 4) {
                    func_02057ffc(ctx, &d->send, data_02100e44);
                    func_02057ffc(ctx, &d->send, data_02100db8);
                    func_02057fc4(ctx, &d->send, owner->f198);
                    func_02057ffc(ctx, &d->send, data_02100dc4);
                    func_02057fc4(ctx, &d->send, owner->f1a0);
                    func_02057ffc(ctx, &d->send, data_02100e50);
                    func_02057fc4(ctx, &d->send, d->f138);
                } else if (d->kind == 5) {
                    func_02057ffc(ctx, &d->send, data_02100e5c);
                    func_02057ffc(ctx, &d->send, data_02100de0);
                    func_02057ffc(ctx, &d->send, d->a28);
                    func_02057ffc(ctx, &d->send, data_02100df8);
                    func_02057ffc(ctx, &d->send, d->a5c);
                    func_02057ffc(ctx, &d->send, data_02100e3c);
                    func_02057ffc(ctx, &d->send, d->acd);
                } else if (d->kind == 6) {
                    func_02057ffc(ctx, &d->send, data_02100e64);
                    func_02057ffc(ctx, &d->send, data_02100de0);
                    func_02057ffc(ctx, &d->send, d->a28);
                    func_02057ffc(ctx, &d->send, data_02100df8);
                    func_02057ffc(ctx, &d->send, d->a5c);
                    func_02057ffc(ctx, &d->send, data_02100e3c);
                    func_02057ffc(ctx, &d->send, d->acd);
                    func_02057ffc(ctx, &d->send, data_02100e70);
                    func_02057fc4(ctx, &d->send, owner->f46c);
                    func_02057ffc(ctx, &d->send, data_02100dd0);
                    func_02057fc4(ctx, &d->send, owner->f470);
                    func_02057ffc(ctx, &d->send, data_02100de8);
                    func_02057ffc(ctx, &d->send, d->a47);
                    if (d->aec[0] != 0) {
                        func_02057ffc(ctx, &d->send, data_02100e7c);
                        func_02057ffc(ctx, &d->send, d->aec);
                    }
                } else if (d->kind == 7) {
                    func_02057ffc(ctx, &d->send, data_02100e84);
                    func_02057ffc(ctx, &d->send, data_02100db8);
                    func_02057fc4(ctx, &d->send, owner->f198);
                    func_02057ffc(ctx, &d->send, data_02100dc4);
                    func_02057fc4(ctx, &d->send, owner->f1a0);
                    func_02057ffc(ctx, &d->send, data_02100dd0);
                    func_02057fc4(ctx, &d->send, owner->f470);
                } else if (d->kind == 8) {
                    func_02057ffc(ctx, &d->send, data_02100e90);
                    func_02057ffc(ctx, &d->send, data_02100ea0);
                    func_02057ffc(ctx, &d->send, d->a47);
                    func_02057ffc(ctx, &d->send, data_02100dd0);
                    func_02057fc4(ctx, &d->send, owner->f470);
                } else func_020a6c60(data_02100eb0, data_02100d70, 0, 0x275);
                func_02057ffc(ctx, &d->send, data_02100eb4);
                func_02057ffc(ctx, &d->send, data_0219e354);
                func_02057ffc(ctx, &d->send, data_02100ec0);
                req->state = 4;
            }
        } else if (req->state == 4) {
            r = func_02057a8c((int *)ctx, d->socket, &d->response, &received, &sent, data_02100d7c);
            if (r != 0) {
                if (r != 3) return r;
                func_0205ff60((int *)ctx, 0xd01, (int)data_02100ec8);
                func_02058560(ctx, 3, 0);
                return 3;
            }
            if (func_020aafd0((u8 *)d->response.data, (u8 *)data_02100ec0) != 0) {
                pos = 0;
                req->state = 5;
                if (func_02060358((char **)ctx, d->response.data, 1) != 0) {
                    d->done = 1;
                    return 4;
                }
                if (d->kind == 1) {
                    searchDone = 0;
                    Result result;
                    int oldstatus;
                    result.zero = 0;
                    result.count = 0;
                    result.status = 0x601;
                    result.entries = 0;
                    do {
                        r = func_0205ff8c((int *)ctx, d->response.data, &pos, key, value);
                        if (r != 0) return r;
                        if (func_020aae4c((u8 *)key, (u8 *)data_02100ef4) == 0) {
                            r = func_0205ff8c((int *)ctx, d->response.data, &pos, key, value);
                            if (r != 0) return r;
                            if (func_020aae4c((u8 *)key, (u8 *)data_02100efc) == 0) {
                                if (func_020aae4c((u8 *)value, (u8 *)data_02100eb0) != 0) result.status = 0x600;
                            }
                            searchDone = 1;
                        } else if (func_020aae4c((u8 *)key, (u8 *)data_02100f04) == 0) {
                            result.count++;
                            result.entries = (Entry *)func_0204537c(result.entries, result.count * 0xac);
                            if (result.entries == 0) {
                                func_0205ff4c(ctx, data_02100d40);
                                return 1;
                            }
                            entry = &result.entries[result.count - 1];
                            func_020a72e0(entry, 0, 0xac);
                            entry->id = func_020acd0c(value);
                            {
                                inner = 0;
                                do {
                                    int previous = pos;
                                    r = func_0205ff8c((int *)ctx, d->response.data, &pos, key, value);
                                    if (r != 0) return r;
                                    if (func_020aae4c((u8 *)key, (u8 *)data_02100f08) == 0) func_0206043c(entry->a, value, 0x1f);
                                    else if (func_020aae4c((u8 *)key, (u8 *)data_02100f10) == 0) func_0206043c(entry->b, value, 0x15);
                                    else if (func_020aae4c((u8 *)key, (u8 *)data_02100f1c) == 0) func_0206043c(entry->c, value, 0x1f);
                                    else if (func_020aae4c((u8 *)key, (u8 *)data_02100f28) == 0) func_0206043c(entry->d, value, 0x1f);
                                    else if (func_020aae4c((u8 *)key, (u8 *)data_02100f34) == 0) func_0206043c(entry->e, value, 0x33);
                                    else if (func_020aae4c((u8 *)key, (u8 *)data_02100f04) == 0 || func_020aae4c((u8 *)key, (u8 *)data_02100ef4) == 0) {
                                        inner = 1;
                                        pos = previous;
                                    }
                                } while (inner == 0);
                            }
                        } else {
                            func_0205ff60((int *)ctx, 1, (int)data_02100f3c);
                            func_02058560(ctx, 3, 1);
                            return 3;
                        }
                    } while (searchDone == 0);
                    oldstatus = result.status;
                    cb = req->callback;
                    if (cb.fn != 0) cb.fn(ctx, &result, cb.user);
                    if (oldstatus == 0x600 && result.status == 0x600) {
                        r = func_0205f7d0(ctx, d->a28, d->a47, d->a5c, d->a8f, d->aae, d->f130, result.count + d->f134, req->wait, (int)req->callback.fn, req->callback.user);
                        if (r != 0) return r;
                    }
                    func_02045364((int)result.entries);
                    result.entries = 0;
                } else if (d->kind == 2) {
                    cb2 = req->callback;
                    if (cb2.fn != 0) {
                        r = func_0205ff8c((int *)ctx, d->response.data, &pos, key, value);
                        if (r != 0) return r;
                        if (func_020aae4c((u8 *)key, (u8 *)data_02100f64) != 0) {
                            func_0205ff60((int *)ctx, 1, (int)data_02100f3c);
                            func_02058560(ctx, 3, 1);
                            return 3;
                        }
                        Flag *p = (Flag *)func_02045398(0x3c);
                        if (p == 0) {
                            func_0205ff4c(ctx, data_02100d40);
                            return 1;
                        }
                        p->zero = 0;
                        func_0206043c(p->name, d->a5c, 0x33);
                        if (value[0] == '0') p->flag = 0;
                        else p->flag = 1;
                        r = func_020584b4(ctx, cb2, (int)p, req, 0);
                        if (r != 0) return r;
                    }
                } else if (d->kind == 3) {
                    cb3 = req->callback;
                    if (cb3.fn != 0) {
                        List *p = (List *)func_02045398(0x44);
                        int done;
                        if (p == 0) {
                            func_0205ff4c(ctx, data_02100d40);
                            return 1;
                        }
                        p->zero = 0;
                        func_020aad04(p->name, d->a5c);
                        p->count = 0;
                        p->names = 0;
                        p->values = 0;
                        r = func_0205ff8c((int *)ctx, d->response.data, &pos, key, value);
                        if (r != 0) return r;
                        if (func_020aae4c((u8 *)key, (u8 *)data_02100f68) != 0) {
                            func_0205ff60((int *)ctx, 1, (int)data_02100f3c);
                            func_02058560(ctx, 3, 1);
                            return 3;
                        }
                        done = 0;
                        do {
                            r = func_0205ff8c((int *)ctx, d->response.data, &pos, key, value);
                            if (r != 0) return r;
                            if (func_020aae4c((u8 *)key, (u8 *)data_02100f08) == 0) {
                                char **names = (char **)func_0204537c(p->names, (p->count + 1) * 4);
                                char *name;
                                if (names == 0) {
                                    func_0205ff4c(ctx, data_02100d40);
                                    return 1;
                                }
                                p->names = names;
                                name = (char *)func_02045398(0x1f);
                                if (name == 0) {
                                    func_0205ff4c(ctx, data_02100d40);
                                    return 1;
                                }
                                p->names[p->count] = name;
                                func_0206043c(p->names[p->count], value, 0x1f);
                                p->count++;
                            } else if (func_020aae4c((u8 *)key, (u8 *)data_02100f10) == 0) {
                                if (p->count > 0) {
                                    char **values = (char **)func_0204537c(p->values, p->count * 4);
                                    char *v;
                                    if (values == 0) {
                                        func_0205ff4c(ctx, data_02100d40);
                                        return 1;
                                    }
                                    p->values = values;
                                    v = (char *)func_02045398(0x15);
                                    if (v == 0) {
                                        func_0205ff4c(ctx, data_02100d40);
                                        return 1;
                                    }
                                    p->values[p->count - 1] = v;
                                    func_0206043c(p->values[p->count - 1], value, 0x15);
                                }
                            } else if (func_020aae4c((u8 *)key, (u8 *)data_02100f6c) == 0) done = 1;
                            else {
                                func_0205ff60((int *)ctx, 1, (int)data_02100f3c);
                                func_02058560(ctx, 3, 1);
                                return 3;
                            }
                        } while (done == 0);
                        r = func_020584b4(ctx, cb3, (int)p, req, 3);
                        if (r != 0) return r;
                    }
                } else if (d->kind == 4) {
                    cb4 = req->callback;
                    if (cb4.fn != 0) {
                        records = (Records *)func_02045398(0x10);
                        if (records == 0) {
                            func_0205ff4c(ctx, data_02100d40);
                            return 1;
                        }
                        recordsDone = 0;
                        records->value = d->f138;
                        records->zero = 0;
                        records->count = 0;
                        records->records = 0;
                        do {
                            r = func_0205ff8c((int *)ctx, d->response.data, &pos, key, value);
                            if (r != 0) return r;
                            if (func_020aae4c((u8 *)key, (u8 *)data_02100f74) == 0) recordsDone = 1;
                            else if (func_020aae4c((u8 *)key, (u8 *)data_02100f7c) == 0) {
                                Record *entry;
                                int inner;
                                records->count++;
                                records->records = (Record *)func_0204537c(records->records, records->count * 0x128);
                                if (records->records == 0) {
                                    func_0205ff4c(ctx, data_02100d40);
                                    return 1;
                                }
                                entry = &records->records[records->count - 1];
                                func_020a72e0(entry, 0, 0x128);
                                entry->value = 1;
                                entry->id = func_020acd0c(value);
                                inner = 0;
                                do {
                                    int previous = pos;
                                    r = func_0205ff8c((int *)ctx, d->response.data, &pos, key, value);
                                    if (r != 0) return r;
                                    if (func_020aae4c((u8 *)key, (u8 *)data_02100f80) == 0) func_0206043c(entry->text, value, 0x100);
                                    else if (func_020aae4c((u8 *)key, (u8 *)data_02100f08) == 0) func_0206043c(entry->name, value, 0x1f);
                                    if (func_020aae4c((u8 *)key, (u8 *)data_02100f88) == 0) entry->value = func_020acd0c(value);
                                    else if (func_020aae4c((u8 *)key, (u8 *)data_02100f7c) == 0 || func_020aae4c((u8 *)key, (u8 *)data_02100f74) == 0) {
                                        pos = previous;
                                        inner = 1;
                                    }
                                } while (inner == 0);
                            } else {
                                func_0205ff60((int *)ctx, 1, (int)data_02100f3c);
                                func_02058560(ctx, 3, 1);
                                return 3;
                            }
                        } while (recordsDone == 0);
                        r = func_020584b4(ctx, cb4, (int)records, req, 4);
                        if (r != 0) return r;
                    }
                } else if (d->kind == 5) {
                    cb5 = req->callback;
                    if (cb5.fn != 0) {
                        r = func_0205ff8c((int *)ctx, d->response.data, &pos, key, value);
                        if (r != 0) return r;
                        if (func_020aae4c((u8 *)key, (u8 *)data_02100f94) != 0) {
                            func_0205ff60((int *)ctx, 1, (int)data_02100f3c);
                            func_02058560(ctx, 3, 1);
                            return 3;
                        }
                        int a = func_020acd0c(value);
                        int b;
                        Numbers *p;
                        if (a != 0) {
                            owner->f418 = a;
                            b = 0;
                        } else {
                            if (func_02060250(d->response.data, data_02100f98, value, 0x200) == 0) {
                                func_0205ff60((int *)ctx, 1, (int)data_02100f3c);
                                func_02058560(ctx, 3, 1);
                                return 3;
                            }
                            b = func_020acd0c(value);
                        }
                        p = (Numbers *)func_02045398(8);
                        if (p == 0) {
                            func_0205ff4c(ctx, data_02100d40);
                            return 1;
                        }
                        p->a = a;
                        p->b = b;
                        r = func_020584b4(ctx, cb5, (int)p, req, 0);
                        if (r != 0) return r;
                    }
                } else if (d->kind == 6) {
                    cb6 = req->callback;
                    if (cb6.fn != 0) {
                        r = func_0205ff8c((int *)ctx, d->response.data, &pos, key, value);
                        if (r != 0) return r;
                        if (func_020aae4c((u8 *)key, (u8 *)data_02100fa0) != 0) {
                            func_0205ff60((int *)ctx, 1, (int)data_02100f3c);
                            func_02058560(ctx, 3, 1);
                            return 3;
                        }
                        int a = func_020acd0c(value);
                        int b;
                        Numbers *p;
                        if (a != 0) owner->f418 = a;
                        if (func_02060250(d->response.data, data_02100f98, value, 0x200) == 0) {
                            if (a == 0) {
                                func_0205ff60((int *)ctx, 1, (int)data_02100f3c);
                                func_02058560(ctx, 3, 1);
                                return 3;
                            }
                            b = 0;
                        } else b = func_020acd0c(value);
                        p = (Numbers *)func_02045398(8);
                        if (p == 0) {
                            func_0205ff4c(ctx, data_02100d40);
                            return 1;
                        }
                        p->a = a;
                        p->b = b;
                        r = func_020584b4(ctx, cb6, (int)p, req, 0);
                        if (r != 0) return r;
                    }
                } else if (d->kind == 7) {
                    cb7 = req->callback;
                    if (cb7.fn != 0) {
                        entriesResult = (Entries *)func_02045398(0xc);
                        if (entriesResult == 0) {
                            func_0205ff4c(ctx, data_02100d40);
                            return 1;
                        }
                        entriesResult->zero = 0;
                        entriesResult->count = 0;
                        entriesResult->entries = 0;
                        r = func_0205ff8c((int *)ctx, d->response.data, &pos, key, value);
                        if (r != 0) return r;
                        if (func_020aae4c((u8 *)key, (u8 *)data_02100fa4) != 0) {
                            func_0205ff60((int *)ctx, 1, (int)data_02100f3c);
                            func_02058560(ctx, 3, 1);
                            return 3;
                        }
                        entriesDone = 0;
                        do {
                            r = func_0205ff8c((int *)ctx, d->response.data, &pos, key, value);
                            if (r != 0) return r;
                            if (func_020aae4c((u8 *)key, (u8 *)data_02100fac) == 0) entriesDone = 1;
                            else if (func_020aae4c((u8 *)key, (u8 *)data_02100fb4) == 0) {
                                Entry *entry;
                                Entry *entries = (Entry *)func_0204537c(entriesResult->entries, (entriesResult->count + 1) * 0xac);
                                if (entries == 0) {
                                    func_0205ff4c(ctx, data_02100d40);
                                    return 1;
                                }
                                entriesResult->entries = entries;
                                entry = &entriesResult->entries[entriesResult->count];
                                func_020a72e0(entry, 0, 0xac);
                                entriesResult->count++;
                                entry->id = func_020acd0c(value);
                                {
                                    int inner = 0;
                                    do {
                                        int previous = pos;
                                        r = func_0205ff8c((int *)ctx, d->response.data, &pos, key, value);
                                        if (r != 0) return r;
                                        if (func_020aae4c((u8 *)key, (u8 *)data_02100f08) == 0) func_0206043c(entry->a, value, 0x1f);
                                        else if (func_020aae4c((u8 *)key, (u8 *)data_02100f10) == 0) func_0206043c(entry->b, value, 0x15);
                                        else if (func_020aae4c((u8 *)key, (u8 *)data_02100fb8) == 0) func_0206043c(entry->c, value, 0x1f);
                                        else if (func_020aae4c((u8 *)key, (u8 *)data_02100fc0) == 0) func_0206043c(entry->d, value, 0x1f);
                                        else if (func_020aae4c((u8 *)key, (u8 *)data_02100f34) == 0) func_0206043c(entry->e, value, 0x33);
                                        else if (func_020aae4c((u8 *)key, (u8 *)data_02100fb4) == 0 || func_020aae4c((u8 *)key, (u8 *)data_02100fac) == 0) {
                                            inner = 1;
                                            pos = previous;
                                        }
                                    } while (inner == 0);
                                }
                            } else {
                                func_0205ff60((int *)ctx, 1, (int)data_02100f3c);
                                func_02058560(ctx, 3, 1);
                                return 3;
                            }
                        } while (entriesDone == 0);
                        r = func_020584b4(ctx, cb7, (int)entriesResult, req, 8);
                        if (r != 0) return r;
                    }
                } else if (d->kind == 8) {
                    cb8 = req->callback;
                    if (cb8.fn != 0) {
                        int count = 0;
                        Names *p = (Names *)func_02045398(0xc);
                        int done;
                        if (p == 0) {
                            func_0205ff4c(ctx, data_02100d40);
                            return 1;
                        }
                        p->zero = 0;
                        p->count = 0;
                        p->names = 0;
                        r = func_0205ff8c((int *)ctx, d->response.data, &pos, key, value);
                        if (r != 0) return r;
                        if (func_020aae4c((u8 *)key, (u8 *)data_02100fc8) != 0) {
                            func_0205ff60((int *)ctx, 1, (int)data_02100f3c);
                            func_02058560(ctx, 3, 1);
                            return 3;
                        }
                        p->count = func_020acd0c(value);
                        p->names = (char **)func_02045398(p->count * 4);
                        if (p->names == 0) {
                            func_0205ff4c(ctx, data_02100d40);
                            return 1;
                        }
                        done = 0;
                        do {
                            r = func_0205ff8c((int *)ctx, d->response.data, &pos, key, value);
                            if (r != 0) return r;
                            if (func_020aae4c((u8 *)key, (u8 *)data_02100f08) == 0) {
                                p->names[count] = (char *)func_02045398(0x15);
                                if (p->names[count] == 0) {
                                    func_0205ff4c(ctx, data_02100d40);
                                    return 1;
                                }
                                func_0206043c(p->names[count], value, 0x15);
                                count++;
                            } else if (func_020aae4c((u8 *)key, (u8 *)data_02100fcc) == 0) {
                                if (count != p->count) func_020a6c60(data_02100fd4, data_02100d70, 0, 0x515);
                                p->count = count;
                                done = 1;
                            } else {
                                func_0205ff60((int *)ctx, 1, (int)data_02100f3c);
                                func_02058560(ctx, 3, 1);
                                return 3;
                            }
                        } while (done == 0);
                        r = func_020584b4(ctx, cb8, (int)p, req, 9);
                        if (r != 0) return r;
                    }
                } else func_020a6c60(data_02100eb0, data_02100d70, 0, 0x52a);
                d->done = 1;
                again = 0;
            }
        }
        if (again != 0) func_020552b0((void *)10);
    } while (again != 0);
    return 0;
}
