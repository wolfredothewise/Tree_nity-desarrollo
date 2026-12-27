/**
 * @file client_json_test.cpp
 * @brief Unit tests of the info JSON output.
 */
#include <gtest/gtest.h>

#include "core/client_json.hpp"

using treenity::ClientInfo;

/// The output is identical to the format required by the subject.
TEST(ClientJson, MatchesSubjectExample) {
	ClientInfo client_information{"client0", "user_events", 4, "user.create",
		"/tmp/treenity.server.1337.client0", true};
	EXPECT_EQ(treenity::client_information_to_json(client_information),
		"{\"client\":\"client0\",\"topic\":\"user_events\",\"offset\":4,"
		"\"prefix\":\"user.create\","
		"\"ipc\":\"/tmp/treenity.server.1337.client0\"}");
}

/// Quotes, backslashes and control characters are escaped.
TEST(ClientJson, EscapesPrefix) {
	ClientInfo client_information;
	client_information.prefix = "a\"b\\c\n";
	EXPECT_NE(treenity::client_information_to_json(client_information).find("\"prefix\":\"a\\\"b\\\\c\\u000a\""),
		std::string::npos);
}
