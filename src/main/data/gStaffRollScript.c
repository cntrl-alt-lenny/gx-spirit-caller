/* The script of the staff roll; Ov021_OpenStaffRoll starts it. Each pair is a list of commands and
 * a number. */
extern char data_020c7908[];
extern char data_020c7a04[];

typedef struct {
    unsigned int tag_start;  /* +0x00, 0xf1000000 observed (tag byte 0xf1 in top byte) */
    void        *payload_a;  /* +0x04, points to self+0x18 (payload follows header) */
    unsigned int count_a;    /* +0x08, observed 6 */
    void        *payload_b;  /* +0x0c, points to data_020c7a04 */
    unsigned int count_b;    /* +0x10, observed 4 */
    unsigned int tag_end;    /* +0x14, 0xf0000000 observed (tag byte 0xf0 in top byte) */
} data_020c78f0_t;

data_020c78f0_t gStaffRollScript = { 0xf1000000, &data_020c7908, 6, &data_020c7a04, 4, 0xf0000000 };
