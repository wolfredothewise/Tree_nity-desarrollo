/**
 * @file client_json.hpp
 * @brief JSON serialization for the info subcommand.
 */
#pragma once

#include <string>

#include "contracts.hpp"

namespace treenity {

/**
 * @brief Builds the JSON object printed by the info subcommand.
 *
 * Field order: client, topic, offset, prefix, ipc. No spaces and no final
 * newline. Quotes, backslashes and control characters are escaped.
 *
 * @param client_information Metadata to serialize.
 * @return The JSON text.
 */
std::string client_information_to_json(const ClientInfo &client_information);

} // namespace treenity
