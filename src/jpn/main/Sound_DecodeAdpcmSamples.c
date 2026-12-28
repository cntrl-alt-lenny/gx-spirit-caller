#include <nitro/mi.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { short sample; unsigned char index, sub; int pad[2]; } State;
typedef struct { int pos; short sequence; u16 used; State state[2]; } Stream;
typedef struct { int key; short value; unsigned char extra, sub; } Slot;
typedef struct { Stream streams[2]; Slot slots[16]; } Data;
typedef struct { char pad[0x19]; unsigned char mode; char pad1[6]; int start, end, base; u32 blocks, size, len, lastsize, lastlen; } Info;
typedef struct { char pad[0x70]; int limit; Info *info; Data *data; char pad7c[8]; unsigned char (*buffer)[2][0x200]; char pad88[0x2c]; u16 cursor; char padb6[2]; u16 channels; } Obj;
typedef struct { short sample; unsigned char index; } adpcm_0203b2f4_t;
typedef struct { short value; unsigned char extra, sub; } out_0203aeec_t;
typedef Obj obj_0203aeec_t;
extern int Sound_GetSavedAdpcmState(obj_0203aeec_t *, out_0203aeec_t *out, int key, int sub);
extern void Sound_SkipAdpcmSamples(adpcm_0203b2f4_t *state, const unsigned char *in, int count);
extern void Sound_DecodeAdpcm(const unsigned char *in, short *out, int count, int start, State *state);
struct SoundStreamCursor;           /* game/sound.h: Stream is this file's view of it */
extern void Sound_ResetStreamBlockFill(struct SoundStreamCursor *cursor);

static inline void save_state(Obj *self, State *state, int next) {
    Data *data = self->data;
    int j;
    int sub = state->sub;
    Slot *slot = data->slots;
    for (j = 0; j < 16; j++, slot++) {
        if (slot->key == next && slot->sub == sub) return;
    }
    {
        int cursor = self->cursor & 15;
        Slot *slots = data->slots;
        Slot *dest = &slots[cursor];
        dest->key = next;
        *(int *)&dest->value = *(int *)state;
        self->cursor = cursor + 1;
    }
}

static inline void clear_tail(Obj *self, Stream *stream, short **buffers) {
    int count;
    stream->pos = self->info->end;
    count = 0x100 - stream->used;
    if (count != 0) {
        int i = 0;
        u32 bytes = count * 2;
        int used = 0x100 - count;
        do {
            MI_CpuFill8(buffers[i] + used, 0, bytes);
            i++;
        } while (i < self->channels);
    }
}

int Sound_DecodeAdpcmSamples(Obj *self, short **buffers, int index) {
    Stream *stream;
    int block;
    u32 len;
    int count;
    int pos;
    int i;
    u32 offset;
    pos = self->data->streams[index].pos;
    block = pos / 0x3f8;
    stream = &self->data->streams[index];
    offset = pos - block * 0x3f8;
    len = self->info->len;
    if ((u32)(block + 1) >= self->info->blocks) len = self->info->lastlen;
    count = self->limit - pos;
    if (count > 0x100) count = 0x100;
    if (stream->used + count > 0x100) count = 0x100 - stream->used;
    if ((u32)(offset + count) > 0x3f8) count = 0x3f8 - offset;
    i = 0;
    do {
        unsigned char *in = self->buffer[i][index] + ((u32)offset >> 1);
        State *state = &stream->state[i];
        if (offset == 0) {
            typedef struct { u16 sample, extra; } Header;
            *(Header *)state = *(Header *)in;
        } else {
            if (index != 0 || state->sub == 0xff) {
                if (Sound_GetSavedAdpcmState(self, (out_0203aeec_t *)state, pos, i) == 0) {
                    Sound_SkipAdpcmSamples((adpcm_0203b2f4_t *)state, self->buffer[i][index], offset);
                }
            }
        }
        state->sub = i;
        Sound_DecodeAdpcm(in + 4, buffers[i] + stream->used, count, offset, state);
        save_state(self, state, pos + count);
        i++;
    } while (i < self->channels);
    stream->pos += count;
    stream->used += count;
    if (((u32)(offset + count) >= len && (u32)block + 1 >= self->info->blocks &&
        (stream->pos = self->info->start, self->info->mode == 0) &&
        (clear_tail(self, stream, buffers), 1)) || stream->used >= 0x100) {
        stream->sequence++;
        Sound_ResetStreamBlockFill((struct SoundStreamCursor *)stream);
        return 1;
    }
    return 0;
}
