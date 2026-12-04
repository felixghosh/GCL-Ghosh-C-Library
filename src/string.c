#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "gcl_mem.h"
#include "gcl_string.h"

char *str_upper(char *s) {
    char *buf = checked_calloc(strlen(s)+1, sizeof (char));
    int i = 0;

    while(*s) {
        if(*s >= 'a' && *s <= 'z')
            *s -= 32;
        buf[i++] = *s++;
    }

    return buf;
} 

char *str_lower(char *s) {
    char *buf = checked_calloc(strlen(s)+1, sizeof (char));
    int i = 0;

    while(*s) {
        if(*s >= 'A' && *s <= 'Z')
            *s += 32;
        buf[i++] = *s++;
    }

    return buf;
}

char *str_caps(char *s) {
    char *buf = checked_calloc(strlen(s)+1, sizeof (char));
    int state = 0, i = 0;

    while(*s){
        if(state == 0){
            if(isalpha(*s)){
                state = 1;
                *s = (char)toupper(*s);
            }
        } else {
            if(!isalpha(*s))
                state = 0;
        }
        buf[i++] = *s++;
    }

    return buf;
}

char *str_rev(const char *s) {
    size_t len = strlen(s);
    char *buf = checked_calloc(len, sizeof (char) + 1);
    int j = 0;

    for(size_t i = len; i > 0; i--)
        buf[j++] = s[i-1];
    
    return buf;
}

char *str_left(const char *s, size_t len) {
    char *buf = checked_calloc(len+1, sizeof (char));

    strncpy(buf, s, len);

    return buf;
}

char *str_right(const char *s, size_t len) {
    char *buf = checked_calloc(len+1, sizeof (char));

    size_t s_len = strlen(s);
    if(s_len <= len)
        snprintf(buf, s_len+1, "%s", s);
    else
        for(size_t i = 0; i < len; i++)
            buf[i] = s[s_len-len+i];

    return buf;
}

char *str_mid(const char *s, size_t len, size_t offset) {
    char *buf = checked_calloc(len+1, sizeof (char));

    strncpy(buf, s+offset, len);

    return buf;
}

char *str_insert(const char *src, const char *ins, size_t offset) {
    size_t src_len = strlen(src);
    size_t ins_len = strlen(ins);

    if(offset > src_len)
        offset = src_len;

    char *buf = checked_calloc(src_len + ins_len + 1, sizeof (char));
    memcpy(buf, src, offset);
    memcpy(buf+offset, ins, ins_len);
    memcpy(buf+offset+ins_len, src+offset, src_len-offset);

    return buf;
}

int str_split(char *src, char **s1, char **s2, size_t offset) {
    size_t len = strlen(src);
    
    if(len < offset)
        return -1;
    *s1 = checked_calloc(offset + 1, sizeof (char));
    *s2 = checked_calloc(len - offset + 1, sizeof (char));
    memcpy(*s1, src, offset);
    memcpy(*s2, src+offset, len-offset);

    return 0;
}

int str_wordcount(const char *s) {
    int state = 0, count = 0;

    while(*s){
        if(state == 0){
            if(isalnum(*s)){
                state = 1;
                count++;
            }
        } else {
            if(isspace(*s))
                state = 0;
        }
        s++;
    }

    return count;
}

char *str_trim_initial_whitespace(const char *s) {
    unsigned int initial_whitespace = 0;
    size_t s_len = strlen(s);
    for(unsigned int i = 0; i < s_len; i++){
        char c = s[i];
        if(!(c == ' ' || c == '\t' || c == '\n'))
            break;
        else 
            initial_whitespace++;
    }
    size_t trimmed_line_len = s_len - initial_whitespace;
    return str_right((char*)s, trimmed_line_len);
}

char *str_trim_trailing_whitespace(const char *s) {
    char *rev_s = str_rev(s);
    char *trimmed_rev_s = str_trim_initial_whitespace(rev_s);
    char *trimmed_s = str_rev(trimmed_rev_s);
    checked_free(rev_s);
    checked_free(trimmed_rev_s);
    return trimmed_s;
}

char *str_normalize_whitespace(const char *s) {
    size_t s_len = strlen(s);

    char *s_copy = checked_calloc(s_len+1, sizeof (char));
    memcpy(s_copy, s, s_len);

    char *trimmed_s = checked_calloc(s_len+1, sizeof (char));

    char last_char_was_space = 0;
    char current_char_is_space = 0;
    unsigned int line_pos = 0;
    for(size_t j = 0; j < s_len; j++) {
        //replace tabs with spaces for uniformity
        if(s_copy[j] == '\t')
            s_copy[j] = ' ';

        last_char_was_space = current_char_is_space;
        current_char_is_space = (s_copy[j] == ' ');

        if(!(last_char_was_space && current_char_is_space)) {
            //Only discard lines when we have multiple spaces in a row
            trimmed_s[line_pos] = s_copy[j];
            line_pos++;
        }
    }
    free(s_copy);
    return trimmed_s;
}