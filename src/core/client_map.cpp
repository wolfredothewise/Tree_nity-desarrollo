#include "core/client_map.hpp"

#include <cstdint>
#include <utility>

namespace treenity {

ClientMap::ClientMap(std::size_t buckets, double max_load)
	: buckets_(buckets ? buckets : 1), max_load_(max_load) {}

// Unlinks chains iteratively so a long chain cannot overflow the stack.
ClientMap::~ClientMap() {
	for (auto &head : buckets_)
		while (head)
			head = std::move(head->next);
}

// FNV-1a, 64 bits: short, fast and well spread for small ASCII ids.
std::size_t ClientMap::hash(const std::string &id) {
	std::uint64_t h = 14695981039346656037ULL;
	for (unsigned char c : id) {
		h ^= c;
		h *= 1099511628211ULL;
	}
	return static_cast<std::size_t>(h);
}

std::size_t ClientMap::index(const std::string &id) const {
	return hash(id) % buckets_.size();
}

const ClientInfo *ClientMap::find(const std::string &id) const {
	for (const Node *n = buckets_[index(id)].get(); n; n = n->next.get())
		if (n->info.id == id)
			return &n->info;
	return nullptr;
}

ClientInfo *ClientMap::find(const std::string &id) {
	return const_cast<ClientInfo *>(std::as_const(*this).find(id));
}

bool ClientMap::upsert(const ClientInfo &info) {
	if (ClientInfo *existing = find(info.id)) {
		*existing = info;
		return false;
	}
	if (size_ + 1 > static_cast<double>(buckets_.size()) * max_load_)
		grow();
	auto node = std::make_unique<Node>();
	node->info = info;
	auto &head = buckets_[index(info.id)];
	node->next = std::move(head);
	head = std::move(node);
	++size_;
	return true;
}

bool ClientMap::erase(const std::string &id) {
	std::unique_ptr<Node> *link = &buckets_[index(id)];
	while (*link) {
		if ((*link)->info.id == id) {
			*link = std::move((*link)->next);
			--size_;
			return true;
		}
		link = &(*link)->next;
	}
	return false;
}

// Doubles the table and relinks the same nodes, so pointers stay valid.
void ClientMap::grow() {
	std::vector<std::unique_ptr<Node>> old(buckets_.size() * 2);
	old.swap(buckets_);
	for (auto &head : old) {
		while (head) {
			std::unique_ptr<Node> node = std::move(head);
			head = std::move(node->next);
			auto &dst = buckets_[index(node->info.id)];
			node->next = std::move(dst);
			dst = std::move(node);
		}
	}
}

} // namespace treenity
