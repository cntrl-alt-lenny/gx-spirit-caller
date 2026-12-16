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
extern int func_020453b4();
extern void *func_020453cc(void *p, int size);
extern int func_020453e8(int a);
extern void func_02055324(void *p);
extern int func_02057980(void *ctx, int sock, SendBuffer *buf, int *out, int compact, char *name);
extern int func_02057b00(int *ctx, int sock, Buffer *buf, int *out, int *done, char *name);
extern void func_02058038(void *a0, void *a1, int unused2);
extern int func_02058070(void *ctx, void *buf, char *s);
extern int func_02058528(Owner **pp, Pair key, int a3, Src *src, int a5);
extern void func_020585d4(Owner **pp, int arg, int kind);
extern int func_0205f844(void *pp, char *a, char *b, char *c, char *d, char *e, int f, int g, int h, int i, int j);
extern int func_0205ffc0(void *p, char *msg);
extern void func_0205ffd4(int *a0, int a1, int a2);
extern int func_02060000(int *ctx, char *text, int *offset, char *key, char *value);
extern int func_020601d0(int *ctx, int arg, int *status);
extern int func_020602c4(char *line, char *key, char *out, int size);
extern int func_020603cc(char **ctx, char *line, int check);
extern void func_020604b0(char *dst, char *src, int n);
extern void func_020a6d54(const char *expr, const char *file, const char *func, int line);
extern int func_020a73d4(int x, int unused1, int unused2);
extern char *func_020aadf8(char *dst, const char *src);
extern int func_020aaf40(const u8 *a, const u8 *b);
extern unsigned char *func_020ab0c4(unsigned char *haystack, const unsigned char *needle);
extern int func_020ace00(const char *s);

extern char data_02100e20[], data_02100e50[], data_02100e5c[], data_02100e60[];
extern char data_02100e8c[], data_02100e98[], data_02100ea4[], data_02100eb0[];
extern char data_02100ec0[], data_02100ec8[], data_02100ed8[], data_02100ee0[];
extern char data_02100eec[], data_02100ef8[], data_02100f04[], data_02100f0c[];
extern char data_02100f14[], data_02100f1c[], data_02100f24[], data_02100f30[];
extern char data_02100f3c[], data_02100f44[], data_02100f50[], data_02100f5c[];
extern char data_02100f64[], data_02100f70[], data_02100f80[], data_02100f90[];
extern char data_02100f94[], data_02100fa0[], data_02100fa8[], data_02100fd4[];
extern char data_02100fdc[], data_02100fe4[], data_02100fe8[], data_02100ff0[];
extern char data_02100ffc[], data_02101008[], data_02101014[], data_0210101c[];
extern char data_02101044[], data_02101048[], data_0210104c[], data_02101054[];
extern char data_0210105c[], data_02101060[], data_02101068[], data_02101074[];
extern char data_02101078[], data_02101080[], data_02101084[], data_0210108c[];
extern char data_02101094[], data_02101098[], data_021010a0[], data_021010a8[];
extern char data_021010ac[], data_021010b4[], data_0219e434[];

