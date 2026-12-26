#include <gtest/gtest.h>

#include "core/client_map.hpp"

using treenity::ClientInfo;
using treenity::ClientMap;

static ClientInfo make_client_information(const std::string &identifier, std::uint32_t offset = 0) {
	ClientInfo client_information;
	client_information.identifier = identifier;
	client_information.offset = offset;
	return client_information;
}

TEST(ClientMap, EmptyMap) {
	ClientMap client_map;
	EXPECT_EQ(client_map.size(), 0u);
	EXPECT_EQ(client_map.find("nobody"), nullptr);
	EXPECT_FALSE(client_map.erase("nobody"));
}

TEST(ClientMap, UpsertReplaces) {
	ClientMap client_map;
	EXPECT_TRUE(client_map.insert_or_replace(make_client_information("a", 1)));
	EXPECT_FALSE(client_map.insert_or_replace(make_client_information("a", 7)));
	ASSERT_NE(client_map.find("a"), nullptr);
	EXPECT_EQ(client_map.find("a")->offset, 7u);
	EXPECT_EQ(client_map.size(), 1u);
}

TEST(ClientMap, ChainedCollisions) {
	ClientMap client_map(1, 1000.0); // one bucket: everything collides
	for (const char *identifier : {"a", "b", "c"})
		client_map.insert_or_replace(make_client_information(identifier));
	EXPECT_TRUE(client_map.erase("b")); // middle of the chain
	EXPECT_NE(client_map.find("a"), nullptr);
	EXPECT_EQ(client_map.find("b"), nullptr);
	EXPECT_NE(client_map.find("c"), nullptr);
	EXPECT_EQ(client_map.size(), 2u);
}

TEST(ClientMap, GrowthKeepsEntriesAndPointers) {
	ClientMap client_map(2);
	client_map.insert_or_replace(make_client_information("first", 42));
	ClientInfo *first = client_map.find("first");
	for (std::uint32_t number = 0; number < 10000; ++number)
		client_map.insert_or_replace(make_client_information("c" + std::to_string(number), number));
	EXPECT_GT(client_map.bucket_count(), 10000u);
	EXPECT_EQ(client_map.find("first"), first);
	for (std::uint32_t number = 0; number < 10000; ++number) {
		const ClientInfo *client_information = client_map.find("c" + std::to_string(number));
		ASSERT_NE(client_information, nullptr);
		EXPECT_EQ(client_information->offset, number);
	}
}
