#ifndef FIRST_TERMINAL_H
#define FIRST_TERMINAL_H

void terminal_enable_raw_mode(void);
void terminal_disable_raw_mode(void);
int terminal_read_key(void);

#endif
