#include <gtest/gtest.h>

#include "core/client_map.hpp"

using treenity::ClientInfo;
using treenity::ClientMap;

static ClientInfo make(const std::string &id, std::uint32_t offset = 0) {
	ClientInfo info;
	info.id = id;
	info.offset = offset;
	return info;
}

TEST(ClientMap, EmptyMap) {
	ClientMap map;
	EXPECT_EQ(map.size(), 0u);
	EXPECT_EQ(map.find("nobody"), nullptr);
	EXPECT_FALSE(map.erase("nobody"));
}

TEST(ClientMap, UpsertReplaces) {
	ClientMap map;
	EXPECT_TRUE(map.upsert(make("a", 1)));
	EXPECT_FALSE(map.upsert(make("a", 7)));
	ASSERT_NE(map.find("a"), nullptr);
	EXPECT_EQ(map.find("a")->offset, 7u);
	EXPECT_EQ(map.size(), 1u);
}

TEST(ClientMap, ChainedCollisions) {
	ClientMap map(1, 1000.0); // one bucket: everything collides
	for (const char *id : {"a", "b", "c"})
		map.upsert(make(id));
	EXPECT_TRUE(map.erase("b")); // middle of the chain
	EXPECT_NE(map.find("a"), nullptr);
	EXPECT_EQ(map.find("b"), nullptr);
	EXPECT_NE(map.find("c"), nullptr);
	EXPECT_EQ(map.size(), 2u);
}

TEST(ClientMap, GrowthKeepsEntriesAndPointers) {
	ClientMap map(2);
	map.upsert(make("first", 42));
	ClientInfo *first = map.find("first");
	for (std::uint32_t i = 0; i < 10000; ++i)
		map.upsert(make("c" + std::to_string(i), i));
	EXPECT_GT(map.bucketCount(), 10000u);
	EXPECT_EQ(map.find("first"), first);
	for (std::uint32_t i = 0; i < 10000; ++i) {
		const ClientInfo *info = map.find("c" + std::to_string(i));
		ASSERT_NE(info, nullptr);
		EXPECT_EQ(info->offset, i);
	}
}
