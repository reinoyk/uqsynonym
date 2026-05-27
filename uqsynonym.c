/** @file uqsynonym.c
 * @author Reino KUSUMANEGARA (55022031)
 * @brief Prints synonyms of a given word based on a thesaurus file.
 * @ai Wrote Comments
 * @aitool Gemini
 */

#include <csse2310a1.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#define MAX_LINE_LEN 2048
#define EXIT_FILE_ERR 3
#define EXIT_INVALID_EXPR 18
#define MIN_QUERY_LEN 2
#define MAX_QUERY_LEN 12
#define EXIT_NO_SYNONYMS 7

/**
 * @brief Holds parsed command line settings.
 * @ai Wrote Comments
 * @aidetails AI was used to internal comments.
 */
typedef struct {
    bool orderFlag; /**< True if the --order flag is specified */
    char* filename; /**< Path to the thesaurus file */
    int startIndex; /**< Index in argv where clues/queries begin */
} Config;

/**
 * @brief Holds the loaded thesaurus data in memory.
 * @ai Wrote Comments
 * @aidetails AI was used to internal comments.
 */
typedef struct {
    char*** lines; /**< Array of word arrays in the thesaurus file */
    int numLines; /**< Total number of lines in the file */
} Thesaurus;

/**
 * @brief Prints usage error to stderr and exits with status 2.
 * @ai Not Used
 */
void print_usage_error(void)
{
    fprintf(stderr,
            "Usage: uqsynonym [--order] [--synfile filename] "
            "[clue|query ...]\n");
    exit(2);
}

/**
 * @brief Parses command line arguments and checks for usage errors.
 *
 * @param argc The number of command line arguments.
 * @param argv The array of command line arguments.
 * @return Config struct containing parsed flags and filename.
 * @ai Wrote Comments
 * @aidetails AI was used to generate the internal step-by-step comments.
 */
Config parse_command_line(int argc, char** argv)
{
    // Set default configuration values
    Config config;
    config.orderFlag = false;
    config.filename = "/local/courses/csse2310/etc/roget";
    config.startIndex = -1;

    bool synfileFlag = false;

    // Loop through all command line arguments
    for (int i = 1; i < argc; i++) {
        // Empty strings are strictly prohibited
        if (strlen(argv[i]) == 0) {
            print_usage_error();
        }

        // Handle the --order flag
        if (strcmp(argv[i], "--order") == 0) {
            if (config.orderFlag) {
                print_usage_error();
            }
            config.orderFlag = true;
        } else if (strcmp(argv[i], "--synfile") == 0) {
            // Handle the --synfile flag and its accompanying filename argument
            if (synfileFlag || i + 1 >= argc || strlen(argv[i + 1]) == 0) {
                print_usage_error();
            }
            config.filename = argv[i + 1];
            i++;
            synfileFlag = true;
        } else if (strncmp(argv[i], "--", 2) == 0) {
            // Any other argument starting with -- is an invalid option
            print_usage_error();
        } else {
            // When reached the first clue or query, stop parsing options
            config.startIndex = i;
            break;
        }
    }

    return config;
}

/**
 * @brief Opens the thesaurus file, reads it line by line, and splits words.
 *
 * @param filename The path to the thesaurus file to open.
 * @return Thesaurus struct containing the parsed lines and words.
 * @ai Wrote Comments
 * @aidetails AI helped confirmings my string splitting logic and wrote internal
 * comments.
 */
Thesaurus open_file(const char* filename)
{
    // Attempt to open the specified thesaurus file for reading
    FILE* file = fopen(filename, "r");

    // If the file cannot be opened, print an error and exit with status 3
    if (file == NULL) {
        fprintf(stderr, "uqsynonym: can't open file \"%s\" for reading\n",
                filename);
        exit(EXIT_FILE_ERR);
    }

    // Initialize an empty Thesaurus struct to store the parsed data
    Thesaurus thesaurus;
    thesaurus.lines = NULL;
    thesaurus.numLines = 0;

    char buffer[MAX_LINE_LEN];

    // Read the file line by line until the end of the file (EOF) is reached
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0'; // Remove newline character

        char* lineCopy = malloc(strlen(buffer) + 1);
        if (lineCopy != NULL) {
            strcpy(lineCopy, buffer); // Copy buffer into memory for splitting
        }

        // Split the current line into an array of words using the provided
        // library
        size_t numWords;
        char** words = split_string_on_comma(lineCopy, &numWords);

        // Dynamically expand the lines array to accommodate the new row
        thesaurus.lines = realloc(
                thesaurus.lines, (thesaurus.numLines + 1) * sizeof(char**));

        // Store the parsed word array into the thesaurus and increment the
        // counter
        thesaurus.lines[thesaurus.numLines] = words;
        thesaurus.numLines++;
    }

    fclose(file);
    return thesaurus;
}

