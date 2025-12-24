#ifndef MK_COMMON_H
#define MK_COMMON_H

#include <Arduino.h>

/* Direction used by joystick, potentiometer, encoder, etc. */
typedef enum {
    CW  = 0,
    CCW = 1
} direction_t;


#include <limits.h>
/* Encoder direction */
enum encoder_dir_t {
    ENCODER_NONE = 0,
    CLOCKWISE,
    COUNTERCLOCKWISE
};

#endif
