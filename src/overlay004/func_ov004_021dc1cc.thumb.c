#pragma thumb on
/* The key setup of the RC4 cipher, with a state of `size` bytes. */
typedef struct {
    unsigned int i, j;
    unsigned char *state;
    unsigned int size;
} Cipher;

void func_ov004_021dc1cc(Cipher *cipher, const unsigned char *key, unsigned int keyLength, unsigned int size) {
    unsigned char *state = cipher->state;
    unsigned int byte, other;
    unsigned int i, j, k;

    cipher->i = cipher->j = 0;
    cipher->size = size;
    for (i = 0; i < size; i++) state[i] = i;
    j = 0;
    k = 0;
    for (i = 0; i < size; i++) {
        byte = state[i];
        j = (byte + (j + key[k])) % cipher->size;
        other = state[j];
        state[j] = byte;
        state[i] = other;
        k++;
        if (k >= keyLength) k = 0;
    }
}
