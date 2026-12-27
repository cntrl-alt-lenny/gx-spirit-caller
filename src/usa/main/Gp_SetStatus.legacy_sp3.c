#include <nitro/types.h>
#include <runtime/string_compare.h>

extern char data_020ffb30[], data_020ffb60[], data_020ffb6c[], data_020ffb98[], data_020ffbb0[], data_020ffbc8[], data_020ffbd4[], data_020ffbe4[];
extern int Gpi_AppendInt(void *context, void *dst, int unused2);
extern int Gpi_AppendString(void *context, void *buffer, char *text);
extern void Gpi_SetErrorString(void *context, char *message);
extern void Gpi_CopyString(char *dst, char *src, int capacity);
typedef struct State {
    char pad0[0x108];
    int busy;
    char pad1[0x8c];
    int value;
    char pad2[0x3c];
    int status;
    char pad3[0x18];
    char output[0x20];
    int mode;
    char first[0x100];
    char second[0x100];
} State;
int Gp_SetStatus(State **self, int mode, char *first, char *second) {
    State *state;
    char a[0x100];
    char b[0x100];
    char *p;
    if (self == 0 || (state = *self) == 0) return 2;
    if (state->busy != 0) return 0;
    if (state->status == 4) {
        Gpi_SetErrorString(self, data_020ffb30);
        return 2;
    }
    if (first == 0) {
        Gpi_SetErrorString(self, data_020ffb98);
        return 2;
    }
    if (second == 0) {
        Gpi_SetErrorString(self, data_020ffbb0);
        return 2;
    }
    Gpi_CopyString(a, first, 0x100);
    if (*a) {
        p = a;
        do {
            if (*p == '\\') *p = '/';
        } while (*++p);
    }
    Gpi_CopyString(b, second, 0x100);
    if (*b) {
        p = b;
        do {
            if (*p == '\\') *p = '/';
        } while (*++p);
    }
    if (mode == state->mode && strcmp((u8 *)a, (u8 *)state->first) == 0 && strcmp((u8 *)b, (u8 *)state->second) == 0) return 0;
    state->mode = mode;
    Gpi_CopyString(state->first, a, 0x100);
    Gpi_CopyString(state->second, b, 0x100);
    Gpi_AppendString(self, (char *)state + 0x1f4, data_020ffbc8);
    Gpi_AppendInt(self, (char *)state + 0x1f4, mode);
    Gpi_AppendString(self, (char *)state + 0x1f4, data_020ffb60);
    Gpi_AppendInt(self, (char *)state + 0x1f4, state->value);
    Gpi_AppendString(self, (char *)state + 0x1f4, data_020ffbd4);
    Gpi_AppendString(self, (char *)state + 0x1f4, a);
    Gpi_AppendString(self, (char *)state + 0x1f4, data_020ffbe4);
    Gpi_AppendString(self, (char *)state + 0x1f4, b);
    Gpi_AppendString(self, (char *)state + 0x1f4, data_020ffb6c);
    return 0;
}
