#pragma once
#include <stdio.h>
#include <stdarg.h>

/* MinGW's formatted output to an unbuffered stderr can write one byte at a
 * time. Emit complete records without changing global buffering or delaying
 * diagnostics. Preserve the full output even for unusually long paths. */
#if defined(__GNUC__)
__attribute__((format(printf, 1, 2)))
#endif
static inline void diagnostic_line(const char *fmt, ...) {
	char text[768];
	va_list ap;
	va_start(ap, fmt);
	int n = vsnprintf(text, sizeof text, fmt, ap);
	va_end(ap);
	if (n >= 0 && (size_t)n < sizeof text) {
		fwrite(text, 1, (size_t)n, stderr);
	} else {
		va_start(ap, fmt);
		vfprintf(stderr, fmt, ap);
		va_end(ap);
	}
}
