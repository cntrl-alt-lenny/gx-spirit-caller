/* Os_ReserveTimer: set bit `arg` in halfword at `gOsReservedTimers`. */

extern unsigned short gOsReservedTimers;

void Os_ReserveTimer(int bit) {
    gOsReservedTimers |= (1u << bit);
}
