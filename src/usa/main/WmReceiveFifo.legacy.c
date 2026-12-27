#include <nitro/mi.h>
#include <nitro/os_cache.h>
#include <nitro/wm_state.h>

typedef unsigned short u16;
typedef struct Msg Msg;
struct Msg {
    u16 type, sub, code, index;
    void *ptr;
    unsigned int w0c;
    u16 h10, h12;
    unsigned int w14, w18;
    void (*callback)(Msg *);
    u16 h20, h22;
    unsigned int w24, w28;
    u16 h2c, h2e, h30, h32, h34, h36, h38, h3a, h3c, h3e, h40, h42;
};

typedef struct {
    unsigned int w0;
    unsigned char *p4;
    unsigned int w8, wc;
    Msg *p10;
    u16 h14, h16;
    void (*handlers[44])(Msg *);
    void (*cb)(Msg *);
    void (*callbacks[16])(Msg *);
    void (*args[16])(Msg *);
    unsigned int mask;
    u16 h150;
} Context;

extern Context *data_021a8c4c;
extern u16 data_021a8c48;
extern Msg data_021a8c98;
extern unsigned char data_021a8cac[], data_021a8cbc[];
extern void func_02093b08(void);
extern void func_02094688(const void *, void *, int);
extern void WmClearFifoRecvFlag(void);

void WmReceiveFifo(int unused, Msg *msg, int flag) {
    void *p;
    u16 second;
    Context *ctx = data_021a8c4c;
    u16 event, bit, which, value;
    void *extra;
    u16 first, i;

    if (flag != 0) {
        return;
    }
    DC_InvalidateRange(ctx->p10, 0x100);
    if (ctx->h16 == 0) {
        DC_InvalidateRange(ctx->p4, 0x800);
    }
    if (msg != ctx->p10) {
        DC_InvalidateRange(msg, 0x100);
    }
    if (msg->type >= 0x2c) {
        if (msg->type == 0x80) {
            if (msg->sub == 0x13) {
                func_02093b08();
            }
            if (ctx->cb) {
                ctx->cb(msg);
            }
        } else if (msg->type == 0x82) {
            if (ctx->callbacks[msg->index]) {
                msg->callback = ctx->args[msg->index];
                msg->h22 = ctx->mask;
                DC_InvalidateRange(msg->ptr, *(u16 *)(ctx->p4 + 0x72));
                ctx->callbacks[msg->index](msg);
            }
        } else if (msg->type == 0x81) {
            msg->type = 0xf;
            if (msg->callback) {
                msg->callback(msg);
            }
        }
    } else {
        if (msg->type == 0xe && (u16)(msg->code + 0xfff5) <= 1 && msg->sub == 0) {
            DC_InvalidateRange(msg->ptr, *(u16 *)(ctx->p4 + 0x72));
        }
        if (msg->type == 2 && msg->sub == 0) {
            void (*cb)(Msg *)= ctx->handlers[msg->type];
            WM_Finish();
            if (cb) {
                cb(msg);
            }
            return;
        }
        if (ctx->handlers[msg->type]) {
            ctx->handlers[msg->type](msg);
            if (data_021a8c48 == 0) {
                return;
            }
        }
        if (msg->type == 8 || msg->type == 0xc) {
            if (msg->type == 8) {
                p = (char *)msg + 0xa;
                first = msg->h2c;
                extra = (char *)msg + 0x14;
                event = *(u16 *)((char *)msg + 8);
                bit = msg->h10;
                value = msg->h12;
                first = msg->h2c;
                second = msg->h2e;
                which = 0;
            } else if (msg->type == 0xc) {
                first = *(u16 *)((char *)msg + 0x16);
                bit = 0;
                event = *(u16 *)((char *)msg + 8);
                p = (char *)msg + 0x10;
                which = *(u16 *)((char *)msg + 0xa);
                value = *(u16 *)((char *)msg + 0xc);
                second = *(u16 *)((char *)msg + 0x18);
                extra = 0;
            }
            if (event == 7 || event == 9 || event == 0x1a) {
                if (event == 7) {
                    ctx->mask |= 1 << bit;
                } else {
                    ctx->mask &= ~(1 << bit);
                }
                ctx->h150 = which;
                MI_CpuFill8(&data_021a8c98, 0, 0x44);
                data_021a8c98.type = 0x82;
                data_021a8c98.code = event;
                data_021a8c98.h12 = bit;
                data_021a8c98.h20 = which;
                data_021a8c98.sub = 0;
                data_021a8c98.ptr = 0;
                data_021a8c98.w0c = 0;
                data_021a8c98.h10 = 0;
                data_021a8c98.h22 = ctx->mask;
                *(u16 *)((char *)&data_021a8c98 + 0x1a) = 0xffff;
                data_021a8c98.h3c = value;
                func_02094688(p, data_021a8cac, 6);
                if (extra) {
                    MIi_CpuCopy16(extra, data_021a8cbc, 0x18);
                } else {
                    MIi_CpuClear16(0, data_021a8cbc, 0x18);
                }
                data_021a8c98.h40 = which == 0 ? first : second;
                if (which != 0) {
                    second = first;
                }
                data_021a8c98.h42 = second;
                for (i = 0; i < 16; i++) {
                    data_021a8c98.index = i;
                    if (ctx->callbacks[i]) {
                        data_021a8c98.callback = ctx->args[i];
                        ctx->callbacks[i](&data_021a8c98);
                    }
                }
            }
        }
    }
    DC_InvalidateRange(ctx->p10, 0x100);
    WmClearFifoRecvFlag();
    if (msg != ctx->p10) {
        msg->type |= 0x8000;
        DC_StoreRange(msg, 0x100);
    }
}
