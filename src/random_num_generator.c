#include "xc.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../include/random_num_generator.h"

#define NUM_COLORS 10

static int nums[NUM_COLORS] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
static int colors[NUM_COLORS] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
int rands_left = NUM_COLORS;


// Function to reset the random number generator
void reset_rand() {
    //srand(time(NULL)); // Seed the random number generator
    int i;
    for (i = 0; i < NUM_COLORS; i++) {
        nums[i] = i;
        colors[i] = i;
    }
    rands_left = NUM_COLORS;
}

// Function to generate a random number (index) from nums
int gen_num() {
    int i = rand() % NUM_COLORS;
    while (i != nums[i]) {
        i = rand() % NUM_COLORS;
    }
    nums[i] = NUM_COLORS;  // Mark as used
    rands_left--;
    if (rands_left == 0) {
        reset_rand();
    }
    return i;
}

// Function to map an index to a specific color
unsigned long int get_color(int i) {
    static const unsigned long int colors[NUM_COLORS] = {
        0xFF0000, // Red
        0x0000FF, // Blue
        0x3CB371, // Green
        0xEE82EE, // Pink
        0xFFA500, // Orange
        0x6A5ACD, // Purple
        0x75E7FF, // Teal
        0xFFFF00, // Yellow
        0xFFFFFF, // White
        0xA07C45  // Brown
    };
    if (i >= 0 && i < NUM_COLORS) {
        return colors[i];
    }
    return 0x000000; // Default color (black) for invalid index
}

// Function to select a random color using colors
unsigned long int rand_color() {
    int i = rand() % NUM_COLORS;
    while (i != colors[i]) {
        i = rand() % NUM_COLORS;
    }
    colors[i] = NUM_COLORS;  // Mark as used
    return get_color(i);
}
