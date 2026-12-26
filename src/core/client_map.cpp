#include "core/client_map.hpp"

#include <cstdint>
#include <utility>

namespace treenity {

ClientMap::ClientMap(std::size_t initial_bucket_count, double maximum_load_factor)
	: bucket_list_(initial_bucket_count ? initial_bucket_count : 1),
	// A factor of zero or less would double the table on every insertion.
	maximum_load_factor_(maximum_load_factor > 0.0 ? maximum_load_factor : 0.75) {}

// Unlinks chains iteratively so a long chain cannot overflow the stack.
ClientMap::~ClientMap() {
	for (auto &head : bucket_list_)
		while (head)
			head = std::move(head->next);
}

// FNV-1a, 64 bits: short, fast and well spread for small ASCII identifiers.
std::size_t ClientMap::compute_hash(const std::string &identifier) {
	std::uint64_t hash_value = 14695981039346656037ULL;
	for (unsigned char character : identifier) {
		hash_value ^= character;
		hash_value *= 1099511628211ULL;
	}
	return static_cast<std::size_t>(hash_value);
}

std::size_t ClientMap::bucket_index(const std::string &identifier) const {
	return compute_hash(identifier) % bucket_list_.size();
}

const ClientInfo *ClientMap::find(const std::string &identifier) const {
	for (const Node *current_node = bucket_list_[bucket_index(identifier)].get(); current_node; current_node = current_node->next.get())
		if (current_node->client_information.identifier == identifier)
			return &current_node->client_information;
	return nullptr;
}

ClientInfo *ClientMap::find(const std::string &identifier) {
	return const_cast<ClientInfo *>(std::as_const(*this).find(identifier));
}

InsertionResult ClientMap::insert_or_replace(const ClientInfo &client_information) {
	if (!is_valid_name(client_information.identifier) || !is_valid_name(client_information.topic))
		return InsertionResult::rejected;
	if (ClientInfo *existing_client = find(client_information.identifier)) {
		*existing_client = client_information;
		return InsertionResult::replaced;
	}
	if (stored_client_count_ + 1 > static_cast<double>(bucket_list_.size()) * maximum_load_factor_)
		grow_bucket_list();
	auto node = std::make_unique<Node>();
	node->client_information = client_information;
	auto &head = bucket_list_[bucket_index(client_information.identifier)];
	node->next = std::move(head);
	head = std::move(node);
	++stored_client_count_;
	return InsertionResult::inserted;
}

bool ClientMap::erase(const std::string &identifier) {
	std::unique_ptr<Node> *link = &bucket_list_[bucket_index(identifier)];
	while (*link) {
		if ((*link)->client_information.identifier == identifier) {
			*link = std::move((*link)->next);
			--stored_client_count_;
			return true;
		}
		link = &(*link)->next;
	}
	return false;
}

// Doubles the table and relinks the same nodes, so pointers stay valid.
void ClientMap::grow_bucket_list() {
	std::vector<std::unique_ptr<Node>> previous_bucket_list(bucket_list_.size() * 2);
	previous_bucket_list.swap(bucket_list_);
	for (auto &head : previous_bucket_list) {
		while (head) {
			std::unique_ptr<Node> node = std::move(head);
			head = std::move(node->next);
			auto &destination_head = bucket_list_[bucket_index(node->client_information.identifier)];
			node->next = std::move(destination_head);
			destination_head = std::move(node);
		}
	}
}

} // namespace treenity
