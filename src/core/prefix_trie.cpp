#include "core/prefix_trie.hpp"

#include <utility>

namespace treenity {

bool PrefixTrie::insert(const std::string &prefix, const std::string &client_identifier) {
	// Bounding the depth also bounds the recursion that frees the nodes.
	if (prefix.size() > maximum_payload_size || !is_valid_name(client_identifier))
		return false;
	if (prefix.empty()) {
		wildcard_clients_.insert(client_identifier);
		return true;
	}
	Node *node = &root_node_;
	for (char character : prefix) {
		auto &child = node->children[character];
		if (!child)
			child = std::make_unique<Node>();
		node = child.get();
	}
	node->clients.insert(client_identifier);
	return true;
}

bool PrefixTrie::remove(const std::string &prefix, const std::string &client_identifier) {
	if (prefix.empty())
		return wildcard_clients_.erase(client_identifier) > 0;

	std::vector<std::pair<Node *, char>> path;
	Node *node = &root_node_;
	for (char character : prefix) {
		auto iterator = node->children.find(character);
		if (iterator == node->children.end())
			return false;
		path.emplace_back(node, character);
		node = iterator->second.get();
	}
	if (node->clients.erase(client_identifier) == 0)
		return false;

	// Prune the branches that no longer lead to any consumer.
	for (auto iterator = path.rbegin(); iterator != path.rend(); ++iterator) {
		const Node &child = *iterator->first->children.at(iterator->second);
		if (!child.clients.empty() || !child.children.empty())
			break;
		iterator->first->children.erase(iterator->second);
	}
	return true;
}

std::vector<std::string> PrefixTrie::match(const std::string &key) const {
	std::vector<std::string> result(wildcard_clients_.begin(), wildcard_clients_.end());
	const Node *node = &root_node_;
	for (char character : key) {
		auto iterator = node->children.find(character);
		if (iterator == node->children.end())
			break;
		node = iterator->second.get();
		result.insert(result.end(), node->clients.begin(), node->clients.end());
	}
	return result;
}

bool PrefixTrie::empty() const {
	return wildcard_clients_.empty() && root_node_.children.empty();
}

} // namespace treenity
