#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>

namespace treenity {

/**
 * @brief Maximum payload size, in bytes, accepted by the broker.
 *
 * Producers that send a larger value are expected to be rejected.
 */
constexpr std::size_t kMaxPayload = 1024;

/**
 * @brief A single log entry published to a topic.
 *
 * Each message is stamped with a monotonically increasing @ref offset
 * within its topic and dispatched to every consumer whose prefix is a
 * prefix of @ref key.
 */
struct Message {
    /// Position of this message in its topic's log, starting at 0.
    std::uint32_t offset = 0;

    /// Routing key used to match consumers by prefix.
    std::string key;

    /// Opaque payload. Its size is bounded by @ref kMaxPayload.
    std::string value;
};

/**
 * @brief Registration record for a connected consumer.
 *
 * The broker keeps one instance per client in a @ref ClientMap and
 * indexes @ref prefix in the @ref PrefixTrie of the matching topic.
 */
struct ClientInfo {
    /// Unique client identifier. Must not be empty.
    std::string id;

    /// Topic this client consumes from.
    std::string topic;

    /**
     * @brief Last delivered offset for this client within @ref topic.
     *
     * On reconnect the broker resumes delivery from this position.
     */
    std::uint32_t offset = 0;

    /**
     * @brief Key prefix filter.
     *
     * An empty prefix subscribes to every message on the topic (wildcard).
     */
    std::string prefix;

    /// Path of the IPC endpoint used to push messages to this client.
    std::string ipc_path;

    /// Whether the client is currently connected to its IPC endpoint.
    bool connected = false;
};

/**
 * @brief Pushes a single message to the client owning @p ipc_path.
 *
 * @param ipc_path Endpoint of the destination client.
 * @param message  Message to deliver; @ref Message::offset is already set.
 * @return @c true if the delivery succeeded, @c false if it failed and
 *         the message should be treated as undelivered for that client.
 */
using DeliverFn = std::function<bool(const std::string &ipc_path, const Message &)>;

}