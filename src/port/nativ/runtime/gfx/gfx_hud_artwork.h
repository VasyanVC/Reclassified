/* Local RGBA replacements use the guest's original identity and normalized UVs. */
#include <zlib.h>

enum { HUD_ART_RECORD = 36, HUD_ART_HEADER = 16, HUD_ART_NATIVE_CONTROL = 1 };
static uint8_t *hud_art_pack;
static unsigned hud_art_count;
static int hud_art_loaded;
static int hud_art_prompts;
static int hud_art_trace;

static uint16_t hud_art_u16(const uint8_t *bytes) {
	uint16_t value;
	memcpy(&value, bytes, sizeof value);
	return SDL_Swap16LE(value);
}

static uint32_t hud_art_u32(const uint8_t *bytes) {
	uint32_t value;
	memcpy(&value, bytes, sizeof value);
	return SDL_Swap32LE(value);
}

static uint64_t hud_art_u64(const uint8_t *bytes) {
	uint64_t value;
	memcpy(&value, bytes, sizeof value);
	return SDL_Swap64LE(value);
}

static void load_hud_art_pack(void) {
	hud_art_loaded = 1;
	const char *title = getenv("RECOMP_TITLE");
	if (!title || strcmp(title, "PCSB00232")) return;
	const char *override = getenv("RECOMP_HUD_ART_PACK");
	const char *base = SDL_GetBasePath();
	char path[4096];
	if (!override || !*override) {
		if (!base || snprintf(path, sizeof path, "%shud-art.pack", base) >= (int)sizeof path) return;
		override = path;
	}
	FILE *file = fopen(override, "rb");
	if (!file) return;
	long length = -1;
	if (!fseek(file, 0, SEEK_END)) length = ftell(file);
	uint8_t *bytes = NULL;
	if (length >= HUD_ART_HEADER && length <= 64 * 1024 * 1024 && !fseek(file, 0, SEEK_SET)) {
		bytes = malloc((size_t)length);
		if (bytes && fread(bytes, 1, (size_t)length, file) != (size_t)length) {
			free(bytes);
			bytes = NULL;
		}
	}
	fclose(file);
	if (!bytes) return;
	const unsigned count = hud_art_u32(bytes + 8);
	const unsigned table_end = HUD_ART_HEADER + count * HUD_ART_RECORD;
	if (memcmp(bytes, "RC_HUD02", 8) || hud_art_u32(bytes + 12) != HUD_ART_RECORD ||
	    !count || count > 1024 || table_end > (unsigned long)length) goto invalid;
	uint64_t previous = 0;
	for (unsigned i = 0; i < count; ++i) {
		const uint8_t *entry = bytes + HUD_ART_HEADER + i * HUD_ART_RECORD;
		const uint64_t hash = hud_art_u64(entry);
		if ((i && hash <= previous) || !hud_art_u16(entry + 8) || !hud_art_u16(entry + 10) ||
		    !hud_art_u16(entry + 12) || !hud_art_u16(entry + 14) ||
		    hud_art_u16(entry + 12) > 1024 || hud_art_u16(entry + 14) > 1024 || !hud_art_u32(entry + 24) ||
		    !!(hud_art_u32(entry + 16) & HUD_ART_NATIVE_CONTROL) != !!hud_art_u32(entry + 32)) goto invalid;
		previous = hash;
		for (unsigned mode = 0; mode < 2; ++mode) {
			const unsigned offset = hud_art_u32(entry + 20 + mode * 8);
			const unsigned size = hud_art_u32(entry + 24 + mode * 8);
			if (!offset && !size) continue;
			if (offset < table_end || offset > (unsigned long)length ||
			    !size || size > (unsigned long)length - offset) goto invalid;
		}
	}
	hud_art_pack = bytes;
	hud_art_count = count;
	hud_art_prompts = settings_int("codbod_qol_equip", 1);
	hud_art_trace = getenv("RECOMP_HUD_ART_TRACE") != NULL;
	fprintf(stderr, "    CoD HUD artwork: %u verified texture entries\n", count);
	return;
invalid:
	free(bytes);
	fprintf(stderr, "    CoD HUD artwork: invalid local package\n");
}

