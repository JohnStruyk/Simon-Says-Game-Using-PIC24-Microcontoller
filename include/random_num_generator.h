#ifndef RANDOM_NUM_GENERATOR_H
#define	RANDOM_NUM_GENERATOR_H

#ifdef	__cplusplus
extern "C" {
#endif
void reset_rand(); // Function to reset the random number generator
int gen_num(); // Function to generate a random number (index) from nums
unsigned long int get_color(int i); // Function to map an index to a specific color
unsigned long int rand_color(); // Function to select a random color using colors
#ifdef	__cplusplus
}
#endif

#endif	/* RANDOM_NUM_GENERATOR_H */

