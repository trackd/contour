// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <memory>

namespace contour::display
{

/// Builds a resource's GPU side, keeping the resource only if that worked.
///
/// QRhi hands out a resource object first and allocates on create(). An object whose create() failed must
/// not be used: on a lost Direct3D 11 device, queueing a write to such a buffer copies through a null
/// pointer. The device reports its loss only when the frame is presented, so every resource created earlier
/// in that frame -- as on returning to a window whose GPU was reset -- can fail this way.
/// @param resource The resource to create; anything with a QRhi-style `bool create()`.
/// @return @p resource, or null if it could not be created.
template <typename T, typename Deleter>
[[nodiscard]] std::unique_ptr<T, Deleter> createdOrNull(std::unique_ptr<T, Deleter> resource)
{
    if (resource != nullptr && !resource->create())
        resource.reset();
    return resource;
}

} // namespace contour::display
