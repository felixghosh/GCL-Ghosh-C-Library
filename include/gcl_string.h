#ifndef STRING_H
#define STRING_H

#include <stddef.h>

char *str_upper    (char *s);
char *str_lower    (char *s);
char *str_caps     (char *s);
char *str_rev      (const char *s);
char *str_left     (const char *s, size_t len);
char *str_right    (const char *s, size_t len);
char *str_mid      (const char *s, size_t len, size_t offset);
char *str_insert   (const char *src, const char *ins, size_t offset);
int   str_split    (char *src, char **s1, char **s2, size_t offset);
int   str_wordcount(const char *s);

/**
 * @brief Returns a string that has removed all whitespace up to the first non whitespace character.
 * 
 * The function allocates memory for the new string and expects the caller to free it when it is no longer needed.
 * 
 * @param s Pointer to the original string that is used to create the trimmed version.
 * @returns Pointer to the newly allocated trimmed string.
 */
char *str_trim_initial_whitespace(const char *s);

/**
 * @brief Returns a string that has removed all whitespace after the final non whitespace character.
 * 
 * The function allocates memory for the new string and expects the caller to free it when it is no longer needed.
 * 
 * @param s Pointer to the original string that is used to create the trimmed version.
 * @returns Pointer to the newly allocated trimmed string.
 */
char *str_trim_trailing_whitespace(const char *s);

/**
 * @brief Returns a string that has trimmed extra whitespace and has only a single space between each word.
 * 
 * The function allocates memory for the new string and expects the caller to free it when it is no longer needed.
 * 
 * @param s Pointer to the original string that is used to create the trimmed version.
 * @returns Pointer to the newly allocated trimmed string.
 */
char *str_normalize_whitespace(const char *s);


#endif