/**
 * @brief Comparator function for qsort to sort strings alphabetically.
 * @param a Pointer to the first string pointer.
 * @param b Pointer to the second string pointer.
 * @return int Comparison result (negative, 0, or positive).
 * @ai Debugging
 * @aidetails AI helped make this function from the original logic so it can
 * reduce the complexity
 */
int cmp_strings(const void* a, const void* b)
{
    const char* strA = *(const char**)a;
    const char* strB = *(const char**)b;
    return strcmp(strA, strB);
}

/**
 * @brief Searches the thesaurus and prints synonyms of a specific length.
 * @param clueStr The isolated word to search for.
 * @param numLength The required character length of the synonyms.
 * @param thesaurus The loaded thesaurus database.
 * @param orderFlag Whether to sort the resulting synonyms.
 * @return int 0 if found, EXIT_NO_SYNONYMS if not found.
 * @ai Wrote Comments
 * @aidetails AI generated standard doxygen comments for this extracted helper
 * function.
 */
int search_length_synonyms(
    const char* clueStr, int numLength, Thesaurus thesaurus, bool orderFlag)
{
    char** matches = NULL;
    int matchCount = 0; // Array to hold matching synonyms

    // Iterate through every line
    for (int i = 0; i < thesaurus.numLines; i++) {
        bool wordOnThisLine = false;
        // Scan the current line to see if our target word
        for (int k = 0; thesaurus.lines[i][k] != NULL; k++) {
            if (strcasecmp(clueStr, thesaurus.lines[i][k]) == 0) {
                wordOnThisLine = true;
                break;
            }
        }
        // If the target word was on this line, find and print valid synonyms
        if (wordOnThisLine) {
            // Iterate through the line again to check every word
            for (int j = 0; thesaurus.lines[i][j] != NULL; j++) {

                // To check must be a different word of exact length
                if (strcasecmp(clueStr, thesaurus.lines[i][j]) != 0
                        && strlen(thesaurus.lines[i][j]) == (size_t)numLength) {
                    matches = realloc(matches,
                            (matchCount + 1)
                                    * sizeof(char*)); // Dynamically expand the
                                                      // matches array
                    matches[matchCount++]
                            = thesaurus.lines[i][j]; // Store to our array
                }
            }
        }
    }

    if (matchCount == 0) {
        printf("##### Synonyms of \"%s\" (length %d): None found\n", clueStr,
                numLength);
        return EXIT_NO_SYNONYMS;
    }
    printf("##### Synonyms of \"%s\" (length %d):\n", clueStr, numLength);

    if (orderFlag) {
        qsort(matches, matchCount, sizeof(char*), cmp_strings);
    }
    // Print all the valid synonyms we found
    for (int i = 0; i < matchCount; i++) {
        printf("%s\n", matches[i]);
    }

    free(matches);
    return 0;
}

/**
 * @brief Prints invalid length query error and returns exit status.
 * @param expr The invalid expression.
 * @return int EXIT_INVALID_EXPR (18)
 * @ai Not Used
 */
int print_length_error(const char* expr)
{
    fprintf(stderr,
            "Query \"%s\" is not valid. Lengths must be numbers between 2 and "
            "12.\n",
            expr);
    return EXIT_INVALID_EXPR;
}

/**
 * @brief Helper function to validate length queries.
 * @param hPtr Pointer to the hash character.
 * @param expr The original expression string.
 * @param thesaurus The loaded thesaurus database.
 * @param orderFlag Whether to sort the resulting synonyms.
 * @return int Exit status (0 if valid, 18 if invalid, 7 if none found).
 * @ai Debugging
 * @ai Wrote Comments
 * @aidetails AI helped extract the search logic to fix a 50-line limit
 * stylecheck warning and added internal comments.
 */
