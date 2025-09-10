#ifndef RESET_GAME_H
#define	RESET_GAME_H

#ifdef	__cplusplus
extern "C" {
#endif
void reset_game(); // Function to reset the game state
int correct_guess (int guess, unsigned long int color); // Check if the guess is correct
#ifdef	__cplusplus
}
#endif

#endif	/* RESET_GAME_H */

