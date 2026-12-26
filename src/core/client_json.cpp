#include "core/client_json.hpp"

#include <cstdio>

namespace treenity {

static std::string quote(const std::string &s) {
	std::string out = "\"";
	for (unsigned char c : s) {
		if (c == '"' || c == '\\') {
			out += '\\';
			out += static_cast<char>(c);
		} else if (c < 0x20) {
			char buf[7];
			std::snprintf(buf, sizeof(buf), "\\u%04x", static_cast<unsigned>(c));
			out += buf;
		} else {
			out += static_cast<char>(c);
		}
	}
	return out + '"';
}

std::string toJson(const ClientInfo &info) {
	return "{\"client\":" + quote(info.id) +
		",\"topic\":" + quote(info.topic) +
		",\"offset\":" + std::to_string(info.offset) +
		",\"prefix\":" + quote(info.prefix) +
		",\"ipc\":" + quote(info.ipc_path) + "}";
}

} // namespace treenity