int validate_length_query(
        char* hPtr, const char* expr, Thesaurus thesaurus, bool orderFlag)
{
    // 1. Calculate the length of the string strictly following the '#' symbol
    size_t stringLength = strlen(hPtr + 1);

    // 2. Reject if there is no number, or if the number starts with a leading
    // zero (e.g., "#05")
    if (stringLength == 0 || (hPtr + 1)[0] == '0') {
        return print_length_error(expr);
    }

    // 3. Ensure every single character after the '#' is a valid numeric digit
    for (size_t i = 0; i < stringLength; i++) {
        if (!isdigit((unsigned char)(hPtr + 1)[i])) {
            return print_length_error(expr);
        }
    }

    // 4. Convert the validated digit string into an integer
    int numLength = atoi(hPtr + 1);

    // 5. Check if the integer falls outside the allowed 2-12 range
    if (numLength < MIN_QUERY_LEN || numLength > MAX_QUERY_LEN) {
        return print_length_error(expr);
    }

    // 6. Isolate the actual word from the expression (everything before the
    // '#')
    size_t clueLen = hPtr - expr;

    // Create an array perfectly sized to hold the word plus the null terminator
    char clueStr[clueLen + 1];

    // Copy just the word part into our new array
    strncpy(clueStr, expr, clueLen);
    clueStr[clueLen] = '\0';

    // 7. Pass the validated data to the helper function to do the actual
    // searching
    return search_length_synonyms(clueStr, numLength, thesaurus, orderFlag);
}

/**
 * @brief Checks if a single word matches a given wildcard pattern.
 * @param word The word to check.
 * @param pattern The wildcard pattern.
 * @param patLen The length of the pattern.
 * @return true if the word matches the pattern, false otherwise.
 * @ai Wrote Comments
 * @aidetails AI generated standard doxygen comments for this helper.
 */
bool is_pattern_match(const char* word, const char* pattern, size_t patLen)
{
    if (strlen(word) != patLen) {
        return false;
    }

    for (size_t c = 0; c < patLen; c++) {
        // If it's not a wildcard dot, the characters must match
        // (case-insensitive)
        if (pattern[c] != '.'
                && tolower((unsigned char)word[c])
                        != tolower((unsigned char)pattern[c])) {
            return false;
        }
    }
    return true;
}

/**
 * @brief Searches the thesaurus and prints synonyms matching a pattern.
 * @param clueStr The isolated word to search for.
 * @param patternStr The wildcard pattern to match against.
 * @param thesaurus The loaded thesaurus database.
 * @param orderFlag Whether to sort the resulting synonyms.
 * @return int 0 if found, EXIT_NO_SYNONYMS if not found.
 * @ai Wrote Comments
 * @aidetails AI generated standard doxygen comments for this extracted helper
 * function, also extracted pattern matching to fix size/complexity warning.
 */
int search_pattern_synonyms(const char* clueStr, const char* patternStr,
        Thesaurus thesaurus, bool orderFlag)
{
    char** matches = NULL; // Allocated array to hold matching synonyms
    int matchCount = 0; // Counter for the number of matches found
    size_t patLen = strlen(patternStr);

    for (int i = 0; i < thesaurus.numLines; i++) {
        bool wordOnThisLine = false;

        for (int k = 0; thesaurus.lines[i][k] != NULL; k++) {
            if (strcasecmp(clueStr, thesaurus.lines[i][k]) == 0) {
                wordOnThisLine = true;
                break;
            }
        }

        if (wordOnThisLine) {
            for (int j = 0; thesaurus.lines[i][j] != NULL; j++) {
                char* word = thesaurus.lines[i][j];

                // Use the new helper function to check for pattern match
                if (strcasecmp(clueStr, word) != 0
                        && is_pattern_match(word, patternStr, patLen)) {
                    matches = realloc(
                            matches, (matchCount + 1) * sizeof(char*));
                    matches[matchCount++] = word;
                }
            }
        }
    }

    if (matchCount == 0) {
        printf("##### Synonyms of \"%s\" (matching pattern \"%s\"): None "
               "found\n",
                clueStr, patternStr);
        return EXIT_NO_SYNONYMS;
    }

    printf("##### Synonyms of \"%s\" (matching pattern \"%s\"):\n", clueStr,
            patternStr);

    if (orderFlag) {
        qsort(matches, matchCount, sizeof(char*), cmp_strings);
    }

    for (int i = 0; i < matchCount; i++) {
        printf("%s\n", matches[i]);
    }

    free(matches);
    return 0;
}

/**
 * @brief Helper function to validate pattern queries.
 * @param sPtr Pointer to the slash character.
 * @param expr The original expression string.
 * @param thesaurus The loaded thesaurus database.
 * @param orderFlag Whether to sort the resulting synonyms.
 * @return int Exit status (0 if valid, 18 if invalid, 7 if none found).
 * @ai Debugging
 * @ai Wrote Comments
 * @aidetails AI helped extract search logic to fix line limits and added
 * internal comments.
 */
