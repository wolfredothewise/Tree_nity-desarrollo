/**
 * @file client_map.hpp
 * @brief Hand-written hashmap that indexes client metadata.
 */
#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "contracts.hpp"

namespace treenity {

/**
 * @brief Outcome of ClientMap::insert_or_replace.
 *
 * - inserted: a new client was stored.
 * - replaced: the client existed and was overwritten.
 * - rejected: invalid client or topic name, nothing was stored.
 */
enum class InsertionResult { inserted, replaced, rejected };

/**
 * @brief Hashmap from client identifier to ClientInfo with separate chaining.
 *
 * Uses FNV-1a hashing. Lookup is O(1) on average and O(n) in the worst case.
 * Not thread-safe: the owner must lock around every access, including the
 * use of the returned pointers.
 */
class ClientMap {
public:
	/**
	 * @brief Creates an empty map.
	 * @param initial_bucket_count Number of buckets; zero is treated as one.
	 * @param maximum_load_factor Growth threshold; values <= 0 become 0.75.
	 */
	explicit ClientMap(std::size_t initial_bucket_count = 16, double maximum_load_factor = 0.75);
	/// Frees every chain iteratively to avoid deep recursion.
	~ClientMap();
	/// Copying is disabled: the map owns its nodes exclusively.
	ClientMap(const ClientMap &) = delete;
	ClientMap &operator=(const ClientMap &) = delete;

	/**
	 * @brief Stores a client, overwriting an entry with the same identifier.
	 * @param client_information Metadata to copy into the map.
	 * @return What happened. See InsertionResult.
	 */
	[[nodiscard]] InsertionResult insert_or_replace(const ClientInfo &client_information);
	/**
	 * @brief Looks up a client for modification.
	 *
	 * Do not change the identifier through the pointer: it is the key.
	 *
	 * @param identifier Client name.
	 * @return Pointer valid until that client is erased, or nullptr.
	 */
	ClientInfo *find(const std::string &identifier);
	/**
	 * @brief Read-only version of find.
	 * @param identifier Client name.
	 * @return Pointer to the metadata, or nullptr.
	 */
	const ClientInfo *find(const std::string &identifier) const;
	/**
	 * @brief Removes a client.
	 * @param identifier Client name.
	 * @return true if it existed.
	 */
	bool erase(const std::string &identifier);

	/// Number of stored clients.
	std::size_t size() const { return stored_client_count_; }
	/// Current number of buckets.
	std::size_t bucket_count() const { return bucket_list_.size(); }

private:
	/// Element of a bucket chain; owns the next one.
	struct Node {
		ClientInfo client_information;
		std::unique_ptr<Node> next;
	};

	/// 64-bit FNV-1a hash of the identifier.
	static std::size_t compute_hash(const std::string &identifier);
	/// Bucket that corresponds to the identifier.
	std::size_t bucket_index(const std::string &identifier) const;
	/// Doubles the buckets and relinks the same nodes, so pointers stay valid.
	void grow_bucket_list();

	/// Head of each chain.
	std::vector<std::unique_ptr<Node>> bucket_list_;
	/// Number of stored clients.
	std::size_t stored_client_count_ = 0;
	/// Clients per bucket that triggers growth.
	double maximum_load_factor_;
};

} // namespace treenity
