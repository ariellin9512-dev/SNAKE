#define _DEFAULT_SOURCE
#include "serial.h"
#include <stdio.h>

#ifdef _WIN32
#include <windows.h>

static HANDLE h = INVALID_HANDLE_VALUE;

bool SerialOpen(const char *port) {
    char path[32];
    snprintf(path, sizeof(path), "\\\\.\\%s", port);
    h = CreateFileA(path, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, 0, NULL);
    if (h == INVALID_HANDLE_VALUE) return false;

    DCB dcb = {0};
    dcb.DCBlength = sizeof(dcb);
    GetCommState(h, &dcb);
    dcb.BaudRate = CBR_9600;
    dcb.ByteSize = 8;
    dcb.Parity   = NOPARITY;
    dcb.StopBits = ONESTOPBIT;
    SetCommState(h, &dcb);

    COMMTIMEOUTS t = {0};
    t.ReadIntervalTimeout = MAXDWORD;
    SetCommTimeouts(h, &t);
    return true;
}

int SerialReadChar(void) {
    if (h == INVALID_HANDLE_VALUE) return -1;
    char c;
    DWORD n = 0;
    if (ReadFile(h, &c, 1, &n, NULL) && n == 1) return c;
    return -1;
}

void SerialWriteChar(char c) {
    if (h == INVALID_HANDLE_VALUE) return;
    DWORD n = 0;
    WriteFile(h, &c, 1, &n, NULL);
}

void SerialClose(void) {
    if (h != INVALID_HANDLE_VALUE) CloseHandle(h);
    h = INVALID_HANDLE_VALUE;
}

#else
#include <fcntl.h>
#include <termios.h>
#include <unistd.h>

static int fd = -1;

bool SerialOpen(const char *port) {
    fd = open(port, O_RDWR | O_NOCTTY | O_NONBLOCK);
    if (fd < 0) return false;

    struct termios tty;
    tcgetattr(fd, &tty);
    cfsetispeed(&tty, B9600);
    cfsetospeed(&tty, B9600);
    cfmakeraw(&tty);
    tcsetattr(fd, TCSANOW, &tty);
    return true;
}

int SerialReadChar(void) {
    if (fd < 0) return -1;
    char c;
    if (read(fd, &c, 1) == 1) return c;
    return -1;
}

void SerialWriteChar(char c) {
    if (fd < 0) return;
    if (write(fd, &c, 1) < 0) return;
}

void SerialClose(void) {
    if (fd >= 0) close(fd);
    fd = -1;
}
#endif
