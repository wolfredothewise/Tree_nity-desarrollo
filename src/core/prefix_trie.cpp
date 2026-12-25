#include "core/prefix_trie.hpp"

#include <utility>

namespace treenity {

void PrefixTrie::insert(const std::string &prefix, const std::string &client_id) {
	if (prefix.empty()) {
		wildcard_.insert(client_id);
		return;
	}
	Node *node = &root_;
	for (char c : prefix) {
		auto &child = node->children[c];
		if (!child)
			child = std::make_unique<Node>();
		node = child.get();
	}
	node->clients.insert(client_id);
}

bool PrefixTrie::remove(const std::string &prefix, const std::string &client_id) {
	if (prefix.empty())
		return wildcard_.erase(client_id) > 0;

	std::vector<std::pair<Node *, char>> path;
	Node *node = &root_;
	for (char c : prefix) {
		auto it = node->children.find(c);
		if (it == node->children.end())
			return false;
		path.emplace_back(node, c);
		node = it->second.get();
	}
	if (node->clients.erase(client_id) == 0)
		return false;

	// Prune the branches that no longer lead to any consumer.
	for (auto it = path.rbegin(); it != path.rend(); ++it) {
		const Node &child = *it->first->children.at(it->second);
		if (!child.clients.empty() || !child.children.empty())
			break;
		it->first->children.erase(it->second);
	}
	return true;
}

std::vector<std::string> PrefixTrie::match(const std::string &key) const {
	std::vector<std::string> out(wildcard_.begin(), wildcard_.end());
	const Node *node = &root_;
	for (char c : key) {
		auto it = node->children.find(c);
		if (it == node->children.end())
			break;
		node = it->second.get();
		out.insert(out.end(), node->clients.begin(), node->clients.end());
	}
	return out;
}

bool PrefixTrie::empty() const {
	return wildcard_.empty() && root_.children.empty();
}

} // namespace treenity
