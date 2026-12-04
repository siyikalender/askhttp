//
// Author: Claude (Anthropic)
//
// SPDX-License-Identifier: Unlicense
//
// Implementation of to_std_string() (see string_view.hpp).
//

#include "askhttp/string_view.hpp"

namespace askhttp {

std::string to_std_string(string_view sv)
{
  return std::string(sv);
}

} // namespace askhttp
