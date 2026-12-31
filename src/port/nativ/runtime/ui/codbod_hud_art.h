#ifndef CODBOD_HUD_ART_H
#define CODBOD_HUD_ART_H

#include <algorithm>
#include <cstdio>
#include <SDL3/SDL_filesystem.h>
#include "codbod_qol_hud.h"
#include "codbod_cia_stance_png.h"
#include "codbod_agent_art.h"

enum { CODBOD_STANCE_WIDTH = 56, CODBOD_STANCE_HEIGHT = 42 };
static ImFontAtlasRectId codbod_stance_art = ImFontAtlasRectId_Invalid;
static ImFontAtlasRectId codbod_weapon_art = ImFontAtlasRectId_Invalid;

// Consume the decoded PNG. Keep compatible pixels in place. The stance sampler
// derives opacity from RGB, while direct atlas uploads require four channels.
static SDL_Surface *codbod_art_pixels(SDL_Surface *image, int width, int height, bool allow_rgb = false) {
	SDL_Surface *pixels = nullptr;
	if (image->w == width && image->h == height) {
		if ((image->format == SDL_PIXELFORMAT_RGBA32 || (allow_rgb && image->format == SDL_PIXELFORMAT_RGB24)) &&
		    !SDL_MUSTLOCK(image) && !SDL_SurfaceHasColorKey(image) && SDL_GetSurfaceColorspace(image) == SDL_COLORSPACE_SRGB)
			return image;
		pixels = SDL_ConvertSurface(image, SDL_PIXELFORMAT_RGBA32);
	}
	SDL_DestroySurface(image);
	return pixels;
}

static bool codbod_load_weapon_art() {
	const char *base = SDL_GetBasePath();
	const char *override = SDL_getenv("RECOMP_CODBOD_WEAPON_ART");
	char path[1024];
	if ((!override || !*override) &&
	    (!base || snprintf(path, sizeof path, "%scodbod-weapon-slots.png", base) >= (int)sizeof path)) return false;
	SDL_Surface *source = SDL_LoadPNG(override && *override ? override : path);
	if (!source) return false;
	SDL_Surface *rgba = codbod_art_pixels(source, 784, 192);
	if (!rgba) return false;
	ImFontAtlas *atlas = ImGui::GetIO().Fonts;
	ImFontAtlasRect rect;
	codbod_weapon_art = atlas->AddCustomRect(rgba->w, rgba->h, &rect);
	if (codbod_weapon_art != ImFontAtlasRectId_Invalid) {
		ImTextureData *texture = atlas->TexData;
		ImFontAtlasTextureBlockConvert(static_cast<const unsigned char *>(rgba->pixels), ImTextureFormat_RGBA32,
			rgba->pitch, static_cast<unsigned char *>(texture->GetPixelsAt(rect.x, rect.y)), texture->Format,
			texture->GetPitch(), rgba->w, rgba->h);
	}
	SDL_DestroySurface(rgba);
	return codbod_weapon_art != ImFontAtlasRectId_Invalid;
}

static void codbod_draw_weapon_slot_icon(ImDrawList *draw, ImVec2 origin, float scale, unsigned weapon, unsigned opacity) {
	if (weapon >= 28) return;
	ImFontAtlas *atlas = ImGui::GetIO().Fonts;
	ImFontAtlasRect rect;
	if (codbod_weapon_art == ImFontAtlasRectId_Invalid || !atlas->GetCustomRect(codbod_weapon_art, &rect)) return;
	const ImVec2 step((rect.uv1.x - rect.uv0.x) / 7, (rect.uv1.y - rect.uv0.y) / 4);
	const ImVec2 uv(rect.uv0.x + (weapon % 7) * step.x, rect.uv0.y + (weapon / 7) * step.y);
	const ImVec2 uv1(uv.x + step.x, uv.y + step.y);
	const ImVec2 end(origin.x + 47 * scale, origin.y + 20 * scale);
	draw->AddImage(atlas->TexRef, {origin.x,origin.y+scale}, {end.x,end.y+scale}, uv, uv1,
	               IM_COL32(0,0,0,opacity/4));
	draw->AddImage(atlas->TexRef, origin, end, uv, uv1, IM_COL32(255,255,255,opacity));
}

// The embedded agent is also available when the external sheet is missing.
static ImFontAtlasRectId codbod_cia_art = ImFontAtlasRectId_Invalid;

