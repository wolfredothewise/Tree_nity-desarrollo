#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "contracts.hpp"

namespace treenity {

// Hashmap client_identifier -> ClientInfo with separate chaining.
// Not thread-safe: the owner must lock around every access.
enum class InsertionResult { inserted, replaced, rejected };

class ClientMap {
public:
	explicit ClientMap(std::size_t initial_bucket_count = 16, double maximum_load_factor = 0.75);
	~ClientMap();
	ClientMap(const ClientMap &) = delete;
	ClientMap &operator=(const ClientMap &) = delete;

	// Rejects an invalid client or topic name and stores nothing.
	[[nodiscard]] InsertionResult insert_or_replace(const ClientInfo &client_information);
	// nullptr if absent. The pointer stays valid until that identifier is erased.
	ClientInfo *find(const std::string &identifier);
	const ClientInfo *find(const std::string &identifier) const;
	bool erase(const std::string &identifier);

	std::size_t size() const { return stored_client_count_; }
	std::size_t bucket_count() const { return bucket_list_.size(); }

private:
	struct Node {
		ClientInfo client_information;
		std::unique_ptr<Node> next;
	};

	static std::size_t compute_hash(const std::string &identifier);
	std::size_t bucket_index(const std::string &identifier) const;
	void grow_bucket_list();

	std::vector<std::unique_ptr<Node>> bucket_list_;
	std::size_t stored_client_count_ = 0;
	double maximum_load_factor_;
};

} // namespace treenity
