// SPDX-License-Identifier: BSD-3-Clause

#include <string.h>
char *strcpy(char *destination, const char *source)
{
	int i = 0;
	while (*(source + i) != '\0') {
		*(destination + i) = *(source + i);
		i++;
	}

	*(destination + i) = '\0';
	return destination;
}

char *strncpy(char *destination, const char *source, size_t len) {
    size_t i = 0;

    while (i < len && source[i] != '\0') {
        destination[i] = source[i];
        i++;
    }

    while (i < len) {
        destination[i] = '\0';
        i++;
    }

    return destination;
}

char *strcat(char *destination, const char *source)
{
	int i = 0;
	while (destination[i] != '\0') {
		i++;
	}

	int j = 0;
	while (source[j] != '\0') {
		destination[i + j] = source[j];
		j++;
	}

	destination[i + j] = '\0';
	return destination;
}

char *strncat(char *destination, const char *source, size_t len)
{
	size_t destination_len = strlen(destination);
    size_t i;

    for (i = 0; i < len && source[i] != '\0'; i++) {
       	destination[destination_len + i] = source[i];
    }

    destination[destination_len + i] = '\0';
	return destination;
}

int strcmp(const char* s1, const char* s2)
{
    for (int i = 0; ; i++) {
        if (s1[i] != s2[i]) {
            return (unsigned char)s1[i] - (unsigned char)s2[i];
        }
        if (s1[i] == '\0') {
            return 0;
        }
    }
}

int strncmp(const char *str1, const char *str2, size_t len) {
    if (len == 0) {
        return 0;
    }

    for (size_t i = 0; i < len; i++) {
        unsigned char c1 = (unsigned char)str1[i];
        unsigned char c2 = (unsigned char)str2[i];

        if (c1 != c2) {
            return c1 - c2;
        }

        if (c1 == '\0') {
            return 0;
        }
    }

    return 0;
}

size_t strlen(const char *str)
{
	size_t i = 0;

	for (; *str != '\0'; str++, i++)
		;

	return i;
}

char *strchr(const char *str, int c) {
    int i = 0;
    while (str[i] != '\0') {
        if (str[i] == (char)c) {
            return (char *)&str[i];
        }
        i++;
    }
    return NULL;
}


char *strrchr(const char *str, int c)
{
	int len = strlen(str);
	for (int i = len; i >= 0; i--) {
		if (str[i] == (char)c) {
            return (char *)&str[i];
        }
	}
	return NULL;
}

char *strstr(const char *haystack, const char *needle) {
    if (!*needle) {
        return (char *)haystack;
    }

    for (int i = 0; haystack[i] != '\0'; i++) {
        int j = 0;
        while (haystack[i + j] == needle[j]) {
            if (needle[j + 1] == '\0') {
                return (char *)&haystack[i];
            }
            j++;
        }
    }

    return NULL;
}


char *strrstr(const char *haystack, const char *needle) {
    if (!*needle) {
        return (char *)haystack;
    }
    int len_haystack = strlen(haystack);
    int len_needle = strlen(needle);

    for (int i = len_haystack - len_needle; i >= 0; i--) {
        int j = 0;
        while (needle[j] != '\0' && haystack[i + j] == needle[j]) {
            j++;
        }
        if (needle[j] == '\0') {
            return (char *)&haystack[i];
        }
    }
    return NULL;
}


void *memcpy(void *destination, const void *source, size_t num) {
    unsigned char *dest = (unsigned char *)destination;
    const unsigned char *src = (const unsigned char *)source;

    for (size_t i = 0; i < num; i++) {
        dest[i] = src[i];
    }

    return destination;
}

void *memmove(void *destination, const void *source, size_t num)
{
    unsigned char *dest = (unsigned char *)destination;
    const unsigned char *src = (const unsigned char *)source;

    if (dest < src) {
        for (size_t i = 0; i < num; i++) {
            dest[i] = src[i];
        }
    } else {
        for (size_t i = num; i > 0; i--) {
            dest[i - 1] = src[i - 1];
        }
    }

    return destination;
}

int memcmp(const void *ptr1, const void *ptr2, size_t num)
{
	const unsigned char *str1 = (const unsigned char *)ptr1;
    const unsigned char *str2 = (const unsigned char *)ptr2;
	for (size_t i = 0; i < num; i++) {
        if (str1[i] != str2[i]) {
            return str1[i] - str2[i];
        }
    }
	return 0;
}

void *memset(void *source, int value, size_t num) {
    unsigned char *str = (unsigned char *)source;
    for (size_t i = 0; i < num; i++) {
        str[i] = (unsigned char)value;
    }
    return source;
}

