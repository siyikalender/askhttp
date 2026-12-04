//
// Authors: Selçuk İyikalender
//          Claude (Anthropic)
//
// SPDX-License-Identifier: Unlicense
//
// Implementation of the JSON field accessors (see json_fields.hpp).
//

#include "askhttp/json_fields.hpp"
#include "askhttp/json_rpc.hpp"
#include "askhttp/json_writer.hpp"

#include <stdexcept>

namespace askhttp {

boost::optional<std::string>
to_text(const boost::json::value& p_value)
{
  if (p_value.is_null())
    return boost::optional<std::string>();

  if (p_value.is_string())
  {
    auto const& s = p_value.as_string();
    return std::string(s.data(), s.size());
  }

  if (p_value.is_int64())
    return std::to_string(p_value.as_int64());

  if (p_value.is_uint64())
    return std::to_string(p_value.as_uint64());

  if (p_value.is_double())
  {
    std::string text;
    text << p_value.as_double();   // shortest round-trip form (json_writer.hpp)
    return text;
  }

  if (p_value.is_bool())
    return std::string(p_value.as_bool() ? "true" : "false");

  return boost::json::serialize(p_value);
}

boost::optional<std::string>
get_field(const boost::json::value&  p_data,
          std::string_view           p_pointer)
{
  boost::system::error_code ec;
  auto const* v = p_data.find_pointer(boost::json::string_view(p_pointer.data(), p_pointer.size()), ec);

  if (ec == boost::json::error::missing_slash || ec == boost::json::error::invalid_escape)
    throw std::invalid_argument("invalid JSON pointer: " + std::string(p_pointer));

  if (!v)
    return boost::optional<std::string>();

  return to_text(*v);
}

std::string
get_required_field(const boost::json::value&  p_data,
                   std::string_view           p_pointer)
                   {
                   auto result = get_field(p_data, p_pointer);

                   if (!result)
                   {
                   throw rpc_error(rpc_code::invalid_params, "missing required field: " + std::string(p_pointer));
  }

  return *result;
}

} // namespace askhttp
