/**
 * @file prefix_trie.hpp
 * @brief Prefix tree that finds the consumers interested in a message key.
 */
#pragma once

#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>

#include "contracts.hpp"

namespace treenity {

/**
 * @brief Consumers indexed by key prefix, one instance per topic.
 *
 * Each level of the tree is one byte of a prefix. Consumers with an empty
 * prefix are kept apart and need no traversal.
 * Not thread-safe: the owner must lock around every access.
 */
class PrefixTrie {
public:
	/**
	 * @brief Registers a consumer under a prefix.
	 * @param prefix Key prefix; empty means every message.
	 * @param client_identifier Valid client name.
	 * @return false if the prefix exceeds maximum_payload_size or the name is invalid.
	 */
	[[nodiscard]] bool insert(const std::string &prefix, const std::string &client_identifier);
	/**
	 * @brief Unregisters a consumer and prunes the branches left empty.
	 * @param prefix Prefix used when it was inserted.
	 * @param client_identifier Client name.
	 * @return true if that registration existed.
	 */
	bool remove(const std::string &prefix, const std::string &client_identifier);
	/**
	 * @brief Finds every consumer whose prefix is a prefix of the key.
	 * @param key Message key.
	 * @return Client identifiers: wildcard ones first, then from short to long prefix.
	 */
	std::vector<std::string> match(const std::string &key) const;
	/// true if no consumer is registered.
	bool empty() const;

private:
	/// Node of the tree: children by next byte, and consumers ending here.
	struct Node {
		std::map<char, std::unique_ptr<Node>> children;
		std::set<std::string> clients;
	};

	/// Consumers with an empty prefix.
	std::set<std::string> wildcard_clients_;
	/// Root of the tree, which represents the empty prefix.
	Node root_node_;
};

} // namespace treenity
