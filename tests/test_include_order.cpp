//
// Author: Claude (Anthropic)
//
// SPDX-License-Identifier: Unlicense
//
// Include order of the public headers and the namespace. The library
// declares nothing in the global namespace, so the include order no longer
// matters (with Boost 1.83 server.hpp after mcp.hpp once failed to compile
// while the Beast/Asio session templates were instantiated in application
// code). This file guards against a regression: it uses fully qualified
// names only and declares, at global scope, names the library used to
// declare globally.
//

#include <boost/test/unit_test.hpp>

#include <memory>
#include <string>
#include <string_view>
#include <type_traits>

#include <boost/beast/core/string.hpp>

// Names the library used to declare globally; they must not clash any more.
namespace detail { inline int user_value = 1; }
using query = int;
namespace http {}

#include "askhttp/mcp.hpp"
#include "askhttp/json_fields.hpp"
#include "askhttp/provider.hpp"
#include "askhttp/server.hpp"

BOOST_AUTO_TEST_SUITE(include_order)

BOOST_AUTO_TEST_CASE(server_after_mcp)
{
  auto responses = std::make_shared<askhttp::response_map>();
  askhttp::add(*responses, "/mcp", askhttp::mcp({.name = "include_order", .version = "1.0"}));
  askhttp::add(*responses, "/api", askhttp::json_rpc());
  BOOST_TEST(responses->size() == 2u);

  void (*start)(askhttp::tcp::endpoint const&, const int, std::shared_ptr<askhttp::response_map>,
                askhttp::server_control*, askhttp::authorizer) = &askhttp::start_server;
  BOOST_TEST(start != nullptr);

  BOOST_TEST(askhttp::get_field(boost::json::parse(R"({"a":"b"})"), "/a").value_or("") == "b");
}

BOOST_AUTO_TEST_CASE(no_global_names)
{
  static_assert(std::is_same_v<::query, int>);
  static_assert(std::is_same_v<askhttp::string_view, std::string_view>);
  BOOST_TEST(::detail::user_value == 1);
}

BOOST_AUTO_TEST_CASE(beast_string_view_interop)
{
  boost::beast::string_view b = "x";
  std::string_view s = b;
  boost::beast::string_view back = s;
  BOOST_TEST(std::string(back) == "x");
}

BOOST_AUTO_TEST_SUITE_END()
