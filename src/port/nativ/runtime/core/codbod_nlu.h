/* Read-time overlays for the training flag and voice routing.
 * Input prompts are resolved at NLS lookup in codbod_bound_text.h. */
#include <zlib.h>
#include "psarc.h"
#include "settings.h"

typedef struct { uint64_t offset; size_t size; uint8_t *bytes; } CodBodPromptBlock;
static CodBodPromptBlock codbod_prompt_blocks[8];
static unsigned codbod_prompt_block_count;
static uint8_t codbod_prompt_fds[4096];
static pthread_mutex_t codbod_prompt_lock = PTHREAD_MUTEX_INITIALIZER;
static int codbod_prompt_ready[2];
static unsigned codbod_prompt_first[2], codbod_prompt_end[2];

static int codbod_prompt_deflate(const uint8_t *input, uint32_t raw, uint8_t *output, size_t capacity) {
	for (int memory = 6; memory <= 9; ++memory) {
		z_stream stream = {0};
		if (deflateInit2(&stream, Z_BEST_COMPRESSION, Z_DEFLATED, 15, memory, Z_DEFAULT_STRATEGY) != Z_OK)
			return 0;
		stream.next_in = (Bytef *)input;
		stream.avail_in = raw;
		stream.next_out = output;
		stream.avail_out = (uInt)capacity;
		const int result = deflate(&stream, Z_FINISH);
		deflateEnd(&stream);
		if (result == Z_STREAM_END) return 1;
	}
	return 0;
}

/* On both campaign menu entry paths the movie tests showTutorial and then
 * presentTutoirial (the original spelling). The latter becomes false after
 * one visit. For the repeat option, read showTutorial in both tests. Only
 * the verified final block of the EU 1.02 menu is overlaid during reads. */
static void codbod_repeat_tutorial(Psarc *arc) {
	const PsarcEntry *entry = psarc_find(arc, "frontend/menu_main.gfx");
	if (!entry || entry->size != 225259 || arc->block_size != 65536 ||
	    codbod_prompt_block_count >= sizeof codbod_prompt_blocks / sizeof codbod_prompt_blocks[0]) return;
	uint8_t *bytes = malloc(arc->block_size);
	if (!bytes) return;
	uint64_t offset = entry->off, start = 0;
	uint32_t raw = 0;
	for (unsigned k = 0; k < 4; ++k) {
		start = offset;
		if (psarc_block(arc, entry, k, &offset, bytes, &raw)) { free(bytes); return; }
	}
	if (raw != 28651 || crc32(0, bytes, raw) != 0x63984336u) { free(bytes); return; }
	/* Both property indices use two bytes. Copy the first operand from
	 * the preceding getproperty instruction without changing code size. */
	bytes[0x1ab9] = bytes[0x1aa9];
	bytes[0x1b66] = bytes[0x1b56];
	const size_t capacity = (size_t)(offset - start);
	uint8_t *packed = calloc(capacity, 1);
	if (packed && codbod_prompt_deflate(bytes, raw, packed, capacity)) {
		codbod_prompt_blocks[codbod_prompt_block_count++] = (CodBodPromptBlock){start,capacity,packed};
		fprintf(stderr, "    CoD prompts: repeat training enabled\n");
	} else {
		free(packed);
		fprintf(stderr, "    CoD prompts: repeat training block did not fit\n");
	}
	free(bytes);
}

/* FMOD routes character calls through effects. Remap only these two
 * length-prefixed category references to same-length VO children. */
static void codbod_route_voice(Psarc *arc) {
	const PsarcEntry *entry = psarc_find(arc, "audio/cod_vd.fev");
	if (!entry || entry->size != 88372 || arc->block_size != 65536 ||
	    codbod_prompt_block_count >= sizeof codbod_prompt_blocks / sizeof codbod_prompt_blocks[0]) return;
	uint8_t *bytes = malloc(arc->block_size);
	if (!bytes) return;
	uint64_t offset = entry->off;
	uint32_t raw = 0;
	if (psarc_block(arc, entry, 0, &offset, bytes, &raw) || raw != 65536) goto done;
	const uint32_t crc = crc32(0, bytes, raw);
	if (crc != 0x4829b722u && crc != 0xf851bc1au) goto done;
	unsigned enemy = 0, player = 0;
	for (unsigned i = 4; i + 15 <= raw; ++i) {
		if (bytes[i] != 'S' || bytes[i-1] || bytes[i-2] || bytes[i-3]) continue;
		if (bytes[i-4] == 14 && !memcmp(bytes+i, "SFX/Enemy/Vox", 14)) {
			memcpy(bytes+i, "VO/NPC/Flavor", 14);
			++enemy;
		} else if (bytes[i-4] == 15 && !memcmp(bytes+i, "SFX/Player/Vox", 15)) {
			memcpy(bytes+i, "VO/NPC/Chatter", 15);
			++player;
		}
	}
	if (enemy != 14 || player != 21) goto done;
	const size_t capacity = (size_t)(offset - entry->off);
	uint8_t *packed = calloc(capacity, 1);
	if (packed && codbod_prompt_deflate(bytes, raw, packed, capacity)) {
		codbod_prompt_blocks[codbod_prompt_block_count++] = (CodBodPromptBlock){entry->off, capacity, packed};
		fprintf(stderr, "    CoD mixer: routed 35 character calls to VO (%08x)\n", crc);
	} else free(packed);
done:
	free(bytes);
}

static void codbod_prompt_register(int fd, const char *guest, const char *host) {
	if (fd < 0 || fd >= 4096) return;
	const int patch = !strcasecmp(guest, "app0:/patch1.psa");
	if (!patch && strcasecmp(guest, "app0:/build.psa")) return;
	const char *title = getenv("RECOMP_TITLE");
	if (!title || strcmp(title, "PCSB00232")) return;
	const int tutorial = settings_int("codbod_cheat_tutorial", 0);
	pthread_mutex_lock(&codbod_prompt_lock);
	if (!codbod_prompt_ready[patch]) {
		codbod_prompt_first[patch] = codbod_prompt_block_count;
		Psarc arc;
		if (!psarc_open(&arc, host)) {
			codbod_route_voice(&arc);
			if (patch && tutorial) codbod_repeat_tutorial(&arc);
			psarc_close(&arc);
		}
		codbod_prompt_end[patch] = codbod_prompt_block_count;
		codbod_prompt_ready[patch] = 1;
	}
	__atomic_store_n(&codbod_prompt_fds[fd], codbod_prompt_end[patch] > codbod_prompt_first[patch] ? patch + 1 : 0, __ATOMIC_RELEASE);
	pthread_mutex_unlock(&codbod_prompt_lock);
}

static void codbod_prompt_read(int fd, int64_t offset, void *out, ssize_t n) {
	if (fd < 0 || fd >= 4096 || offset < 0 || n <= 0) return;
	const int patch = __atomic_load_n(&codbod_prompt_fds[fd], __ATOMIC_ACQUIRE) - 1;
	if (patch < 0) return;
	const uint64_t start = (uint64_t)offset, end = start + (uint64_t)n;
	for (unsigned i = codbod_prompt_first[patch]; i < codbod_prompt_end[patch]; ++i) {
		const CodBodPromptBlock *block = &codbod_prompt_blocks[i];
		const uint64_t low = block->offset > start ? block->offset : start;
		const uint64_t high = block->offset + block->size < end ? block->offset + block->size : end;
		if (high > low)
			memcpy((uint8_t *)out + (low - start), block->bytes + (low - block->offset), (size_t)(high - low));
	}
}
