#include "core/client_json.hpp"

#include <cstdio>

namespace treenity {

static std::string quote_json_string(const std::string &text) {
	std::string result = "\"";
	for (unsigned char character : text) {
		if (character == '"' || character == '\\') {
			result += '\\';
			result += static_cast<char>(character);
		} else if (character < 0x20) {
			char escape_buffer[7];
			std::snprintf(escape_buffer, sizeof(escape_buffer), "\\u%04x", static_cast<unsigned>(character));
			result += escape_buffer;
		} else {
			result += static_cast<char>(character);
		}
	}
	return result + '"';
}

std::string client_information_to_json(const ClientInfo &client_information) {
	return "{\"client\":" + quote_json_string(client_information.identifier) +
		",\"topic\":" + quote_json_string(client_information.topic) +
		",\"offset\":" + std::to_string(client_information.offset) +
		",\"prefix\":" + quote_json_string(client_information.prefix) +
		",\"ipc\":" + quote_json_string(client_information.inter_process_communication_path) + "}";
}

} // namespace treenity
