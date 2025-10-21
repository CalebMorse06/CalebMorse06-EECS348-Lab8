// EECS 348 Lab 8 - Task 1: NFL Score Possibilities
// Build command example: gcc -Wall -Wextra -Wpedantic -std=c17 -o score score.c
// Code Writen by ChatGPT, verified by Caleb Morse

#include <stdio.h>   // for input/output (printf, fgets, etc.)
#include <stdlib.h>  // for strtol (string-to-long conversion)
#include <ctype.h>   // for isspace (check if char is whitespace)
#include <string.h>  // for string handling (strcspn)
#include <errno.h>   // for error handling from strtol

// This helper function safely reads an integer from user input.
// It keeps asking until the user enters a valid integer (e.g., 25 or 100).
static int read_int_or_retry(const char *prompt, long *out) {
    char buf[256];  // buffer to hold user input (max 255 chars + null terminator)
    for (;;) {      // infinite loop until we get valid input
        fputs(prompt, stdout);                // print prompt without newline
        if (!fgets(buf, sizeof buf, stdin))   // read line of input; NULL means EOF
            return 0;                         // if EOF (Ctrl+D), stop and return 0

        buf[strcspn(buf, "\r\n")] = '\0';     // remove any newline characters at end

        char *end = NULL;                     // will point to first invalid char in input
        errno = 0;                            // reset error flag before conversion
        long v = strtol(buf, &end, 10);       // try to convert input to long integer

        if (errno == 0) {                     // if no conversion error
            // skip any trailing spaces after the number
            while (*end && isspace((unsigned char)*end))
                end++;
            if (*end == '\0') {               // if nothing but spaces after the number
                *out = v;                     // store valid number in 'out'
                return 1;                     // success
            }
        }
        puts("Invalid input. Please enter an integer."); // otherwise, reprompt
    }
}

int main(void) {
    for (;;) {  // keep asking for scores until user enters 1
        long score = 0;

        // ask user for score, handle EOF (Ctrl+D)
        if (!read_int_or_retry("Enter the NFL score (Enter 1 to stop): ", &score)) {
            puts("\nGoodbye.");  // friendly exit message
            return 0;            // end program
        }

        if (score == 1)          // stop condition as per assignment
            break;

        if (score < 0) {         // negative numbers are invalid
            puts("Invalid: score cannot be negative.\n");
            continue;            // go back to the start of the loop
        }

        // print header for this score
        printf("Possible combinations of scoring plays if a team’s score is %ld:\n", score);

        // define scoring play values:
        // 8 = TD + 2pt, 7 = TD + FG, 6 = plain TD, 3 = field goal, 2 = safety
        int found = 0; // flag to track if at least one combo was found

        // loop over all possible counts for each scoring play
        for (int td2 = 0; td2 <= score / 8; ++td2) {        // TD + 2pt combos
            for (int tdfg = 0; tdfg <= score / 7; ++tdfg) {  // TD + FG combos
                for (int td = 0; td <= score / 6; ++td) {    // plain TD combos
                    for (int fg = 0; fg <= score / 3; ++fg) { // FG combos
                        // compute points used so far
                        int used = 8 * td2 + 7 * tdfg + 6 * td + 3 * fg;
                        int rem = (int)score - used;  // points remaining to reach target

                        if (rem < 0)
                            break;                    // no need to continue if overshot

                        if (rem % 2 != 0)
                            continue;                 // remaining must be even (safeties = 2 pts)

                        int saf = rem / 2;            // how many safeties fill the rest
                        if (saf < 0)
                            continue;                 // ignore invalid (shouldn't happen)

                        // print one valid combination line
                        printf("%d TD + 2pt, %d TD + FG, %d TD, %d 3pt FG, %d Safety\n",
                               td2, tdfg, td, fg, saf);
                        found = 1;                    // mark that we found at least one
                    }
                }
            }
        }

        // if no valid combination found for that score
        if (!found)
            puts("No combinations found.");

        putchar('\n'); // add a blank line for spacing before next input
    }

    return 0; // program done
}
