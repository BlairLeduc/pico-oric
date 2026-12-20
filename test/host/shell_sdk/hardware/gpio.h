/* See ../README.md. */
#include <stdbool.h>
enum { GPIO_IN = 0, GPIO_OUT = 1 };
void gpio_init(unsigned gpio);
void gpio_set_dir(unsigned gpio, int out);
void gpio_pull_up(unsigned gpio);
bool gpio_get(unsigned gpio);
