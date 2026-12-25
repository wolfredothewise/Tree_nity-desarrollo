/**
 * @file contracts.hpp
 * @brief Types shared by the core, engine and ipc_cli modules.
 */
#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>

namespace treenity {

/**
 * @brief Maximum size of key + value, in bytes, excluding metadata.
 *
 * Larger messages are rejected.
 */
constexpr std::size_t kMaxPayload = 1024;

/**
 * @brief A message stored in a topic.
 *
 * It is delivered to the consumers of its topic whose prefix matches
 * the beginning of @ref key.
 */
struct Message {
    /// Position within the topic, assigned by the server, starting at 0.
    std::uint32_t offset = 0;

    /// Arbitrary bytes, matched against consumer prefixes.
    std::string key;

    /// Arbitrary bytes. See @ref kMaxPayload for the size limit.
    std::string value;
};

/**
 * @brief Server-side metadata of a subscriber.
 *
 * Indexed by @ref id in ClientMap. The entry is kept after the client
 * disconnects, so that it can resume later.
 */
struct ClientInfo {
    /// Unique name, matching ^[a-zA-Z0-9_.-]{1,32}$.
    std::string id;

    /// Topic to consume from, with the same format as @ref id.
    std::string topic;

    /**
     * @brief Next offset the client wants to consume within @ref topic.
     *
     * New clients start at 0. After processing offset N the client
     * commits N + 1.
     */
    std::uint32_t offset = 0;

    /// Key prefix filter. Empty means every message of the topic.
    std::string prefix;

    /// Path of the dedicated channel used to send messages to the client.
    std::string ipc_path;

    /**
     * @brief True while a subscriber with this name is running.
     *
     * A second subscription with the same name must be rejected.
     */
    bool connected = false;
};

/**
 * @brief Sends one message through a consumer channel.
 *
 * Implemented by ipc_cli and called by engine. It must be safe to call
 * from several topic threads at once.
 *
 * @param ipc_path Channel of the destination client.
 * @param message  Message to send, with its offset already set.
 * @return true if the message was sent, false otherwise. A successful
 *         send does not commit the offset: only the client's ACK does.
 */
using DeliverFn = std::function<bool(const std::string &ipc_path, const Message &message)>;

} // namespace treenity
