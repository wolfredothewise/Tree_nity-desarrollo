#include <algorithm>
#include <gtest/gtest.h>

#include "core/prefix_trie.hpp"

using treenity::PrefixTrie;
using Ids = std::vector<std::string>;

static Ids sorted(Ids ids) {
	std::sort(ids.begin(), ids.end());
	return ids;
}

TEST(PrefixTrie, ExactPrefixAndNoMatch) {
	PrefixTrie trie;
	trie.insert("user", "c");
	EXPECT_EQ(trie.match("user"), Ids{"c"});
	EXPECT_EQ(trie.match("user.login"), Ids{"c"});
	EXPECT_TRUE(trie.match("admin").empty());
	EXPECT_TRUE(trie.match("use").empty()); // key shorter than prefix
	EXPECT_TRUE(trie.match("").empty());
}

TEST(PrefixTrie, WildcardGetsEverything) {
	PrefixTrie trie;
	trie.insert("", "all");
	EXPECT_EQ(trie.match("anything"), Ids{"all"});
	EXPECT_EQ(trie.match(""), Ids{"all"});
}

TEST(PrefixTrie, MixedAndSharedPrefixes) {
	PrefixTrie trie;
	trie.insert("", "all");
	trie.insert("user", "u1");
	trie.insert("user", "u2");
	trie.insert("user.create", "uc");
	trie.insert("admin", "a");
	EXPECT_EQ(sorted(trie.match("user.create")), (Ids{"all", "u1", "u2", "uc"}));
	EXPECT_EQ(sorted(trie.match("user.delete")), (Ids{"all", "u1", "u2"}));
}

TEST(PrefixTrie, RemoveAndPrune) {
	PrefixTrie trie;
	EXPECT_TRUE(trie.empty());
	EXPECT_FALSE(trie.remove("user", "x"));
	trie.insert("us", "short");
	trie.insert("user", "long");
	EXPECT_FALSE(trie.remove("user", "short"));
	EXPECT_TRUE(trie.remove("user", "long"));
	EXPECT_EQ(trie.match("user"), Ids{"short"});
	EXPECT_TRUE(trie.remove("us", "short"));
	EXPECT_TRUE(trie.empty());
}

TEST(PrefixTrie, BinaryKeys) {
	PrefixTrie trie;
	const std::string prefix("\x00\xff", 2);
	trie.insert(prefix, "bin");
	EXPECT_EQ(trie.match(prefix + "tail"), Ids{"bin"});
}

TEST(PrefixTrie, LargeScale) {
	PrefixTrie trie;
	for (int i = 0; i < 10000; ++i)
		trie.insert("k" + std::to_string(i) + ".", "c" + std::to_string(i));
	EXPECT_EQ(trie.match("k1234.event"), Ids{"c1234"});
	for (int i = 0; i < 10000; ++i)
		ASSERT_TRUE(trie.remove("k" + std::to_string(i) + ".", "c" + std::to_string(i)));
	EXPECT_TRUE(trie.empty());
}
