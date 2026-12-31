#ifndef CODBOD_TROPHY_CATALOG_H
#define CODBOD_TROPHY_CATALOG_H

#include <algorithm>
#include <array>
#include <charconv>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace codbod_trophies {

struct Trophy {
	int id{}, grade{}, gid{-1}, pid{-1};
	bool hidden{};
	uint64_t earned_tick{};
	std::string name, detail;
	std::vector<uint8_t> icon_png;
};

struct Catalog {
	std::vector<Trophy> trophies;
	std::string title;
	bool russian{};
};

namespace detail {

constexpr int trophy_count = 34; // PCSB00232, NPWR03875_00
constexpr size_t archive_limit = 16u << 20;

inline std::string read_file(const std::filesystem::path &path, size_t limit) {
	std::ifstream input(path, std::ios::binary | std::ios::ate);
	if (!input) return {};
	const auto size = input.tellg();
	if (size <= 0 || static_cast<uint64_t>(size) > limit) return {};
	std::string bytes(static_cast<size_t>(size), '\0');
	input.seekg(0);
	if (!input.read(bytes.data(), static_cast<std::streamsize>(bytes.size()))) return {};
	return bytes;
}

inline uint32_t be32(const char *p) {
	return uint32_t(uint8_t(p[0])) << 24 | uint32_t(uint8_t(p[1])) << 16 |
		uint32_t(uint8_t(p[2])) << 8 | uint8_t(p[3]);
}

inline uint64_t be64(const char *p) { return uint64_t(be32(p)) << 32 | be32(p + 4); }

struct TrpEntry {
	std::string name;
	size_t offset, size;
};

struct TrpArchive {
	std::string bytes;
	std::vector<TrpEntry> entries;

	std::string_view find(std::string_view name) const {
		const auto entry = std::find_if(entries.begin(), entries.end(),
			[&](const TrpEntry &item) { return item.name == name; });
		return entry == entries.end() ? std::string_view{} :
			std::string_view(bytes).substr(entry->offset, entry->size);
	}
};

inline TrpArchive read_archive(const std::filesystem::path &path) {
	constexpr size_t header_size = 0x40;
	TrpArchive archive{read_file(path, archive_limit), {}};
	if (archive.bytes.size() < header_size || be32(archive.bytes.data()) != 0xdca24d00u) return {};
	const char *bytes = archive.bytes.data();
	if (be64(bytes + 8) != archive.bytes.size()) return {};
	const size_t count = be32(bytes + 0x10), stride = be32(bytes + 0x14);
	if (!count || count > 4096 || stride < 0x30 || stride > 0x40 ||
	    count > (archive.bytes.size() - header_size) / stride) return {};
	const size_t table_end = header_size + count * stride;
	archive.entries.reserve(count);
	for (size_t i = 0; i < count; ++i) {
		const char *entry = bytes + header_size + i * stride;
		const auto end = static_cast<const char *>(std::memchr(entry, 0, 32));
		if (!end || end == entry) return {};
		const std::string_view name(entry, size_t(end - entry));
		const uint64_t offset = be64(entry + 32), size = be64(entry + 40);
		if (offset < table_end || offset > archive.bytes.size() || !size ||
		    size > archive.bytes.size() - offset || !archive.find(name).empty()) return {};
		archive.entries.push_back({std::string(name), size_t(offset), size_t(size)});
	}
	return archive;
}

inline std::string_view attribute(std::string_view tag, const char *name) {
	const std::string needle = std::string(" ") + name + "=\"";
	const size_t begin = tag.find(needle);
	if (begin == std::string_view::npos) return {};
	const size_t start = begin + needle.size();
	const size_t end = tag.find('"', start);
	return end == std::string_view::npos ? std::string_view{} : tag.substr(start, end - start);
}

inline std::string xml_text(std::string_view source) {
	constexpr std::pair<std::string_view, char> entities[] = {
		{"&amp;", '&'}, {"&lt;", '<'}, {"&gt;", '>'}, {"&quot;", '"'}, {"&apos;", '\''}
	};
	std::string out;
	out.reserve(source.size());
	while (!source.empty()) {
		const auto entity = source.front() == '&' ? std::find_if(std::begin(entities), std::end(entities),
			[&](auto item) { return source.substr(0, item.first.size()) == item.first; }) : std::end(entities);
		if (entity == std::end(entities)) {
			out.push_back(source.front());
			source.remove_prefix(1);
		} else {
			out.push_back(entity->second);
			source.remove_prefix(entity->first.size());
		}
	}
	return out;
}

inline std::string element(std::string_view body, const char *tag, size_t limit) {
	const std::string open = std::string("<") + tag + '>', close = std::string("</") + tag + '>';
	const size_t begin = body.find(open);
	if (begin == std::string_view::npos) return {};
	const size_t start = begin + open.size(), end = body.find(close, start);
	if (end == std::string_view::npos || end - start > limit) return {};
	const auto source = body.substr(start, end - start);
	return source.find('<') == std::string_view::npos ? xml_text(source) : std::string{};
}

template <typename Number> inline bool number(std::string_view text, Number &result) {
	if (text.empty()) return false;
	const auto parsed = std::from_chars(text.data(), text.data() + text.size(), result);
	return parsed.ec == std::errc{} && parsed.ptr == text.data() + text.size();
}

inline Catalog parse_catalog(std::string_view xml, bool russian) {
	constexpr std::string_view entry_start = "<trophy ", entry_end = "</trophy>";
	if (xml.empty() || xml.size() > (128u << 10) || xml.find('\0') != std::string_view::npos) return {};
	const size_t begin = xml.find("<trophyconf"), end = xml.find("</trophyconf>");
	if (begin == std::string_view::npos || end == std::string_view::npos || begin >= end) return {};
	xml = xml.substr(begin, end - begin);
	Catalog result;
	result.russian = russian;
	result.trophies.reserve(trophy_count);
	std::array<bool, trophy_count> seen{};
	size_t item = xml.find(entry_start);
	result.title = element(xml.substr(0, item), "title-name", 256);
	if (result.title.empty()) return {};
	while (item != std::string_view::npos) {
		const size_t tag_end = xml.find('>', item), close = xml.find(entry_end, item);
		if (tag_end == std::string_view::npos || close == std::string_view::npos || tag_end >= close ||
		    xml.find(entry_start, item + entry_start.size()) < close) return {};
		const auto tag = xml.substr(item, tag_end - item);
		const auto body = xml.substr(tag_end + 1, close - tag_end - 1);
		Trophy row;
		if (!number(attribute(tag, "id"), row.id) || row.id < 0 || row.id >= trophy_count || seen[row.id]) return {};
		seen[row.id] = true;
		const auto type = attribute(tag, "ttype"), hidden = attribute(tag, "hidden");
		const auto group = attribute(tag, "gid"), parent = attribute(tag, "pid");
		constexpr std::string_view grades = "PGSB";
		const size_t grade = grades.find(type);
		if (type.size() != 1 || grade == std::string_view::npos || (hidden != "yes" && hidden != "no") ||
		    (!group.empty() && (!number(group, row.gid) || row.gid < -1 || row.gid >= 32)) ||
		    !number(parent, row.pid) || row.pid < -1 || row.pid >= trophy_count) return {};
		row.grade = int(grade) + 1;
		row.hidden = hidden == "yes";
		row.name = element(body, "name", 256);
		row.detail = element(body, "detail", 1024);
		if (row.name.empty() || row.detail.empty()) return {};
		result.trophies.push_back(std::move(row));
		item = xml.find(entry_start, close + entry_end.size());
	}
	if (result.trophies.size() != trophy_count) return {};
	std::sort(result.trophies.begin(), result.trophies.end(), [](const Trophy &a, const Trophy &b) { return a.id < b.id; });
	return result;
}

inline bool valid_icon(std::string_view png) {
	constexpr uint8_t magic[] = {137, 80, 78, 71, 13, 10, 26, 10};
	if (png.size() < 33 || png.size() > 1024u * 1024u || std::memcmp(png.data(), magic, sizeof magic) != 0 ||
	    be32(png.data() + 8) != 13 || png.substr(12, 4) != "IHDR") return false;
	const uint32_t width = be32(png.data() + 16), height = be32(png.data() + 20);
	return width > 0 && width <= 1024 && height > 0 && height <= 1024;
}

} // namespace detail

