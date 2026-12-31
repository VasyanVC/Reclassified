#ifndef CODBOD_SHADOW_DIAGNOSTICS_H
#define CODBOD_SHADOW_DIAGNOSTICS_H

#include <errno.h>
#include <stdint.h>
#include <stdlib.h>

static inline int codbod_shadow_trace_range(const char *text, uint64_t *first, uint64_t *last) {
	if (!text || *text < '0' || *text > '9') return 0;
	char *end;
	errno = 0;
	const unsigned long long from = strtoull(text, &end, 10);
	if (errno == ERANGE || *end != ':' || end[1] < '0' || end[1] > '9') return 0;
	const unsigned long long to = strtoull(end + 1, &end, 10);
	if (errno == ERANGE || *end || to < from || to - from >= 16) return 0;
	*first = from;
	*last = to;
	return 1;
}

/* In the five-tap mask resolve, keep at least 1/8 for the centre even
 * when all four neighbours pass the guest's position test. */
static inline uint16_t codbod_shadow_neighbor_weight(int mode, int soften) {
	return (uint16_t)(0x3000u + 0x100u * ((unsigned)mode + soften));
}

#endif
