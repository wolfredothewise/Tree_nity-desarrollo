#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "contracts.hpp"

namespace treenity {

/**
 * @brief Hashmap of `client_id` to @ref ClientInfo with separate chaining.
 *
 * Buckets store singly-linked chains of nodes; the table doubles when the
 * load factor would exceed @ref max_load_. Lookups are O(1) amortized for
 * well-distributed ids.
 *
 * @note Not thread-safe: the owner must lock around every access.
 */
class ClientMap {
public:
    /**
     * @brief Constructs an empty map.
     * @param buckets  Initial number of buckets (rounded up to at least 1).
     * @param max_load Load factor above which the table doubles.
     */
    explicit ClientMap(std::size_t buckets = 16, double max_load = 0.75);

    /**
     * @brief Destroys the map, unlinking chains iteratively.
     *
     * Unlinking is iterative so a long chain cannot overflow the stack.
     */
    ~ClientMap();

    ClientMap(const ClientMap &) = delete;
    ClientMap &operator=(const ClientMap &) = delete;

    /**
     * @brief Inserts or replaces a client entry.
     * @param info Record to store. Its @ref ClientInfo::id selects the slot.
     * @return @c true if a new entry was inserted, @c false if an existing
     *         entry with the same id was replaced.
     */
    bool upsert(const ClientInfo &info);

    /**
     * @brief Looks up a client by id.
     * @param id Client identifier to search for.
     * @return Pointer to the stored record, or @c nullptr if absent. The
     *         pointer stays valid until that id is erased.
     */
    ClientInfo *find(const std::string &id);

    /// @copydoc find(const std::string &)
    const ClientInfo *find(const std::string &id) const;

    /**
     * @brief Removes a client entry.
     * @param id Client identifier to remove.
     * @return @c true if an entry was erased, @c false if absent.
     */
    bool erase(const std::string &id);

    /// @brief Number of stored entries.
    std::size_t size() const { return size_; }

    /// @brief Current number of buckets in the table.
    std::size_t bucketCount() const { return buckets_.size(); }

private:
    /**
     * @brief Chain node: one stored record plus a link to the next node.
     */
    struct Node {
        ClientInfo info;             ///< Stored client record.
        std::unique_ptr<Node> next;  ///< Next node in the chain, or null.
    };

    /**
     * @brief FNV-1a 64-bit hash of a client id.
     * @param id Identifier to hash.
     * @return Hash value, well spread for short ASCII ids.
     */
    static std::size_t hash(const std::string &id);

    /**
     * @brief Bucket index for a client id.
     * @param id Identifier to locate.
     * @return Hash of @p id modulo the current bucket count.
     */
    std::size_t index(const std::string &id) const;

    /**
     * @brief Doubles the table and relinks the existing nodes.
     *
     * Nodes are moved rather than reallocated, so pointers returned by
     * @ref find stay valid across a rehash.
     */
    void grow();

    std::vector<std::unique_ptr<Node>> buckets_; ///< Bucket array of chain heads.
    std::size_t size_ = 0;                       ///< Number of stored entries.
    double max_load_;                            ///< Load factor that triggers #grow.
};

}