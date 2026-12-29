#include "pico/stdlib.h"
#include "p02_app.h"

int main(void)
{
    p02_app_t app;
    p02_app_init(&app);

    for (;;) {
        (void)p02_app_step(&app, 50000u);
        tight_loop_contents();
    }
}
