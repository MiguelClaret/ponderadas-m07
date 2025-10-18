#ifndef KEYBOARD_H
#define KEYBOARD_H
#include <stdint.h>

void keyboard_init();
int kb_pop(char* out);
void irq_handler(int irq); 

#endif
