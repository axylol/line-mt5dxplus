#include "touch.h"
#include "shared/line.h"

bool touched = false;
int touchX = 0;
int touchY = 0;

int touchio_touchX = 0;
int touchio_touchY = 0;
bool touchio_touched = false;
bool touchio_lastTouched = false;

int TouchIo_CreateInstance() {
    return 1;
}

bool TouchIo_IsOn() {
    return 1;
}

int TouchIo_IsError() {
    return 0;
}

int TouchIo_IsBoot() {
    return 1;
}

bool TouchIo_IsTouch() {
    return touchio_touched;
}

int TouchIo_GetX() {
    return touchio_touchX;
}

int TouchIo_GetY() {
    return touchio_touchY;
}

bool TouchIo_IsNotLastTouchAndTouch() {
    return !touchio_lastTouched && touchio_touched;
}

bool TouchIo_IsLastTouchAndNotTouch() {
    return touchio_lastTouched && !touchio_touched;
}

void TouchIo_Update() {
    touchio_lastTouched = touchio_touched;
    touchio_touchX = touchX;
    touchio_touchY = touchY;
    touchio_touched = touched;
}

void touch_update(bool state, int x, int y) {
    touched = state;
    touchX = x;
    touchY = y;
}

void touch_init() {
    Line::Hook((void *)0x80f71a0, (void*)TouchIo_CreateInstance);
    Line::Hook((void *)0x80f1c30, (void*)TouchIo_IsOn);
    Line::Hook((void *)0x80f1c40, (void*)TouchIo_IsError);
    Line::Hook((void *)0x80f1d20, (void*)TouchIo_IsBoot);
    Line::Hook((void *)0x80f1d40, (void*)TouchIo_IsTouch);
    Line::Hook((void *)0x80f1d60, (void*)TouchIo_GetX);
    Line::Hook((void *)0x80f1d80, (void*)TouchIo_GetY);
    
    Line::Hook((void *)0x80f1da0, (void*)TouchIo_IsNotLastTouchAndTouch);
    Line::Hook((void *)0x80f1dd0, (void*)TouchIo_IsLastTouchAndNotTouch);

    Line::Hook((void *)0x80f1fc0, (void*)TouchIo_Update);
}