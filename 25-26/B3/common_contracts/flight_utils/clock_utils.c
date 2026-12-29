#include "clock_utils.h"
#include "clock_abstraction.h"

void clock_init(void) {
    b3_clock_init();
}

unsigned int clock_get_value(void) {
    return (unsigned int)b3_clock_get_us();
}
