#ifndef ERROR_HANDLING_H
#define ERROR_HANDLING_H

/**
 * @brief Displays an error message and exits the program.
 *
 * @param message The error message to display.
 */
void display_error(const char *message);

/**
 * @brief Checks if an MP3 file contains an ID3v1 tag.
 *
 * @param filename Path to the MP3 file.
 * @return 1 if tag is present, 0 otherwise.
 */
int check_id3_tag_presence(const char *filename);

#endif // ERROR_HANDLING_H