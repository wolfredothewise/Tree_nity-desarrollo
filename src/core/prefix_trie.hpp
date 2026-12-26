#pragma once

#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>

#include "contracts.hpp"

namespace treenity {

// Consumers indexed by key prefix. One instance per topic.
// Not thread-safe: the owner must lock around every access.
class PrefixTrie {
public:
	// Rejects a prefix longer than any possible key.
	[[nodiscard]] bool insert(const std::string &prefix, const std::string &client_identifier);
	bool remove(const std::string &prefix, const std::string &client_identifier);
	// Every consumer whose prefix is a prefix of key.
	std::vector<std::string> match(const std::string &key) const;
	bool empty() const;

private:
	struct Node {
		std::map<char, std::unique_ptr<Node>> children;
		std::set<std::string> clients;
	};

	std::set<std::string> wildcard_clients_; // empty prefix, never walks the tree
	Node root_node_;
};

} // namespace treenity
