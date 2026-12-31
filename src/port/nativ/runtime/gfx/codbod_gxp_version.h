#pragma once
/* Shader bodies match byte-for-byte, but 1.00 has two different relocations.
 * Select only the known program addresses, never shift guest memory globally. */
#ifdef RECLASSIFIED_BASE_100
#define CODBOD_GXP(updated, base) (base)
#else
#define CODBOD_GXP(updated, base) (updated)
#endif
