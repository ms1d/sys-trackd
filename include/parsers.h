#pragma once
#include <ctype.h>
#include <unistd.h>


// Parses `start` upto the first `target` or the end
// of the buffer, whichever comes first. Excludes `start`
static inline const char *seek_char(const char* start, const unsigned int len, const char target) {
	if (start == NULL || len <= 1) return NULL;
	const char *out = start + 1;
	while (out - start < len && *out != target) out++;
	return (out - start < len) ? out : NULL;
}

// Parses `start` upto the first non-`target` or the
// end of the buffer, whichever comes first. Excludes `start`
static inline const char *seek_not_char(const char* start, const unsigned int len, const char target) {
	if (start == NULL || len <= 1) return NULL;
	const char *out = start + 1;
	while (out - start < len && *out == target) out++;
	return (out - start < len) ? out : NULL;
}

// Parses `start` upto the first non-whitespace character
// or the end of the buffer, whichever comes first. Excludes `start`
static inline const char *seek_not_whitespace(const char* start, const unsigned int len) {
	if (start == NULL || len <= 1) return NULL;
	const char *out = start + 1;
	while (out - start < len && isspace((unsigned char)*out)) out++;
	return out - start < len ? out : NULL;
}

// Parses `start` upto the first whitespace character
// or the end of the buffer, whichever comes first. Excludes `start`
static inline const char *seek_whitespace(const char* start, const unsigned int len) {
	if (start == NULL || len <= 1) return NULL;
	const char *out = start + 1;
	while (out - start < len && !isspace((unsigned char)*out)) out++;
	return out - start < len ? out : NULL;
}

// Parses `start` upto the first digit or the end of the buffer,
// whichever comes first. Excludes `start`
static inline const char *seek_digit(const char* start, const unsigned int len) {
	if (start == NULL || len <= 1) return NULL;
	const char *out = start + 1;
	while (out - start < len && (*out < '0' || *out > '9')) out++;
	return (out - start < len) ? out : NULL;
}
