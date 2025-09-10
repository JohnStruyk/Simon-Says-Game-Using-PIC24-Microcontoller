#include "xc.h"
#include "../random_num_generator.h"

#define NUM_COLORS 10

unsigned long int colors[NUM_COLORS];

void reset_game() {
    int i;
    for (i = 0; i < 10; i++) {
        colors[gen_num()] = get_color();
    }
}

int correct_guess (int guess, unsigned long int color) {
    if (colors[guess] == color) {
        return 1;
    }
    return 0;
}
