//
// Author: Claude (Anthropic)
//
// SPDX-License-Identifier: Unlicense
//
// Common string_view alias and a conversion helper.
//
// askhttp::string_view is std::string_view. Boost >= 1.81 Beast uses
// boost::core::string_view, which converts implicitly to and from
// std::string_view, so values can be passed to and taken from Beast
// directly. to_std_string() is kept for compatibility; std::string(sv) is
// equivalent.
//

#ifndef ASKHTTP_STRING_VIEW_HPP
#define ASKHTTP_STRING_VIEW_HPP

#include <string>
#include <string_view>

namespace askhttp {

using string_view = std::string_view;

// Copies the viewed characters into a std::string.
// Also use this when a NUL-terminated string is needed: string_view::data()
// does not guarantee a terminating NUL.
std::string to_std_string(string_view sv);

} // namespace askhttp

// ASKHTTP_STRING_VIEW_HPP
#endif
