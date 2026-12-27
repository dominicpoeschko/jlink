// JLink where SEGGER's library was not found (JLinkAbsent.cpp in place of the library): the program links, says
// beforehand that it has no J-Link, and an attempt to use one ends in an error that says why.

#include "jlink/JLink.hpp"

#include "Check.hpp"

#include <functional>
#include <stdexcept>
#include <string>
#include <string_view>

namespace {
std::string errorOf(std::function<void()> const& act) {
    try {
        act();
    } catch(std::runtime_error const& e) { return e.what(); }
    return {};
}

JLink::Connection connectionTo(std::string const& host,
                               std::string const& probe) {
    JLink::Connection connection{};
    connection.host  = host;
    connection.probe = probe;
    return connection;
}

void open(JLink::Connection const& connection) {
    JLink const jlink{"TEST_DEVICE",
                      4000,
                      connection,
                      [](std::string_view) {},
                      [](std::string_view) {}};
}
}   // namespace

int main() {
    static_assert(!JLink::builtIn);

    constexpr std::string_view why{"built without SEGGER's J-Link library"};
    CHECK(errorOf([] { open(connectionTo("", "")); }).contains(why), "the only one on USB");
    CHECK(errorOf([] { open(connectionTo("", "a name")); }).contains(why), "one by its name");
    CHECK(errorOf([] { open(connectionTo("192.0.2.1", "")); }).contains(why), "one at an address");
    CHECK(errorOf([] { JLink::listProbes(); }).contains(why), "a list of them");

    // what needs no J-Link works
    CHECK((JLink::parseCommand("w4 0x4001A004 0x01000000")
           == JLink::MemoryWrite{0x4001A004, 0x01000000}),
          "a command's text is read");

    return jlink_test::report();
}
