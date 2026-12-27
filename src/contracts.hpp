/**
 * @file contracts.hpp
 * @brief Types and limits shared by the core, engine and ipc_cli modules.
 */
#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>

namespace treenity {

/// Maximum size of key + value in bytes, excluding metadata.
constexpr std::size_t maximum_payload_size = 1024;

/// Maximum length of a client or topic name.
constexpr std::size_t maximum_name_length = 32;

/**
 * @brief Checks a client or topic name against ^[a-zA-Z0-9_.-]{1,32}$.
 * @param name Name to check.
 * @return true if the name is valid.
 */
inline bool is_valid_name(const std::string &name) {
	if (name.empty() || name.size() > maximum_name_length)
		return false;
	for (char character : name) {
		const bool is_allowed = (character >= 'a' && character <= 'z') ||
			(character >= 'A' && character <= 'Z') ||
			(character >= '0' && character <= '9') ||
			character == '_' || character == '.' || character == '-';
		if (!is_allowed)
			return false;
	}
	return true;
}

/// A message stored in a topic.
struct Message {
	/// Position within the topic, assigned by the server, starting at 0.
	std::uint32_t offset = 0;
	/// Arbitrary bytes, matched against consumer prefixes.
	std::string key;
	/// Arbitrary bytes.
	std::string value;
};

/// Server-side metadata of a subscriber, kept after it disconnects.
struct ClientInfo {
	/// Unique name of the client.
	std::string identifier;
	/// Topic to consume from.
	std::string topic;
	/// Next offset to consume: after processing N the client commits N + 1.
	std::uint32_t offset = 0;
	/// Key prefix filter. Empty means every message.
	std::string prefix;
	/// Path of the dedicated inter-process communication channel.
	std::string inter_process_communication_path;
	/// True while a subscriber with this name is running.
	bool is_connected = false;
};

/**
 * @brief Sends one message through a consumer channel.
 *
 * Implemented by ipc_cli and called by engine from several topic threads,
 * so it must be thread-safe.
 *
 * @param channel_path Channel of the destination client.
 * @param message Message to send, with its offset already set.
 * @return true if the message was sent. Only the client ACK commits it.
 */
using DeliverFunction = std::function<bool(const std::string &channel_path, const Message &message)>;

} // namespace treenity
