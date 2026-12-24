/* data_ov002_022c8354: the last five steps of func_ov002_022651c4, called one after the other.
 * Each gets the player and returns 0 while it is not done. */
typedef int DuelStep();

extern DuelStep func_ov002_02264fcc;
extern DuelStep func_ov002_02264fe4;
extern DuelStep func_ov002_02264ffc;
extern DuelStep func_ov002_02265014;
extern DuelStep func_ov002_022650c0;

DuelStep *const data_ov002_022c8354[5] = {
    func_ov002_02264fcc,
    func_ov002_02264fe4,
    func_ov002_02264ffc,
    func_ov002_02265014,
    func_ov002_022650c0,
};
