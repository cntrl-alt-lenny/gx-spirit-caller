/* Does nothing: called by Ov002_QueueCommand and Ov002_ReceiveCommand. Each region has its own
 * file. */
struct Ov002Command;
void Ov002_StoreCommandStub(struct Ov002Command *unused0) {
}
