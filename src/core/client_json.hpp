#pragma once

#include <string>

#include "contracts.hpp"

namespace treenity {

// Output of the info subcommand, without trailing newline.
std::string client_information_to_json(const ClientInfo &client_information);

} // namespace treenity
