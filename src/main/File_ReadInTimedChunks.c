extern int File_ReadRomLocked(int *romBase, int offset, void *buf, int count);
extern int Sound_WakeAndCheckLoadOrLowBufferThunk(int p);
extern int Snd_IsCaptureActive(void);
extern void OS_Sleep(unsigned int milliseconds);

#define REG_VCOUNT (*(volatile unsigned short *)0x04000006)

/* Reads length bytes from the card, from position *romBase on. While a capture runs, in pieces of
 * 0x200 bytes at certain scan lines only; else in pieces sized by the lines left to line 192.
 * Returns the bytes read, -1 for position 0. */
int File_ReadInTimedChunks(int *romBase, void *dst, int length, int sleep) {
    int lines;
    int chunk;
    int done = 0;

    if (*romBase == 0) {
        return -1;
    }
    if (Snd_IsCaptureActive() != 0) {
        while (done < length) {
            if (Sound_WakeAndCheckLoadOrLowBufferThunk(1) == 0) {
                chunk = 0x200;
                while (done < length) {
                    lines = 182 - REG_VCOUNT;
                    if (lines <= -42) {
                        lines += 263;
                    }
                    if (lines < 0) {
                        break;
                    }
                    if (done + chunk > length) {
                        chunk = length - done;
                    }
                    if (!File_ReadRomLocked(romBase, done, dst, chunk)) {
                        break;
                    }
                    done += chunk;
                    dst = (char *)dst + chunk;
                }
            }
            if (sleep) {
                OS_Sleep(1);
            }
        }
    } else {
        int count;
        if (done < length) {
            do {
                count = REG_VCOUNT;
                count = 192 - count;
                if (count < 0) {
                    count += 263;
                }
                count <<= 6;
                count &= -512;
                if (count != 0) {
                    if (done + count > length) {
                        count = length - done;
                    }
                    if (!File_ReadRomLocked(romBase, done, dst, count)) {
                        break;
                    }
                    dst = (char *)dst + count;
                    done += count;
                }
                if (sleep) {
                    OS_Sleep(1);
                }
            } while (done < length);
        }
    }
    return done;
}
