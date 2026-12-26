#include <algorithm>
#include <gtest/gtest.h>

#include "core/prefix_trie.hpp"

using treenity::PrefixTrie;
using Identifier_List = std::vector<std::string>;

static Identifier_List sorted(Identifier_List identifiers) {
	std::sort(identifiers.begin(), identifiers.end());
	return identifiers;
}

TEST(PrefixTrie, ExactPrefixAndNoMatch) {
	PrefixTrie prefix_trie;
	ASSERT_TRUE(prefix_trie.insert("user", "c"));
	EXPECT_EQ(prefix_trie.match("user"), Identifier_List{"c"});
	EXPECT_EQ(prefix_trie.match("user.login"), Identifier_List{"c"});
	EXPECT_TRUE(prefix_trie.match("admin").empty());
	EXPECT_TRUE(prefix_trie.match("use").empty()); // key shorter than prefix
	EXPECT_TRUE(prefix_trie.match("").empty());
}

TEST(PrefixTrie, WildcardGetsEverything) {
	PrefixTrie prefix_trie;
	ASSERT_TRUE(prefix_trie.insert("", "all"));
	EXPECT_EQ(prefix_trie.match("anything"), Identifier_List{"all"});
	EXPECT_EQ(prefix_trie.match(""), Identifier_List{"all"});
}

TEST(PrefixTrie, MixedAndSharedPrefixes) {
	PrefixTrie prefix_trie;
	ASSERT_TRUE(prefix_trie.insert("", "all"));
	ASSERT_TRUE(prefix_trie.insert("user", "u1"));
	ASSERT_TRUE(prefix_trie.insert("user", "u2"));
	ASSERT_TRUE(prefix_trie.insert("user.create", "uc"));
	ASSERT_TRUE(prefix_trie.insert("admin", "a"));
	EXPECT_EQ(sorted(prefix_trie.match("user.create")), (Identifier_List{"all", "u1", "u2", "uc"}));
	EXPECT_EQ(sorted(prefix_trie.match("user.delete")), (Identifier_List{"all", "u1", "u2"}));
}

TEST(PrefixTrie, RemoveAndPrune) {
	PrefixTrie prefix_trie;
	EXPECT_TRUE(prefix_trie.empty());
	EXPECT_FALSE(prefix_trie.remove("user", "x"));
	ASSERT_TRUE(prefix_trie.insert("us", "short"));
	ASSERT_TRUE(prefix_trie.insert("user", "long"));
	EXPECT_FALSE(prefix_trie.remove("user", "short"));
	EXPECT_TRUE(prefix_trie.remove("user", "long"));
	EXPECT_EQ(prefix_trie.match("user"), Identifier_List{"short"});
	EXPECT_TRUE(prefix_trie.remove("us", "short"));
	EXPECT_TRUE(prefix_trie.empty());
}

TEST(PrefixTrie, BinaryKeys) {
	PrefixTrie prefix_trie;
	const std::string prefix("\x00\xff", 2);
	ASSERT_TRUE(prefix_trie.insert(prefix, "bin"));
	EXPECT_EQ(prefix_trie.match(prefix + "tail"), Identifier_List{"bin"});
}

TEST(PrefixTrie, LargeScale) {
	PrefixTrie prefix_trie;
	for (int number = 0; number < 10000; ++number)
		ASSERT_TRUE(prefix_trie.insert("k" + std::to_string(number) + ".", "c" + std::to_string(number)));
	EXPECT_EQ(prefix_trie.match("k1234.event"), Identifier_List{"c1234"});
	for (int number = 0; number < 10000; ++number)
		ASSERT_TRUE(prefix_trie.remove("k" + std::to_string(number) + ".", "c" + std::to_string(number)));
	EXPECT_TRUE(prefix_trie.empty());
}

TEST(PrefixTrie, RejectsOversizedPrefix) {
	PrefixTrie prefix_trie;
	EXPECT_FALSE(prefix_trie.insert(std::string(treenity::maximum_payload_size + 1, 'a'), "client"));
	EXPECT_TRUE(prefix_trie.empty());
}
