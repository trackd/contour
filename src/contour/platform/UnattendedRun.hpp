// SPDX-License-Identifier: Apache-2.0
#pragma once

/// @file
/// Whether anybody is there to answer a dialog. Windows reports a crash or a failed assertion in one; a CI
/// job or a script has nobody to close it and would hang on it, whereas a user needs the report it leaves
/// behind.

#include <core/Environment.hpp>

#include <string_view>

namespace contour::platform
{

/// The environment variable that declares a run unattended: set to anything but empty or `0`.
inline constexpr auto UnattendedVariable = std::string_view { "CONTOUR_UNATTENDED" };

/// @param environment Where UnattendedVariable is looked up.
/// @return Whether nobody is there to answer a dialog. False unless declared, so that a user's crash is
/// reported.
[[nodiscard]] inline bool isUnattendedRun(core::Environment const& environment)
{
    auto const value = environment.get(UnattendedVariable);
    return value && !value->empty() && *value != "0";
}

} // namespace contour::platform
