#pragma once
/* In the US 1.02 image these read-only constants and vtables move by
   32 bytes. Writable data and early code addresses stay unchanged. */
#ifdef CODBOD_US_102
#define CODBOD_RO(address) ((address) + 32u)
#else
#define CODBOD_RO(address) (address)
#endif
