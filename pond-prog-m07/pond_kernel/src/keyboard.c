#include "keyboard.h"
#include "util.h"
#include "pic.h"

#define KBUF_SZ 64
static volatile char kbuf[KBUF_SZ];
static volatile uint8_t khead = 0, ktail = 0;

static const char keymap[128] = {
    0,27,'1','2','3','4','5','6','7','8','9','0','-','=', '\b',
   '\t','q','w','e','r','t','y','u','i','o','p','[',']','\n',0,
   'a','s','d','f','g','h','j','k','l',';','\'','`',0,'\\',
   'z','x','c','v','b','n','m',',','.','/',0,'*',0,' ',
   0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0
};

static void kb_push(char c) {
    uint8_t nh = (uint8_t)((khead + 1) & (KBUF_SZ - 1));
    if (nh != ktail) { kbuf[khead] = c; khead = nh; }
}

int kb_pop(char* out) {
    if (khead == ktail) return 0;
    *out = kbuf[ktail];
    ktail = (uint8_t)((ktail + 1) & (KBUF_SZ - 1));
    return 1;
}

void irq_handler(int irq) {
    if (irq == 1) {
        uint8_t sc = inb(0x60);
        if (!(sc & 0x80)) {
            char c = keymap[sc];
            if (c) kb_push(c);
        }
    }
    pic_eoi(irq);
}

void keyboard_init() {
}