int func_0205dba4(Owner **ctx, Src *req) {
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
        r = func_02057980(ctx, d->socket, &d->send, &sent, 1, data_02100e5c);
        if (r != 0) return r;
        if (req->state == 1) {
            r = func_020601d0((int *)ctx, d->socket, &status);
            if (r != 0) return r;
            if (status == 4) {
                func_0205ffd4((int *)ctx, 0xd01, (int)data_02100e60);
                func_020585d4(ctx, 4, 0);
                return 4;
            }
            if (status == 3) {
                if (d->kind == 1) {
                    func_02058070(ctx, &d->send, data_02100e8c);
                    func_02058070(ctx, &d->send, data_02100e98);
                    func_02058038(ctx, &d->send, owner->f198);
                    func_02058070(ctx, &d->send, data_02100ea4);
                    func_02058038(ctx, &d->send, owner->f1a0);
                    func_02058070(ctx, &d->send, data_02100eb0);
                    func_02058038(ctx, &d->send, owner->f470);
                    if (d->a28[0] != 0) {
                        func_02058070(ctx, &d->send, data_02100ec0);
                        func_02058070(ctx, &d->send, d->a28);
                    }
                    if (d->a47[0] != 0) {
                        func_02058070(ctx, &d->send, data_02100ec8);
                        func_02058070(ctx, &d->send, d->a47);
                    }
                    if (d->a5c[0] != 0) {
                        func_02058070(ctx, &d->send, data_02100ed8);
                        func_02058070(ctx, &d->send, d->a5c);
                    }
                    if (d->a8f[0] != 0) {
                        func_02058070(ctx, &d->send, data_02100ee0);
                        func_02058070(ctx, &d->send, d->a8f);
                    }
                    if (d->aae[0] != 0) {
                        func_02058070(ctx, &d->send, data_02100eec);
                        func_02058070(ctx, &d->send, d->aae);
                    }
                    if (d->f130 != 0) {
                        func_02058070(ctx, &d->send, data_02100ef8);
                        func_02058038(ctx, &d->send, d->f130);
                    }
                    if (d->f134 > 0) {
                        func_02058070(ctx, &d->send, data_02100f04);
                        func_02058038(ctx, &d->send, d->f134);
                    }
                } else if (d->kind == 2) {
                    func_02058070(ctx, &d->send, data_02100f0c);
                    func_02058070(ctx, &d->send, data_02100ed8);
                    func_02058070(ctx, &d->send, d->a5c);
                } else if (d->kind == 3) {
                    func_02058070(ctx, &d->send, data_02100f14);
                    func_02058070(ctx, &d->send, data_02100ed8);
                    func_02058070(ctx, &d->send, d->a5c);
                    func_02058070(ctx, &d->send, data_02100f1c);
                    func_02058070(ctx, &d->send, d->acd);
                    func_02058070(ctx, &d->send, data_02100eb0);
                    func_02058038(ctx, &d->send, owner->f470);
                } else if (d->kind == 4) {
                    func_02058070(ctx, &d->send, data_02100f24);
                    func_02058070(ctx, &d->send, data_02100e98);
                    func_02058038(ctx, &d->send, owner->f198);
                    func_02058070(ctx, &d->send, data_02100ea4);
                    func_02058038(ctx, &d->send, owner->f1a0);
                    func_02058070(ctx, &d->send, data_02100f30);
                    func_02058038(ctx, &d->send, d->f138);
                } else if (d->kind == 5) {
                    func_02058070(ctx, &d->send, data_02100f3c);
                    func_02058070(ctx, &d->send, data_02100ec0);
                    func_02058070(ctx, &d->send, d->a28);
                    func_02058070(ctx, &d->send, data_02100ed8);
                    func_02058070(ctx, &d->send, d->a5c);
                    func_02058070(ctx, &d->send, data_02100f1c);
                    func_02058070(ctx, &d->send, d->acd);
                } else if (d->kind == 6) {
                    func_02058070(ctx, &d->send, data_02100f44);
                    func_02058070(ctx, &d->send, data_02100ec0);
                    func_02058070(ctx, &d->send, d->a28);
                    func_02058070(ctx, &d->send, data_02100ed8);
                    func_02058070(ctx, &d->send, d->a5c);
                    func_02058070(ctx, &d->send, data_02100f1c);
                    func_02058070(ctx, &d->send, d->acd);
                    func_02058070(ctx, &d->send, data_02100f50);
                    func_02058038(ctx, &d->send, owner->f46c);
                    func_02058070(ctx, &d->send, data_02100eb0);
                    func_02058038(ctx, &d->send, owner->f470);
                    func_02058070(ctx, &d->send, data_02100ec8);
                    func_02058070(ctx, &d->send, d->a47);
                    if (d->aec[0] != 0) {
                        func_02058070(ctx, &d->send, data_02100f5c);
                        func_02058070(ctx, &d->send, d->aec);
                    }
                } else if (d->kind == 7) {
                    func_02058070(ctx, &d->send, data_02100f64);
                    func_02058070(ctx, &d->send, data_02100e98);
                    func_02058038(ctx, &d->send, owner->f198);
                    func_02058070(ctx, &d->send, data_02100ea4);
                    func_02058038(ctx, &d->send, owner->f1a0);
                    func_02058070(ctx, &d->send, data_02100eb0);
                    func_02058038(ctx, &d->send, owner->f470);
                } else if (d->kind == 8) {
                    func_02058070(ctx, &d->send, data_02100f70);
                    func_02058070(ctx, &d->send, data_02100f80);
                    func_02058070(ctx, &d->send, d->a47);
                    func_02058070(ctx, &d->send, data_02100eb0);
                    func_02058038(ctx, &d->send, owner->f470);
                } else func_020a6d54(data_02100f90, data_02100e50, 0, 0x275);
                func_02058070(ctx, &d->send, data_02100f94);
                func_02058070(ctx, &d->send, data_0219e434);
                func_02058070(ctx, &d->send, data_02100fa0);
                req->state = 4;
            }
        } else if (req->state == 4) {
            r = func_02057b00((int *)ctx, d->socket, &d->response, &received, &sent, data_02100e5c);
            if (r != 0) {
                if (r != 3) return r;
                func_0205ffd4((int *)ctx, 0xd01, (int)data_02100fa8);
                func_020585d4(ctx, 3, 0);
                return 3;
            }
            if (func_020ab0c4((u8 *)d->response.data, (u8 *)data_02100fa0) != 0) {
                pos = 0;
                req->state = 5;
                if (func_020603cc((char **)ctx, d->response.data, 1) != 0) {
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
                        r = func_02060000((int *)ctx, d->response.data, &pos, key, value);
                        if (r != 0) return r;
                        if (func_020aaf40((u8 *)key, (u8 *)data_02100fd4) == 0) {
                            r = func_02060000((int *)ctx, d->response.data, &pos, key, value);
                            if (r != 0) return r;
                            if (func_020aaf40((u8 *)key, (u8 *)data_02100fdc) == 0) {
                                if (func_020aaf40((u8 *)value, (u8 *)data_02100f90) != 0) result.status = 0x600;
                            }
                            searchDone = 1;
                        } else if (func_020aaf40((u8 *)key, (u8 *)data_02100fe4) == 0) {
                            result.count++;
                            result.entries = (Entry *)func_020453cc(result.entries, result.count * 0xac);
                            if (result.entries == 0) {
                                func_0205ffc0(ctx, data_02100e20);
                                return 1;
                            }
                            entry = &result.entries[result.count - 1];
                            func_020a73d4((int)entry, 0, 0xac);
                            entry->id = func_020ace00(value);
                            {
                                inner = 0;
                                do {
                                    int previous = pos;
                                    r = func_02060000((int *)ctx, d->response.data, &pos, key, value);
                                    if (r != 0) return r;
                                    if (func_020aaf40((u8 *)key, (u8 *)data_02100fe8) == 0) func_020604b0(entry->a, value, 0x1f);
                                    else if (func_020aaf40((u8 *)key, (u8 *)data_02100ff0) == 0) func_020604b0(entry->b, value, 0x15);
                                    else if (func_020aaf40((u8 *)key, (u8 *)data_02100ffc) == 0) func_020604b0(entry->c, value, 0x1f);
                                    else if (func_020aaf40((u8 *)key, (u8 *)data_02101008) == 0) func_020604b0(entry->d, value, 0x1f);
                                    else if (func_020aaf40((u8 *)key, (u8 *)data_02101014) == 0) func_020604b0(entry->e, value, 0x33);
                                    else if (func_020aaf40((u8 *)key, (u8 *)data_02100fe4) == 0 || func_020aaf40((u8 *)key, (u8 *)data_02100fd4) == 0) {
                                        inner = 1;
                                        pos = previous;
                                    }
                                } while (inner == 0);
                            }
                        } else {
                            func_0205ffd4((int *)ctx, 1, (int)data_0210101c);
                            func_020585d4(ctx, 3, 1);
                            return 3;
                        }
                    } while (searchDone == 0);
                    oldstatus = result.status;
                    cb = req->callback;
                    if (cb.fn != 0) cb.fn(ctx, &result, cb.user);
                    if (oldstatus == 0x600 && result.status == 0x600) {
                        r = func_0205f844(ctx, d->a28, d->a47, d->a5c, d->a8f, d->aae, d->f130, result.count + d->f134, req->wait, (int)req->callback.fn, req->callback.user);
                        if (r != 0) return r;
                    }
                    func_020453b4((int)result.entries);
                    result.entries = 0;
                } else if (d->kind == 2) {
                    cb2 = req->callback;
                    if (cb2.fn != 0) {
                        r = func_02060000((int *)ctx, d->response.data, &pos, key, value);
                        if (r != 0) return r;
                        if (func_020aaf40((u8 *)key, (u8 *)data_02101044) != 0) {
                            func_0205ffd4((int *)ctx, 1, (int)data_0210101c);
                            func_020585d4(ctx, 3, 1);
                            return 3;
                        }
                        Flag *p = (Flag *)func_020453e8(0x3c);
                        if (p == 0) {
                            func_0205ffc0(ctx, data_02100e20);
                            return 1;
                        }
                        p->zero = 0;
                        func_020604b0(p->name, d->a5c, 0x33);
                        if (value[0] == '0') p->flag = 0;
                        else p->flag = 1;
                        r = func_02058528(ctx, cb2, (int)p, req, 0);
                        if (r != 0) return r;
                    }
                } else if (d->kind == 3) {
                    cb3 = req->callback;
                    if (cb3.fn != 0) {
                        List *p = (List *)func_020453e8(0x44);
                        int done;
                        if (p == 0) {
                            func_0205ffc0(ctx, data_02100e20);
                            return 1;
                        }
                        p->zero = 0;
                        func_020aadf8(p->name, d->a5c);
                        p->count = 0;
                        p->names = 0;
                        p->values = 0;
                        r = func_02060000((int *)ctx, d->response.data, &pos, key, value);
                        if (r != 0) return r;
                        if (func_020aaf40((u8 *)key, (u8 *)data_02101048) != 0) {
                            func_0205ffd4((int *)ctx, 1, (int)data_0210101c);
                            func_020585d4(ctx, 3, 1);
                            return 3;
                        }
                        done = 0;
                        do {
                            r = func_02060000((int *)ctx, d->response.data, &pos, key, value);
                            if (r != 0) return r;
                            if (func_020aaf40((u8 *)key, (u8 *)data_02100fe8) == 0) {
                                char **names = (char **)func_020453cc(p->names, (p->count + 1) * 4);
                                char *name;
                                if (names == 0) {
                                    func_0205ffc0(ctx, data_02100e20);
                                    return 1;
                                }
                                p->names = names;
                                name = (char *)func_020453e8(0x1f);
                                if (name == 0) {
                                    func_0205ffc0(ctx, data_02100e20);
                                    return 1;
                                }
                                p->names[p->count] = name;
                                func_020604b0(p->names[p->count], value, 0x1f);
                                p->count++;
                            } else if (func_020aaf40((u8 *)key, (u8 *)data_02100ff0) == 0) {
                                if (p->count > 0) {
                                    char **values = (char **)func_020453cc(p->values, p->count * 4);
                                    char *v;
                                    if (values == 0) {
                                        func_0205ffc0(ctx, data_02100e20);
                                        return 1;
                                    }
                                    p->values = values;
                                    v = (char *)func_020453e8(0x15);
                                    if (v == 0) {
                                        func_0205ffc0(ctx, data_02100e20);
                                        return 1;
                                    }
                                    p->values[p->count - 1] = v;
                                    func_020604b0(p->values[p->count - 1], value, 0x15);
                                }
                            } else if (func_020aaf40((u8 *)key, (u8 *)data_0210104c) == 0) done = 1;
                            else {
                                func_0205ffd4((int *)ctx, 1, (int)data_0210101c);
                                func_020585d4(ctx, 3, 1);
                                return 3;
                            }
                        } while (done == 0);
                        r = func_02058528(ctx, cb3, (int)p, req, 3);
                        if (r != 0) return r;
                    }
                } else if (d->kind == 4) {
                    cb4 = req->callback;
                    if (cb4.fn != 0) {
                        records = (Records *)func_020453e8(0x10);
                        if (records == 0) {
                            func_0205ffc0(ctx, data_02100e20);
                            return 1;
                        }
                        recordsDone = 0;
                        records->value = d->f138;
                        records->zero = 0;
                        records->count = 0;
                        records->records = 0;
                        do {
                            r = func_02060000((int *)ctx, d->response.data, &pos, key, value);
                            if (r != 0) return r;
                            if (func_020aaf40((u8 *)key, (u8 *)data_02101054) == 0) recordsDone = 1;
                            else if (func_020aaf40((u8 *)key, (u8 *)data_0210105c) == 0) {
                                Record *entry;
                                int inner;
                                records->count++;
                                records->records = (Record *)func_020453cc(records->records, records->count * 0x128);
                                if (records->records == 0) {
                                    func_0205ffc0(ctx, data_02100e20);
                                    return 1;
                                }
                                entry = &records->records[records->count - 1];
                                func_020a73d4((int)entry, 0, 0x128);
                                entry->value = 1;
                                entry->id = func_020ace00(value);
                                inner = 0;
                                do {
                                    int previous = pos;
                                    r = func_02060000((int *)ctx, d->response.data, &pos, key, value);
                                    if (r != 0) return r;
                                    if (func_020aaf40((u8 *)key, (u8 *)data_02101060) == 0) func_020604b0(entry->text, value, 0x100);
                                    else if (func_020aaf40((u8 *)key, (u8 *)data_02100fe8) == 0) func_020604b0(entry->name, value, 0x1f);
                                    if (func_020aaf40((u8 *)key, (u8 *)data_02101068) == 0) entry->value = func_020ace00(value);
                                    else if (func_020aaf40((u8 *)key, (u8 *)data_0210105c) == 0 || func_020aaf40((u8 *)key, (u8 *)data_02101054) == 0) {
                                        pos = previous;
                                        inner = 1;
                                    }
                                } while (inner == 0);
                            } else {
                                func_0205ffd4((int *)ctx, 1, (int)data_0210101c);
                                func_020585d4(ctx, 3, 1);
                                return 3;
                            }
                        } while (recordsDone == 0);
                        r = func_02058528(ctx, cb4, (int)records, req, 4);
                        if (r != 0) return r;
                    }
                } else if (d->kind == 5) {
                    cb5 = req->callback;
                    if (cb5.fn != 0) {
                        r = func_02060000((int *)ctx, d->response.data, &pos, key, value);
                        if (r != 0) return r;
                        if (func_020aaf40((u8 *)key, (u8 *)data_02101074) != 0) {
                            func_0205ffd4((int *)ctx, 1, (int)data_0210101c);
                            func_020585d4(ctx, 3, 1);
                            return 3;
                        }
                        int a = func_020ace00(value);
                        int b;
                        Numbers *p;
                        if (a != 0) {
                            owner->f418 = a;
                            b = 0;
                        } else {
                            if (func_020602c4(d->response.data, data_02101078, value, 0x200) == 0) {
                                func_0205ffd4((int *)ctx, 1, (int)data_0210101c);
                                func_020585d4(ctx, 3, 1);
                                return 3;
                            }
                            b = func_020ace00(value);
                        }
                        p = (Numbers *)func_020453e8(8);
                        if (p == 0) {
                            func_0205ffc0(ctx, data_02100e20);
                            return 1;
                        }
                        p->a = a;
                        p->b = b;
                        r = func_02058528(ctx, cb5, (int)p, req, 0);
                        if (r != 0) return r;
                    }
                } else if (d->kind == 6) {
                    cb6 = req->callback;
                    if (cb6.fn != 0) {
                        r = func_02060000((int *)ctx, d->response.data, &pos, key, value);
                        if (r != 0) return r;
                        if (func_020aaf40((u8 *)key, (u8 *)data_02101080) != 0) {
                            func_0205ffd4((int *)ctx, 1, (int)data_0210101c);
                            func_020585d4(ctx, 3, 1);
                            return 3;
                        }
                        int a = func_020ace00(value);
                        int b;
                        Numbers *p;
                        if (a != 0) owner->f418 = a;
                        if (func_020602c4(d->response.data, data_02101078, value, 0x200) == 0) {
                            if (a == 0) {
                                func_0205ffd4((int *)ctx, 1, (int)data_0210101c);
                                func_020585d4(ctx, 3, 1);
                                return 3;
                            }
                            b = 0;
                        } else b = func_020ace00(value);
                        p = (Numbers *)func_020453e8(8);
                        if (p == 0) {
                            func_0205ffc0(ctx, data_02100e20);
                            return 1;
                        }
                        p->a = a;
                        p->b = b;
                        r = func_02058528(ctx, cb6, (int)p, req, 0);
                        if (r != 0) return r;
                    }
                } else if (d->kind == 7) {
                    cb7 = req->callback;
                    if (cb7.fn != 0) {
                        entriesResult = (Entries *)func_020453e8(0xc);
                        if (entriesResult == 0) {
                            func_0205ffc0(ctx, data_02100e20);
                            return 1;
                        }
                        entriesResult->zero = 0;
                        entriesResult->count = 0;
                        entriesResult->entries = 0;
                        r = func_02060000((int *)ctx, d->response.data, &pos, key, value);
                        if (r != 0) return r;
                        if (func_020aaf40((u8 *)key, (u8 *)data_02101084) != 0) {
                            func_0205ffd4((int *)ctx, 1, (int)data_0210101c);
                            func_020585d4(ctx, 3, 1);
                            return 3;
                        }
                        entriesDone = 0;
                        do {
                            r = func_02060000((int *)ctx, d->response.data, &pos, key, value);
                            if (r != 0) return r;
                            if (func_020aaf40((u8 *)key, (u8 *)data_0210108c) == 0) entriesDone = 1;
                            else if (func_020aaf40((u8 *)key, (u8 *)data_02101094) == 0) {
                                Entry *entry;
                                Entry *entries = (Entry *)func_020453cc(entriesResult->entries, (entriesResult->count + 1) * 0xac);
                                if (entries == 0) {
                                    func_0205ffc0(ctx, data_02100e20);
                                    return 1;
                                }
                                entriesResult->entries = entries;
                                entry = &entriesResult->entries[entriesResult->count];
                                func_020a73d4((int)entry, 0, 0xac);
                                entriesResult->count++;
                                entry->id = func_020ace00(value);
                                {
                                    int inner = 0;
                                    do {
                                        int previous = pos;
                                        r = func_02060000((int *)ctx, d->response.data, &pos, key, value);
                                        if (r != 0) return r;
                                        if (func_020aaf40((u8 *)key, (u8 *)data_02100fe8) == 0) func_020604b0(entry->a, value, 0x1f);
                                        else if (func_020aaf40((u8 *)key, (u8 *)data_02100ff0) == 0) func_020604b0(entry->b, value, 0x15);
                                        else if (func_020aaf40((u8 *)key, (u8 *)data_02101098) == 0) func_020604b0(entry->c, value, 0x1f);
                                        else if (func_020aaf40((u8 *)key, (u8 *)data_021010a0) == 0) func_020604b0(entry->d, value, 0x1f);
                                        else if (func_020aaf40((u8 *)key, (u8 *)data_02101014) == 0) func_020604b0(entry->e, value, 0x33);
                                        else if (func_020aaf40((u8 *)key, (u8 *)data_02101094) == 0 || func_020aaf40((u8 *)key, (u8 *)data_0210108c) == 0) {
                                            inner = 1;
                                            pos = previous;
                                        }
                                    } while (inner == 0);
                                }
                            } else {
                                func_0205ffd4((int *)ctx, 1, (int)data_0210101c);
                                func_020585d4(ctx, 3, 1);
                                return 3;
                            }
                        } while (entriesDone == 0);
                        r = func_02058528(ctx, cb7, (int)entriesResult, req, 8);
                        if (r != 0) return r;
                    }
                } else if (d->kind == 8) {
                    cb8 = req->callback;
                    if (cb8.fn != 0) {
                        int count = 0;
                        Names *p = (Names *)func_020453e8(0xc);
                        int done;
                        if (p == 0) {
                            func_0205ffc0(ctx, data_02100e20);
                            return 1;
                        }
                        p->zero = 0;
                        p->count = 0;
                        p->names = 0;
                        r = func_02060000((int *)ctx, d->response.data, &pos, key, value);
                        if (r != 0) return r;
                        if (func_020aaf40((u8 *)key, (u8 *)data_021010a8) != 0) {
                            func_0205ffd4((int *)ctx, 1, (int)data_0210101c);
                            func_020585d4(ctx, 3, 1);
                            return 3;
                        }
                        p->count = func_020ace00(value);
                        p->names = (char **)func_020453e8(p->count * 4);
                        if (p->names == 0) {
                            func_0205ffc0(ctx, data_02100e20);
                            return 1;
                        }
                        done = 0;
                        do {
                            r = func_02060000((int *)ctx, d->response.data, &pos, key, value);
                            if (r != 0) return r;
                            if (func_020aaf40((u8 *)key, (u8 *)data_02100fe8) == 0) {
                                p->names[count] = (char *)func_020453e8(0x15);
                                if (p->names[count] == 0) {
                                    func_0205ffc0(ctx, data_02100e20);
                                    return 1;
                                }
                                func_020604b0(p->names[count], value, 0x15);
                                count++;
                            } else if (func_020aaf40((u8 *)key, (u8 *)data_021010ac) == 0) {
                                if (count != p->count) func_020a6d54(data_021010b4, data_02100e50, 0, 0x515);
                                p->count = count;
                                done = 1;
                            } else {
                                func_0205ffd4((int *)ctx, 1, (int)data_0210101c);
                                func_020585d4(ctx, 3, 1);
                                return 3;
                            }
                        } while (done == 0);
                        r = func_02058528(ctx, cb8, (int)p, req, 9);
                        if (r != 0) return r;
                    }
                } else func_020a6d54(data_02100f90, data_02100e50, 0, 0x52a);
                d->done = 1;
                again = 0;
            }
        }
        if (again != 0) func_02055324((void *)10);
    } while (again != 0);
    return 0;
}
