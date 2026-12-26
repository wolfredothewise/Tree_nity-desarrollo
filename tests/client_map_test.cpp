#include <gtest/gtest.h>

#include "core/client_map.hpp"

using treenity::ClientInfo;
using treenity::ClientMap;
using treenity::InsertionResult;

static ClientInfo make_client_information(const std::string &identifier, std::uint32_t offset = 0) {
	ClientInfo client_information;
	client_information.identifier = identifier;
	client_information.topic = "topic";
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
	EXPECT_EQ(client_map.insert_or_replace(make_client_information("a", 1)), InsertionResult::inserted);
	EXPECT_EQ(client_map.insert_or_replace(make_client_information("a", 7)), InsertionResult::replaced);
	ASSERT_NE(client_map.find("a"), nullptr);
	EXPECT_EQ(client_map.find("a")->offset, 7u);
	EXPECT_EQ(client_map.size(), 1u);
}

TEST(ClientMap, ChainedCollisions) {
	ClientMap client_map(1, 1000.0); // one bucket: everything collides
	for (const char *identifier : {"a", "b", "c"})
		ASSERT_EQ(client_map.insert_or_replace(make_client_information(identifier)), InsertionResult::inserted);
	EXPECT_TRUE(client_map.erase("b")); // middle of the chain
	EXPECT_NE(client_map.find("a"), nullptr);
	EXPECT_EQ(client_map.find("b"), nullptr);
	EXPECT_NE(client_map.find("c"), nullptr);
	EXPECT_EQ(client_map.size(), 2u);
}

TEST(ClientMap, GrowthKeepsEntriesAndPointers) {
	ClientMap client_map(2);
	ASSERT_EQ(client_map.insert_or_replace(make_client_information("first", 42)), InsertionResult::inserted);
	ClientInfo *first = client_map.find("first");
	for (std::uint32_t number = 0; number < 10000; ++number)
		ASSERT_EQ(client_map.insert_or_replace(make_client_information("c" + std::to_string(number), number)), InsertionResult::inserted);
	EXPECT_GT(client_map.bucket_count(), 10000u);
	EXPECT_EQ(client_map.find("first"), first);
	for (std::uint32_t number = 0; number < 10000; ++number) {
		const ClientInfo *client_information = client_map.find("c" + std::to_string(number));
		ASSERT_NE(client_information, nullptr);
		EXPECT_EQ(client_information->offset, number);
	}
}

TEST(ClientMap, RejectsInvalidNames) {
	ClientMap client_map;
	for (const std::string &identifier : {std::string(), std::string(33, 'a'), std::string("a b"), std::string("a/b")})
		EXPECT_EQ(client_map.insert_or_replace(make_client_information(identifier)), InsertionResult::rejected);
	EXPECT_EQ(client_map.size(), 0u);
}
