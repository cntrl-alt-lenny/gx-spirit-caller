/* The script of the staff roll; Ov021_OpenStaffRoll starts it. Each pair is a list of commands and
 * a number. */
extern char gStaffRollEffectCommands[];
extern char gStaffRollBackgroundCommands[];

typedef struct {
    unsigned int tag_start;  /* +0x00, 0xf1000000 observed (tag byte 0xf1 in top byte) */
    void        *payload_a;  /* +0x04, points to self+0x18 (payload follows header) */
    unsigned int count_a;    /* +0x08, observed 6 */
    void        *payload_b;  /* +0x0c, points to gStaffRollBackgroundCommands */
    unsigned int count_b;    /* +0x10, observed 4 */
    unsigned int tag_end;    /* +0x14, 0xf0000000 observed (tag byte 0xf0 in top byte) */
} data_020c78f0_t;

data_020c78f0_t gStaffRollScript = { 0xf1000000, &gStaffRollEffectCommands, 6, &gStaffRollBackgroundCommands, 4, 0xf0000000 };