static void codbod_load_cia_art() {
	codbod_cia_art = ImFontAtlasRectId_Invalid;
	SDL_IOStream *stream = SDL_IOFromConstMem(codbod_cia_stance_png, sizeof codbod_cia_stance_png);
	if (!stream) return;
	SDL_Surface *image = SDL_LoadPNG_IO(stream, true);
	if (!image) return;
	SDL_Surface *rgba = codbod_art_pixels(image, 6 * CODBOD_STANCE_WIDTH, 2 * CODBOD_STANCE_HEIGHT);
	if (!rgba) return;
	ImFontAtlas *atlas = ImGui::GetIO().Fonts;
	ImFontAtlasRect rect;
	codbod_cia_art = atlas->AddCustomRect(rgba->w, rgba->h, &rect);
	if (codbod_cia_art != ImFontAtlasRectId_Invalid) {
		ImTextureData *texture = atlas->TexData;
		ImFontAtlasTextureBlockConvert(static_cast<const unsigned char *>(rgba->pixels), ImTextureFormat_RGBA32,
			rgba->pitch, static_cast<unsigned char *>(texture->GetPixelsAt(rect.x, rect.y)), texture->Format,
			texture->GetPitch(), rgba->w, rgba->h);
	}
	SDL_DestroySurface(rgba);
}

static bool codbod_load_stance_art(const char *root) {
	codbod_cia_art = ImFontAtlasRectId_Invalid;
	constexpr const char *filename = "codbod-stance-board.png";
	char path[1024];
	const char *base = SDL_GetBasePath();
	SDL_Surface *image = nullptr;
	if (base && snprintf(path, sizeof path, "%s%s", base, filename) < (int)sizeof path)
		image = SDL_LoadPNG(path);
	if (!image && root && snprintf(path, sizeof path, "%s/assets/controls/%s", root, filename) < (int)sizeof path)
		image = SDL_LoadPNG(path);
	codbod_stance_art = ImFontAtlasRectId_Invalid;
	if (!image) { codbod_load_cia_art(); return codbod_cia_art != ImFontAtlasRectId_Invalid; }
	SDL_Surface *sheet = codbod_art_pixels(image, 1536, 1024, true);
	if (!sheet || !SDL_LockSurface(sheet)) {
		if (sheet) SDL_DestroySurface(sheet);
		codbod_load_cia_art();
		return codbod_cia_art != ImFontAtlasRectId_Invalid;
	}

	// The approved sheet is kept verbatim. Exclude its dividers and map near-black paper to transparency.
	struct Slice { int left, top, right, bottom; };
	static constexpr Slice sprites[2][3] = {
		{{141, 122, 501, 500}, {574, 216, 935, 497}, {976, 313, 1513, 482}},
		{{141, 537, 501, 937}, {573, 642, 935, 934}, {974, 730, 1513, 915}},
	};
	constexpr int width = CODBOD_STANCE_WIDTH * 2, height = CODBOD_STANCE_HEIGHT * 2, samples = 5;
	ImFontAtlas *atlas = ImGui::GetIO().Fonts;
	ImFontAtlasRect rect;
	codbod_stance_art = atlas->AddCustomRect(3 * width, 3 * height, &rect);
	if (codbod_stance_art != ImFontAtlasRectId_Invalid && atlas->TexData->Format == ImTextureFormat_RGBA32) {
		const auto *pixels = static_cast<const unsigned char *>(sheet->pixels);
		const int stride = sheet->format == SDL_PIXELFORMAT_RGB24 ? 3 : 4;
		// The two lower variants use the same source sheet region and
		// opacity. Evaluate both ink functions independently in one scan.
		for (int row = 0; row < 2; ++row) for (int pose = 0; pose < 3; ++pose) {
			const Slice &slice = sprites[row][pose];
			const int x0 = (slice.left + slice.right - width * samples) / 2;
			const int y0 = slice.bottom - (height - 2) * samples;
			for (int y = 0; y < height; ++y) {
				const int left = rect.x + pose * width;
				auto *dst = static_cast<unsigned char *>(atlas->TexData->GetPixelsAt(
					left, rect.y + row * height + y));
				auto *variant = row ? static_cast<unsigned char *>(atlas->TexData->GetPixelsAt(
					left, rect.y + 2 * height + y)) : nullptr;
				const int top = std::max(y0 + y * samples, slice.top);
				const int bottom = std::min(y0 + (y + 1) * samples, slice.bottom);
				for (int x = 0; x < width; ++x, dst += 4) {
					const int begin = std::max(x0 + x * samples, slice.left);
					const int end = std::min(x0 + (x + 1) * samples, slice.right);
					int weight = 0, ink = 0, alternate = 0;
					for (int sy = top; sy < bottom; ++sy) {
						const auto *line = pixels + sy * sheet->pitch;
						for (int sx = begin; sx < end; ++sx) {
							const auto *p = line + sx * stride;
							const int level = std::max({p[0], p[1], p[2]});
							const int alpha = std::clamp((level - 20) * 11, 0, 255);
							if (!alpha) continue;
							weight += alpha;
							ink += codbod_stance_ink(row, pose, sx, sy, level) * alpha;
							if (variant) alternate += codbod_stance_ink(2, pose, sx, sy, level) * alpha;
						}
					}
					dst[0] = dst[1] = dst[2] = weight ? (unsigned char)((ink + weight / 2) / weight) : 0;
					dst[3] = (unsigned char)((weight + samples * samples / 2) / (samples * samples));
					if (variant) {
						variant[0] = variant[1] = variant[2] =
							weight ? (unsigned char)((alternate + weight / 2) / weight) : 0;
						variant[3] = dst[3];
						variant += 4;
					}
				}
			}
		}
	} else {
		codbod_stance_art = ImFontAtlasRectId_Invalid;
	}
	SDL_UnlockSurface(sheet);
	SDL_DestroySurface(sheet);
	if (codbod_stance_art == ImFontAtlasRectId_Invalid) codbod_load_cia_art();
	return codbod_stance_art != ImFontAtlasRectId_Invalid || codbod_cia_art != ImFontAtlasRectId_Invalid;
}