static const uint8_t *find_hud_art(uint64_t hash, const GfxTexture *t) {
	if (!hud_art_loaded) load_hud_art_pack();
	unsigned lo = 0, hi = hud_art_count;
	while (lo < hi) {
		const unsigned mid = lo + (hi - lo) / 2;
		const uint8_t *entry = hud_art_pack + HUD_ART_HEADER + mid * HUD_ART_RECORD;
		const uint64_t key = hud_art_u64(entry);
		if (key < hash) lo = mid + 1;
		else if (key > hash) hi = mid;
		else return t->width == hud_art_u16(entry + 8) && t->height == hud_art_u16(entry + 10) ? entry : NULL;
	}
	return NULL;
}

static int upload_hud_art(TexEntry *e, const GfxTexture *t) {
	const uint8_t *entry = find_hud_art(e->chash, t);
	if (!entry) return 0;
	const unsigned w = hud_art_u16(entry + 12), h = hud_art_u16(entry + 14), bytes = w * h * 4;
	const unsigned choice = !hud_art_prompts && hud_art_u32(entry + 32) ? 28 : 20;
	SDL_GPUTransferBufferCreateInfo staging = { .usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, .size = bytes };
	SDL_GPUTransferBuffer *upload = SDL_CreateGPUTransferBuffer(gpu(), &staging);
	if (!upload) return 0;
	uint8_t *rgba = SDL_MapGPUTransferBuffer(gpu(), upload, false);
	uLongf decoded = bytes;
	const int good = rgba && uncompress(rgba, &decoded, hud_art_pack + hud_art_u32(entry + choice),
	                                    hud_art_u32(entry + choice + 4)) == Z_OK && decoded == bytes;
	if (rgba) SDL_UnmapGPUTransferBuffer(gpu(), upload);
	if (!good) { SDL_ReleaseGPUTransferBuffer(gpu(), upload); return 0; }
	const SDL_GPUTextureFormat srgb = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM_SRGB;
	const int linear = codbod_srgb_texture(t) &&
	                   SDL_GPUTextureSupportsFormat(gpu(), srgb, SDL_GPU_TEXTURETYPE_2D, SDL_GPU_TEXTUREUSAGE_SAMPLER);
	SDL_GPUTextureCreateInfo info = {
		.type = SDL_GPU_TEXTURETYPE_2D, .format = linear ? srgb : SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM,
		.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER, .width = w, .height = h, .layer_count_or_depth = 1,
		.num_levels = 1, .sample_count = SDL_GPU_SAMPLECOUNT_1
	};
	SDL_GPUTexture *texture = SDL_CreateGPUTexture(gpu(), &info);
	SDL_GPUCommandBuffer *cmd = texture ? SDL_AcquireGPUCommandBuffer(gpu()) : NULL;
	SDL_GPUCopyPass *pass = cmd ? SDL_BeginGPUCopyPass(cmd) : NULL;
	if (!pass) {
		if (cmd) SDL_CancelGPUCommandBuffer(cmd);
		if (texture) SDL_ReleaseGPUTexture(gpu(), texture);
		SDL_ReleaseGPUTransferBuffer(gpu(), upload);
		return 0;
	}
	SDL_GPUTextureTransferInfo source = { .transfer_buffer = upload, .pixels_per_row = w, .rows_per_layer = h };
	SDL_GPUTextureRegion dest = { .texture = texture, .w = w, .h = h, .d = 1 };
	SDL_UploadToGPUTexture(pass, &source, &dest, false);
	SDL_EndGPUCopyPass(pass);
	const int submitted = SDL_SubmitGPUCommandBuffer(cmd);
	SDL_ReleaseGPUTransferBuffer(gpu(), upload);
	if (!submitted) { SDL_ReleaseGPUTexture(gpu(), texture); return 0; }
	if (e->tex) SDL_ReleaseGPUTexture(gpu(), e->tex);
	e->tex = texture;
	e->art_bytes = bytes;
	e->bc = 0;
	e->sample_srgb = linear;
	if (hud_art_trace)
		fprintf(stderr, "    CoD HUD artwork: %.16llx logical %ux%u -> %ux%u\n",
		        (unsigned long long)e->chash, t->width, t->height, w, h);
	return 1;
}
