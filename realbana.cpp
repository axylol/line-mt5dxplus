#include "bana.h"
#include <string.h>
#include <sys/time.h>
#include "shared/line.h"
#include "shared/input.h"
#include "shared/config.h"
#include <windows.h>

#define FAKE_HANDLE 676767

HANDLE icsdrvHandle = INVALID_HANDLE_VALUE;

int jmp_icsdrv_uart_open(int *retHandle, char *device)
{
    if (strcmp(device, "/dev/ttyS3") != 0)
        return 9;

    HANDLE handle = CreateFileA("COM4", GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (handle == INVALID_HANDLE_VALUE)
    {
        printf("REALBANA cant open device at COM4\n");
        return 9;
    }
    icsdrvHandle = handle;

    *retHandle = FAKE_HANDLE;
    return 0;
}

int jmp_icsdrv_uart_close(int handle)
{
    if (handle == FAKE_HANDLE)
    {
        if (icsdrvHandle != INVALID_HANDLE_VALUE)
        {
            CloseHandle(icsdrvHandle);
            icsdrvHandle = INVALID_HANDLE_VALUE;
        }
    }
    return 0;
}

int utl_get_time_msec()
{
    struct timeval tv;
    gettimeofday(&tv, 0);
    return 1000 * tv.tv_sec + tv.tv_usec / 1000;
}

uint32_t utl_get_rest_timeout(int start, uint32_t timeout, int *msec)
{
    *msec = utl_get_time_msec();
    uint32_t diff = *msec - start;
    if (diff < timeout)
        return timeout - diff;
    else
        return 0;
}

int jmp_icsdrv_uart_write(int handle, void *data, uint32_t length, int startTime, uint32_t timeout)
{
    if (handle != FAKE_HANDLE)
        return 6;
    if (!data)
        return 6;
    int currentTime;
    uint32_t offset = 0;
    while (true)
    {
        DWORD written;
        if (!WriteFile(icsdrvHandle, (void *)((uintptr_t)data + offset), length - offset, &written, NULL))
            return 9;
        offset += written;
        if (utl_get_rest_timeout(startTime, timeout, &currentTime) == 0)
        {
            if (offset >= length)
                return 0;
            return 13;
        }
        if (offset >= length)
            return 0;
    }
}

int jmp_icsdrv_uart_read(int handle, uint32_t readLength, uint32_t maxDataLength, void *data, uint32_t *totalRead, int startTime, uint32_t timeout)
{
    if (handle != FAKE_HANDLE)
        return 6;
    if (!data)
        return 6;
    if (readLength > maxDataLength)
        return 6;
    int currentTime;
    uint32_t offset = 0;
    while (true)
    {
        DWORD read;
        if (!ReadFile(icsdrvHandle, (LPVOID)((uintptr_t)data + offset), maxDataLength - offset, &read, NULL))
            return 9;
        offset += read;
        if (utl_get_rest_timeout(startTime, timeout, &currentTime) == 0)
        {
            if (offset >= readLength)
            {
                if (totalRead)
                    *totalRead = offset;
                return 0;
            }
            return 13;
        }
        if (offset >= readLength)
        {
            if (totalRead)
                *totalRead = offset;
            return 0;
        }
    }
}

int jmp_icsdrv_uart_set_speed(int handle, int rate)
{
    if (handle != FAKE_HANDLE)
        return 6;

    DCB dcb;
    ZeroMemory(&dcb, sizeof(DCB));
    dcb.DCBlength = sizeof(DCB);
    if (!GetCommState(icsdrvHandle, &dcb))
        return 9;

    //*((DWORD *)((uintptr_t)&dcb + 8)) &= 0xFFFF8F81;

    dcb.fParity = FALSE;
    dcb.fOutxCtsFlow = FALSE;
    dcb.fOutxDsrFlow = FALSE;
    dcb.fDtrControl = DTR_CONTROL_DISABLE;
    dcb.fDsrSensitivity = FALSE;
    dcb.fRtsControl = RTS_CONTROL_DISABLE;
    dcb.fAbortOnError = FALSE;

    dcb.ByteSize = 8;
    dcb.Parity = NOPARITY;
    dcb.StopBits = ONESTOPBIT;
    dcb.BaudRate = rate;

    if (!SetCommState(icsdrvHandle, &dcb))
        return 9;
    if (!SetCommMask(icsdrvHandle, 0))
        return 9;

    COMMTIMEOUTS timeouts;
    ZeroMemory(&timeouts, sizeof(COMMTIMEOUTS));
    timeouts.ReadIntervalTimeout = 10;
    timeouts.ReadTotalTimeoutMultiplier = 0;
    timeouts.ReadTotalTimeoutConstant = 10;
    timeouts.WriteTotalTimeoutMultiplier = 1;
    timeouts.WriteTotalTimeoutConstant = 10;
    if (!SetCommTimeouts(icsdrvHandle, &timeouts))
        return 9;

    return 0;
}

int jmp_icsdrv_uart_clear_rx_queue(int handle)
{
    if (handle == FAKE_HANDLE)
        PurgeComm(icsdrvHandle, PURGE_RXABORT | PURGE_RXCLEAR);
    return 0;
}

int jmp_icsdrv_uart_drain_tx_queue(int handle)
{
    if (handle == FAKE_HANDLE)
        FlushFileBuffers(icsdrvHandle);
    return 0;
}

void realbana_init()
{
    Line::Hook((void *)0xaa71df4, (void *)jmp_icsdrv_uart_open);
    Line::Hook((void *)0xaa71e7b, (void *)jmp_icsdrv_uart_close);
    Line::Hook((void *)0xaa71eb0, (void *)jmp_icsdrv_uart_write);
    Line::Hook((void *)0xaa720b4, (void *)jmp_icsdrv_uart_read);
    Line::Hook((void *)0xaa722c0, (void *)jmp_icsdrv_uart_set_speed);
    Line::Hook((void *)0xaa7240f, (void *)jmp_icsdrv_uart_clear_rx_queue);
    Line::Hook((void *)0xaa7251a, (void *)jmp_icsdrv_uart_drain_tx_queue);
}