static bool codbod_draw_stance_sprite(ImDrawList *draw, ImVec2 center, float scale,
                                      unsigned pose, unsigned skin, unsigned alpha) {
	if (pose < 1 || pose > 3 || !alpha)
		return false;
	if (skin < CODBOD_STANCE_WOODS || skin > CODBOD_STANCE_CIA) skin = CODBOD_STANCE_CIA;
	ImFontAtlas *atlas = ImGui::GetIO().Fonts;
	ImFontAtlasRect rect;
	const bool cia = codbod_stance_art == ImFontAtlasRectId_Invalid;
	const ImFontAtlasRectId art = cia ? codbod_cia_art : codbod_stance_art;
	if (art == ImFontAtlasRectId_Invalid || !atlas->GetCustomRect(art, &rect)) return false;
	const ImVec2 d((rect.uv1.x - rect.uv0.x) / 3, (rect.uv1.y - rect.uv0.y) / (cia ? 1 : 3));
	const unsigned row = cia ? 0 : skin - CODBOD_STANCE_WOODS;
	const ImVec2 uv(rect.uv0.x + (pose - 1) * d.x, rect.uv0.y + row * d.y);
	const float w = CODBOD_STANCE_WIDTH * scale, h = CODBOD_STANCE_HEIGHT * scale;
	const ImVec2 lo(center.x - w * .5f, center.y - h * .5f), hi(lo.x + w, lo.y + h), uv1(uv.x + d.x, uv.y + d.y);
	draw->AddImage(atlas->TexRef, {lo.x, lo.y + scale}, {hi.x, hi.y + scale},
	               uv, uv1, IM_COL32(0, 0, 0, alpha / 2));
	draw->AddImage(atlas->TexRef, lo, hi, uv, uv1, IM_COL32(255, 255, 255, alpha));
	return true;
}

