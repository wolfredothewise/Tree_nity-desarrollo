#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>

namespace treenity {

// Maximum size of key + value, metadata excluded.
constexpr std::size_t kMaxPayload = 1024;

struct Message {
	std::uint32_t offset = 0;
	std::string key;
	std::string value;
};

struct ClientInfo {
	std::string id;
	std::string topic;
	std::uint32_t offset = 0; // next offset the client wants to consume
	std::string prefix;       // empty means "every message"
	std::string ipc_path;
	bool connected = false;   // rejects two live subscribers with one name
};

// Implemented by ipc_cli, called by engine.
using DeliverFn = std::function<bool(const std::string &ipc_path, const Message &)>;

} // namespace treenity
