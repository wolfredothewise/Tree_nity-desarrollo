#include <gtest/gtest.h>

#include "core/client_json.hpp"

using treenity::ClientInfo;

TEST(ClientJson, MatchesSubjectExample) {
	ClientInfo info{"client0", "user_events", 4, "user.create",
		"/tmp/treenity.server.1337.client0", true};
	EXPECT_EQ(treenity::toJson(info),
		"{\"client\":\"client0\",\"topic\":\"user_events\",\"offset\":4,"
		"\"prefix\":\"user.create\","
		"\"ipc\":\"/tmp/treenity.server.1337.client0\"}");
}

TEST(ClientJson, EscapesPrefix) {
	ClientInfo info;
	info.prefix = "a\"b\\c\n";
	EXPECT_NE(treenity::toJson(info).find("\"prefix\":\"a\\\"b\\\\c\\u000a\""),
		std::string::npos);
}