int validate_pattern_query(
        char* sPtr, const char* expr, Thesaurus thesaurus, bool orderFlag)
{
    // 1. Isolate the pattern string that comes right after the '/' symbol
    char* queryStr = sPtr + 1;
    size_t queryLength = strlen(queryStr);

    // 2. Ensure the total pattern length is within the valid bounds (2 to 12
    // characters)
    if (queryLength < MIN_QUERY_LEN || queryLength > MAX_QUERY_LEN) {
        fprintf(stderr,
                "Query \"%s\" is invalid. Patterns must contain 2 to 12 "
                "letters/wildcards - with at least one wildcard.\n",
                expr);
        return EXIT_INVALID_EXPR;
    }

    // Keep track of how many wildcard dots we find in the pattern
    int dotCount = 0;

    // 3. Loop through the pattern to verify every single character
    for (size_t i = 0; i < queryLength; i++) {
        if (queryStr[i] == '.') {
            dotCount++; // Tally the wildcards
        } else if (!isalpha((unsigned char)queryStr[i])) {
            // Reject any character that isn't a dot or an alphabetical letter
            fprintf(stderr,
                    "Query \"%s\" is invalid. Patterns must contain 2 to 12 "
                    "letters/wildcards - with at least one wildcard.\n",
                    expr);
            return EXIT_INVALID_EXPR;
        }
    }

    // 4. A valid pattern query MUST contain at least one wildcard dot
    if (dotCount == 0) {
        fprintf(stderr,
                "Query \"%s\" is invalid. Patterns must contain 2 to 12 "
                "letters/wildcards - with at least one wildcard.\n",
                expr);
        return EXIT_INVALID_EXPR;
    }

    // Isolate the actual word before the '/'
    size_t clueLen = sPtr - expr;
    char clueStr[clueLen + 1];
    strncpy(clueStr, expr, clueLen);
    clueStr[clueLen] = '\0';

    // Pass data to the search helper
    return search_pattern_synonyms(clueStr, queryStr, thesaurus, orderFlag);
}

/**
 * @brief Searches the thesaurus for a pure clue and prints its synonyms.
 * @param clue The word to search for.
 * @param thesaurus The loaded thesaurus database.
 * @param orderFlag Whether to sort the resulting synonyms.
 * @return int 0 if found, EXIT_NO_SYNONYMS if not found.
 * @ai Wrote Comments
 * @ai Debugging
 * @aidetails AI helped fix a bug to make matching case-insensitive and search
 * the whole line.
 */
int process_clue(const char* clue, Thesaurus thesaurus, bool orderFlag)
{
    char** matches = NULL; // Allocated array to hold matching synonyms
    int matchCount = 0; // Counter

    for (int i = 0; i < thesaurus.numLines; i++) {
        char** wordsArray = thesaurus.lines[i];
        bool wordOnThisLine = false;

        // Loop through the line to see if the clue exists
        for (int k = 0; wordsArray[k] != NULL; k++) {
            if (strcasecmp(clue, wordsArray[k]) == 0) {
                wordOnThisLine = true;
                break;
            }
        }

        // If the clue was found on this line, print the other words
        if (wordOnThisLine) {
            // Loop through the line again to print the synonyms
            for (int j = 0; wordsArray[j] != NULL; j++) {
                // Print every word EXCEPT the clue itself
                if (strcasecmp(clue, wordsArray[j]) != 0) {
                    matches = realloc(
                            matches, (matchCount + 1) * sizeof(char*));
                    matches[matchCount++] = wordsArray[j];
                }
            }
        }
    }

    // If we found no synonyms, print the error message and the status
    if (matchCount == 0) {
        printf("##### Synonyms of \"%s\": None found\n", clue);
        return EXIT_NO_SYNONYMS;
    }

    printf("##### Synonyms of \"%s\":\n", clue);

    // Sort if --order is on
    if (orderFlag) {
        qsort(matches, matchCount, sizeof(char*), cmp_strings);
    }

    for (int i = 0; i < matchCount; i++) {
        printf("%s\n", matches[i]);
    }

    free(matches); // Free the dynamically allocated array of matches
    return 0;
}

/**
 * @brief Prints invalid clue error and returns exit status.
 * @param expr The invalid expression.
 * @return int EXIT_INVALID_EXPR (18)
 * @ai Not Used
 */
