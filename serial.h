#ifndef SERIAL_H
#define SERIAL_H

#include <stdbool.h>

bool SerialOpen(const char *port);
int  SerialReadChar(void);
void SerialWriteChar(char c);
void SerialClose(void);

#endif
