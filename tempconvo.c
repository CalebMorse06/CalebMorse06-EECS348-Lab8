// EECS 348 Lab 8 - Task 2: Temperature Conversion + Categorization
// Build command example: gcc -Wall -Wextra -Wpedantic -std=c17 -o tempconv tempconv.c
// Code Writen by ChatGPT, verified by Caleb Morse 

#include <stdio.h>   // for printf, fgets, etc.
#include <stdlib.h>  // for strtod (string to double conversion)
#include <ctype.h>   // for toupper, isspace
#include <string.h>  // for string handling
#include <errno.h>   // for error checking from strtod

// --- Helper function to read a line of input safely ---
static int read_line(const char *prompt, char *out, size_t n) {
    fputs(prompt, stdout);           // print the question (no newline)
    if (!fgets(out, n, stdin))       // read user input
        return 0;                    // stop if user ends input (Ctrl+D)
    out[strcspn(out, "\r\n")] = '\0';// remove newline or carriage return
    return 1;
}

// --- Helper function to read a floating-point number safely ---
static int read_double(const char *prompt, double *out) {
    char buf[256];                   // input buffer
    for (;;) {
        if (!read_line(prompt, buf, sizeof buf)) // read input line
            return 0;                // stop if EOF
        char *end = NULL;
        errno = 0;                   // reset error flag
        double v = strtod(buf, &end);// try converting to double
        if (errno == 0) {            // conversion succeeded?
            while (*end && isspace((unsigned char)*end))
                end++;               // skip spaces after number
            if (*end == '\0') {      // if nothing but spaces afterward
                *out = v;            // store result
                return 1;            // success
            }
        }
        puts("Invalid number. Try again."); // re-prompt for bad input
    }
}

// --- Helper to read one of the valid scales (C, F, K) ---
static char read_scale(const char *prompt) {
    char buf[32];
    for (;;) {
        if (!read_line(prompt, buf, sizeof buf))
            return 0;                // end if user quits
        // convert everything to uppercase for easy comparison
        for (size_t i = 0; i < strlen(buf); ++i)
            buf[i] = (char)toupper((unsigned char)buf[i]);
        // accept only C, F, or K
        if (strcmp(buf, "C") == 0 || strcmp(buf, "F") == 0 || strcmp(buf, "K") == 0)
            return buf[0];
        puts("Invalid scale. Enter C, F, or K."); // re-prompt on bad input
    }
}

// --- Ensure the entered temperature isn't below absolute zero ---
static int validate_absolute_zero(double val, char scale) {
    switch (scale) {
        case 'K': return val >= 0.0;          // Kelvin can't go below 0
        case 'C': return val >= -273.15;      // -273.15°C = 0 K
        case 'F': return val >= -459.67;      // -459.67°F = 0 K
        default:  return 0;                   // safety fallback
    }
}

// --- Conversion helper functions between temperature scales ---
static double c_to_f(double c){ return c * 9.0 / 5.0 + 32.0; }
static double f_to_c(double f){ return (f - 32.0) * 5.0 / 9.0; }
static double c_to_k(double c){ return c + 273.15; }
static double k_to_c(double k){ return k - 273.15; }

// --- Convert any input value to Celsius ---
static double to_c(double v, char from) {
    if (from == 'C') return v;
    if (from == 'F') return f_to_c(v);
    return k_to_c(v); // if 'K'
}

// --- Convert from Celsius to desired output scale ---
static double from_c(double c, char to) {
    if (to == 'C') return c;
    if (to == 'F') return c_to_f(c);
    return c_to_k(c); // if 'K'
}

// --- Determine temperature category based on Celsius value ---
static const char* category_for_c(double c) {
    if (c < 0.0)            return "Freezing";      // below 0°C
    else if (c < 10.0)      return "Cold";          // 0°C ≤ c < 10°C
    else if (c < 25.0)      return "Comfortable";   // 10°C ≤ c < 25°C
    else if (c < 35.0)      return "Hot";           // 25°C ≤ c < 35°C
    else                    return "Extreme Heat";  // ≥ 35°C
}

// --- Provide a simple weather suggestion for each category ---
static const char* advisory_for_category(const char *cat) {
    if (!strcmp(cat, "Freezing"))       return "Wear a heavy coat.";
    if (!strcmp(cat, "Cold"))           return "Wear a jacket.";
    if (!strcmp(cat, "Comfortable"))    return "Enjoy the weather!";
    if (!strcmp(cat, "Hot"))            return "Drink lots of water!";
    return "Stay indoors and keep cool!"; // default for extreme heat
}

int main(void) {
    double value = 0.0; // temperature entered by user

    // Step 1: get numeric value
    if (!read_double("Enter the temperature value: ", &value))
        return 0;

    // Step 2: get source scale (C, F, or K)
    char from = read_scale("Enter the original scale (C, F, or K): ");

    // Step 3: get target scale
    char to   = read_scale("Enter the scale to convert to (C, F, or K): ");

    // Step 4: check absolute zero constraint
    if (!validate_absolute_zero(value, from)) {
        puts("Invalid input: below absolute zero for the given scale.");
        return 0; // stop early
    }

    // Step 5: convert temperature using helper functions
    double c = to_c(value, from);       // convert to Celsius first
    double converted = from_c(c, to);   // then to target scale

    // Step 6: display results neatly
    printf("Converted temperature: %.2f %c\n", converted, to);

    // Step 7: categorize temperature based on Celsius value
    const char *cat = category_for_c(c);
    printf("Temperature category: %s\n", cat);

    // Step 8: print matching weather advisory
    printf("Weather advisory: %s\n", advisory_for_category(cat));

    return 0; // all done
}
