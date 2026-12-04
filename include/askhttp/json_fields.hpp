//
// Authors: Selçuk İyikalender
//          Claude (Anthropic)
//
// SPDX-License-Identifier: Unlicense
//
// Access to the fields of a parsed JSON request (e.g. the "params" a
// JSON-RPC handler receives), by JSON Pointer: "/name" or "/address/city".
//
//   get_field(params, "/note")           its text, or an empty optional
//   get_required_field(params, "/text")  its text; throws rpc_error -32602
//                                        if it is missing or null
//
// For the raw JSON value, call boost::json::value::find_pointer() directly.
//
// Values are returned raw (not escaped); json_escape() escapes them for
// JSON text.
//

#ifndef ASKHTTP_JSON_FIELDS_HPP
#define ASKHTTP_JSON_FIELDS_HPP

#include <string>
#include <string_view>

#include <boost/json.hpp>
#include <boost/optional.hpp>

namespace askhttp {

/// Text form of a JSON value.
///   null           -> empty optional
///   string         -> the string
///   number         -> its decimal text ("42", "-7", "0.1")
///   true / false   -> "true" / "false" (as property_tree gave them)
///   array / object -> its JSON text
boost::optional<std::string>
to_text(const boost::json::value& p_value);

/// Returns the raw value of an optional field (no escaping; apply
/// json_escape() if needed). A missing field and JSON null both give an
/// empty optional. (With property_tree, null arrived as the text "null".)
///
/// p_pointer is a JSON Pointer (RFC 6901): "/text", "/address/city",
/// "/list/0". "/" and "~" in keys are escaped as "~1" and "~0".
/// Throws std::invalid_argument if the pointer is malformed (no leading
/// "/", invalid "~" escape).
boost::optional<std::string>
get_field(const boost::json::value&  p_data,
          std::string_view           p_pointer);

/// Returns the value of a field that must be present and not null.
/// Throws rpc_error with code -32602 (Invalid params) otherwise, which a
/// JSON-RPC client receives as an error response.
///
/// Like get_field(), p_pointer is a JSON Pointer ("/id") and a malformed
/// pointer throws std::invalid_argument. The value is returned raw; apply
/// json_escape() if needed.
std::string
get_required_field(const boost::json::value&  p_data,
                   std::string_view           p_pointer);

} // namespace askhttp

// ASKHTTP_JSON_FIELDS_HPP
#endif
