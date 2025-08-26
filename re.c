#include <stdio.h>
#include <stdlib.h>

int match_regex(char* pattern, char* string) {
	char* current = pattern;
	while (*current != '\0') {
		if (*current == '*' && current != pattern) {
			while (*string != '\0' && match_char(*(current - 1), *(string++))) {}
		}
		if (!match_char(*(current++), *(string++)))
	}
}

int match_char(char pattern, char string) {
	if (pattern == '.') return true;
	else return pattern == string;
}