inline Catalog load_catalog(const std::filesystem::path &title_dir, bool russian) {
	constexpr char archive_path[] = "sce_sys/trophy/NPWR03875_00/TROPHY.TRP";
	const auto patch = detail::read_archive(title_dir / "app0_patched" / archive_path);
	const auto base = detail::read_archive(title_dir / "app0" / archive_path);
	Catalog catalog;
	for (bool localized : {true, false}) {
		if (localized && !russian) continue;
		const char *filename = localized ? "TROP_08.SFM" : "TROP.SFM";
		catalog = detail::parse_catalog(patch.find(filename), localized);
		if (catalog.trophies.empty()) catalog = detail::parse_catalog(base.find(filename), localized);
		if (!catalog.trophies.empty()) break;
	}
	for (auto &row : catalog.trophies) {
		char filename[16];
		std::snprintf(filename, sizeof filename, "TROP%03d.PNG", row.id);
		auto image = patch.find(filename);
		if (!detail::valid_icon(image)) image = base.find(filename);
		if (detail::valid_icon(image)) row.icon_png.assign(image.begin(), image.end());
	}
	return catalog;
}

inline void refresh_unlocks(Catalog &catalog, const std::filesystem::path &fs) {
	for (auto &row : catalog.trophies) row.earned_tick = 0;
	if (fs.empty() || catalog.trophies.empty()) return;
	const auto record = detail::read_file(fs / "ux0/user/00/trophy/data/NPWR03875_00/nativ_trophies.txt", 32u << 10);
	std::string_view lines(record);
	while (!lines.empty()) {
		const size_t end = lines.find('\n');
		auto line = lines.substr(0, end);
		lines.remove_prefix(end == std::string_view::npos ? lines.size() : end + 1);
		const size_t first = line.find_first_not_of(" \t\r");
		if (first == std::string_view::npos) continue;
		line.remove_prefix(first);
		const size_t separator = line.find_first_of(" \t");
		if (separator == std::string_view::npos) continue;
		const size_t tick_start = line.find_first_not_of(" \t", separator);
		if (tick_start == std::string_view::npos) continue;
		const size_t tick_end = line.find_last_not_of(" \t\r");
		int id{};
		uint64_t tick{};
		if (!detail::number(line.substr(0, separator), id) || id < 0 ||
		    id >= int(catalog.trophies.size()) || !detail::number(line.substr(tick_start, tick_end + 1 - tick_start), tick) ||
		    !tick) continue;
		auto &row = catalog.trophies[size_t(id)];
		if (row.id == id) row.earned_tick = tick;
	}
}

} // namespace codbod_trophies

#endif