// Side profiles keep the rifle, helmet, and bent joints legible at HUD size.
static void codbod_posture_art(ImDrawList *draw, ImVec2 origin, float size, unsigned posture, ImU32 color) {
	static const ImVec2 rifle[] = {
		{0, 4}, {3, 4}, {3, 2}, {5, 2}, {5, 0}, {6, 0}, {6, 4}, {12, 4},
		{13, 3}, {18, 3}, {20, 2}, {27, 2}, {29, 4}, {34, 3}, {35, 4},
		{35, 7}, {30, 7}, {28, 6}, {25, 7}, {22, 8}, {21, 13}, {18, 16},
		{15, 15}, {17, 12}, {18, 8}, {13, 8}, {12, 6}, {6, 6},
		{6, 7}, {3, 7}, {3, 6}, {0, 6},
	};
	static const ImVec2 standing[] = {
		{12, 14}, {14, 14}, {16, 15}, {17, 17}, {22, 17}, {26, 16},
		{28, 14}, {31, 12}, {31, 11}, {29, 10}, {29, 8}, {28, 8}, {28, 6},
		{29, 4}, {31, 2}, {34, 2}, {37, 4}, {38, 6}, {37, 8}, {35, 9},
		{35, 12}, {37, 14}, {38, 17}, {39, 20}, {39, 24}, {37, 28}, {35, 31},
		{36, 35}, {38, 40}, {40, 43}, {41, 46}, {35, 46}, {34, 44}, {32, 41},
		{29, 35}, {26, 37}, {25, 40}, {25, 43}, {26, 45}, {25, 46}, {17, 46},
		{17, 44}, {21, 42}, {21, 37}, {22, 33}, {25, 28}, {25, 25}, {26, 22},
		{26, 19}, {22, 21}, {18, 20}, {15, 18}, {12, 17},
	};
	static const ImVec2 crouching[] = {
		{12, 20}, {14, 20}, {16, 21}, {17, 23}, {22, 23}, {26, 22},
		{28, 20}, {31, 18}, {31, 17}, {29, 16}, {29, 14}, {28, 14}, {28, 12},
		{29, 10}, {31, 8}, {34, 8}, {37, 10}, {38, 12}, {37, 14}, {35, 15},
		{35, 18}, {37, 20}, {38, 24}, {39, 26}, {38, 30}, {37, 33}, {34, 36},
		{35, 39}, {39, 40}, {42, 40}, {44, 37}, {46, 37}, {47, 39}, {46, 43},
		{44, 45}, {40, 45}, {36, 46}, {33, 45}, {31, 42}, {28, 37}, {26, 35},
		{24, 37}, {23, 42}, {23, 44}, {21, 46}, {13, 46}, {13, 44}, {17, 42},
		{17, 37}, {18, 33}, {21, 30}, {25, 28}, {26, 25}, {22, 27}, {18, 26},
		{15, 24}, {12, 23},
	};
	static const ImVec2 prone[] = {
		{10, 35}, {12, 34}, {14, 35}, {16, 37}, {19, 38}, {22, 36}, {26, 35},
		{25, 34}, {23, 33}, {22, 31}, {23, 29}, {25, 28}, {28, 28}, {31, 30},
		{32, 32}, {31, 34}, {33, 36}, {36, 35}, {39, 36}, {42, 38}, {46, 38},
		{49, 37}, {52, 35}, {54, 36}, {55, 40}, {54, 42}, {52, 41}, {51, 40},
		{48, 42}, {51, 43}, {54, 42}, {55, 44}, {54, 46}, {48, 46}, {44, 45},
		{40, 45}, {36, 46}, {30, 45}, {26, 43}, {23, 45}, {18, 45}, {15, 43},
		{13, 40}, {11, 39},
	};
	const float unit = size / 56;
	const auto path = [&](const auto &outline, float x, float y, float scale, bool edge) {
		ImVec2 points[sizeof outline / sizeof *outline];
		for (unsigned i = 0; i < sizeof points / sizeof *points; ++i)
			points[i] = {origin.x + (x + outline[i].x * scale) * unit,
				origin.y + (4 + y + outline[i].y * scale) * unit};
		if (edge)
			draw->AddPolyline(points, IM_ARRAYSIZE(points),
				IM_COL32(12, 15, 17, (color >> IM_COL32_A_SHIFT) * 230 / 255), ImDrawFlags_Closed, 1.6f * unit);
		else
			draw->AddConcavePolyFilled(points, IM_ARRAYSIZE(points), color);
	};
	const auto silhouette = [&](const auto &body, float rifle_x, float rifle_y, float rifle_scale) {
		path(body, 0, 0, 1, true);
		path(rifle, rifle_x, rifle_y, rifle_scale, true);
		path(body, 0, 0, 1, false);
		path(rifle, rifle_x, rifle_y, rifle_scale, false);
	};
	switch (posture) {
	case 1: silhouette(standing, 2, 10, 0.96f); break;
	case 2: silhouette(crouching, 2, 16, 0.96f); break;
	case 3: silhouette(prone, 1, 29, 0.85f); break;
	}
}

#endif
