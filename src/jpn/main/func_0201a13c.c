typedef struct {
    char pad[0xa64];
    unsigned int flags;
} State;

typedef struct {
    unsigned short level;
    char pad[6];
} Entry;

typedef struct {
    int values[3];
} Table;

extern char *GetSystemWork(void);
extern State data_02104e6c;
extern Entry data_021058ec[];
extern const Table data_020b58f8;
extern const Table data_020b5904;
extern const Table data_020b5910;
extern const Table data_020b591c;
extern const Table data_020b5928;
extern const Table data_020b5934;

int func_0201a13c(int id) {
    int active;
    int level;

    GetSystemWork();
    active = ((data_02104e6c.flags & 0x1f00000) >> 20) - 1;
    level = data_021058ec[id].level;
    if (active != id) {
        switch (id) {
        case 4:
        case 8:
        case 10:
        case 11:
        case 14:
        case 15:
            return 0;
        case 5:
        case 6:
            return 0x1000;
        }
    }

    switch (id) {
    case 4: {
        Table table = data_020b58f8;
        return table.values[level];
    }
    case 5:
    case 6: {
        Table table = data_020b5904;
        return table.values[level];
    }
    case 8: {
        Table table = data_020b5910;
        return table.values[level];
    }
    case 10: {
        Table table = data_020b591c;
        return table.values[level];
    }
    case 14:
    case 15: {
        Table table = data_020b5928;
        return table.values[level];
    }
    case 11: {
        Table table = data_020b5934;
        return table.values[level];
    }
    }
    return 0;
}