int print_clue_error(const char* expr)
{
    fprintf(stderr,
            "Clue \"%s\" is not valid. Clues must contain at least one letter "
            "(and only letters).\n",
            expr);
    return EXIT_INVALID_EXPR;
}

/**
 * @brief Main processing loop for validating expressions.
 * @param expr The expression string to process.
 * @param thesaurus The loaded thesaurus database.
 * @param orderFlag Whether to sort the resulting synonyms.
 * @return int Exit status for this expression.
 * @ai Wrote Comments
 * @ai Debugging
 * @aidetails I wrote the code, AI just wrote these doxygen comments and helped
 * debug syntax.
 */
int process_expression(const char* expr, Thesaurus thesaurus, bool orderFlag)
{

    if (expr == NULL || strlen(expr) == 0) {
        return print_clue_error(expr);
    }

    char* hPtr = strchr(expr, '#');
    char* sPtr = strchr(expr, '/');

    // Check for invalid symbols and determine clue length
    char* firstSymbol = NULL;
    if (hPtr != NULL && sPtr != NULL) {
        firstSymbol = (hPtr < sPtr) ? hPtr : sPtr;
    } else if (hPtr != NULL) {
        firstSymbol = hPtr;
    } else if (sPtr != NULL) {
        firstSymbol = sPtr;
    }

    // Decide the length of the clue part based on the position of the first
    // symbol
    size_t clueLength = strlen(expr);
    if (firstSymbol != NULL) {
        clueLength = firstSymbol - expr;
    }

    // Validate the clue string
    if (clueLength == 0) {
        return print_clue_error(expr);
    }

    for (size_t i = 0; i < clueLength; i++) {
        if (!isalpha((unsigned char)expr[i])) {
            return print_clue_error(expr);
        }
    }

    if (firstSymbol == hPtr && hPtr != NULL) {
        return validate_length_query(hPtr, expr, thesaurus, orderFlag);
    }
    if (firstSymbol == sPtr && sPtr != NULL) {
        return validate_pattern_query(sPtr, expr, thesaurus, orderFlag);
    }

    return process_clue(expr, thesaurus, orderFlag);
}

/**
 * @brief Handles reading input from either CLI arguments or stdin.
 *
 * @param config The parsed configuration.
 * @param argc Number of command line arguments.
 * @param argv Array of command line arguments.
 * @param thesaurus The loaded thesaurus.
 * @return int The highest exit status encountered.
 * @ai Wrote Comments
 * @aidetails AI generated the dual input stream logic (CLI loop vs Stdin loop).
 */
int handle_input(Config config, int argc, char** argv, Thesaurus thesaurus)
{
    int highestStatus = 0;
    int currentStatus = 0;

    // If clues/queries are provided as command line arguments, process them
    if (config.startIndex != -1) {
        for (int i = config.startIndex; i < argc; i++) {
            // Process each clue/query from argv[i] using the thesaurus
            currentStatus
                    = process_expression(argv[i], thesaurus, config.orderFlag);
            if (currentStatus > highestStatus) {
                highestStatus = currentStatus; // Update highestStatus if
                                               // current is higher
            }
        }
    } else {
        printf("Welcome to uqsynonym by s5022031\n");
        // Otherwise, read clues/queries from standard input until EOF
        char inputBuffer[MAX_LINE_LEN];
        while (1) {
            printf("Enter clue or query: ");
            fflush(stdout);

            if (fgets(inputBuffer, sizeof(inputBuffer), stdin) == NULL) {
                break;
            }

            inputBuffer[strcspn(inputBuffer, "\n")] = '\0'; // Remove newline

            if (strlen(inputBuffer) > 0) {
                currentStatus = process_expression(
                        inputBuffer, thesaurus, config.orderFlag);
                if (currentStatus > highestStatus) {
                    highestStatus = currentStatus; // Update highestStatus
                }
            }
        }
    }
    return highestStatus;
}

/**
 * @brief Main entry point for the uqsynonym program.
 *
 * @param argc The number of command line arguments.
 * @param argv The array of command line arguments.
 * @return int Exit status code.
 * @ai Not Used
 */
int main(int argc, char** argv)
{
    // Phase 1 : Parse arguments and store them in the config struct
    Config config = parse_command_line(argc, argv);

    // Phase 2 : Open the thesaurus file and read it
    Thesaurus thesaurus = open_file(config.filename);

    // Temporarily suppress unused variable warning
    (void)config;
    (void)thesaurus;

    int finalStatus = handle_input(config, argc, argv, thesaurus);
    return finalStatus;
}
