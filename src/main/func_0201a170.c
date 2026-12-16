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
extern State data_02104f4c;
extern Entry data_021059cc[];
extern const Table data_020b59ec;
extern const Table data_020b59f8;
extern const Table data_020b5a04;
extern const Table data_020b5a10;
extern const Table data_020b5a1c;
extern const Table data_020b5a28;

int func_0201a170(int id) {
    int active;
    int level;

    GetSystemWork();
    active = ((data_02104f4c.flags & 0x1f00000) >> 20) - 1;
    level = data_021059cc[id].level;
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
        Table table = data_020b59ec;
        return table.values[level];
    }
    case 5:
    case 6: {
        Table table = data_020b59f8;
        return table.values[level];
    }
    case 8: {
        Table table = data_020b5a04;
        return table.values[level];
    }
    case 10: {
        Table table = data_020b5a10;
        return table.values[level];
    }
    case 14:
    case 15: {
        Table table = data_020b5a1c;
        return table.values[level];
    }
    case 11: {
        Table table = data_020b5a28;
        return table.values[level];
    }
    }
    return 0;
}
