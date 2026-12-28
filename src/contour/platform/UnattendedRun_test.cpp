// SPDX-License-Identifier: Apache-2.0
#include <contour/platform/UnattendedRun.hpp>

#include <core/testing/Environment.hpp>

#include <catch2/catch_test_macros.hpp>

#include <string>
#include <utility>

using contour::platform::isUnattendedRun;
using contour::platform::UnattendedVariable;
using core::testing::FakeEnvironment;

TEST_CASE("UnattendedRun: a run is attended unless it is declared otherwise", "[platform]")
{
    auto const with = [](std::string value) {
        return FakeEnvironment { { { std::string(UnattendedVariable), std::move(value) } } };
    };

    CHECK_FALSE(isUnattendedRun(FakeEnvironment {}));
    CHECK_FALSE(isUnattendedRun(with("")));
    CHECK_FALSE(isUnattendedRun(with("0")));
    CHECK(isUnattendedRun(with("1")));
}
