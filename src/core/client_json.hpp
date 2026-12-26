#pragma once

#include <string>

#include "contracts.hpp"

namespace treenity {

// Output of the info subcommand, without trailing newline.
std::string toJson(const ClientInfo &info);

} // namespace treenity
