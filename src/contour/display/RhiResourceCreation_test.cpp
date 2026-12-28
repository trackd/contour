// SPDX-License-Identifier: Apache-2.0
#include <contour/display/RhiResourceCreation.hpp>

#include <catch2/catch_test_macros.hpp>

#include <cstdint>
#include <memory>
#include <utility>

using contour::display::createdOrNull;

namespace
{

/// What the device answers when a FakeResource asks to be created.
enum class Device : uint8_t
{
    Lost,
    Working,
};

/// Stands in for a QRhiResource: an object that exists before its GPU side does.
struct FakeResource
{
    Device device = Device::Lost;
    int creations = 0;

    [[nodiscard]] bool create()
    {
        ++creations;
        return device == Device::Working;
    }
};

/// Counts what it deletes, as QRhiResourceDeleter hands a resource back to its QRhi.
struct CountingDeleter
{
    int* deletions = nullptr;

    void operator()(FakeResource* resource) const
    {
        ++*deletions;
        std::default_delete<FakeResource> {}(resource);
    }
};

} // namespace

TEST_CASE("createdOrNull keeps a resource the device created", "[rhi]")
{
    auto resource = std::make_unique<FakeResource>(Device::Working);
    auto const* const address = resource.get();

    auto const created = createdOrNull(std::move(resource));

    REQUIRE(created.get() == address);
    CHECK(created->creations == 1);
}

TEST_CASE("createdOrNull releases a resource the device refused", "[rhi]")
{
    auto deletions = 0;
    auto resource = std::unique_ptr<FakeResource, CountingDeleter>(
        std::make_unique<FakeResource>(Device::Lost).release(), CountingDeleter { &deletions });

    auto const created = createdOrNull(std::move(resource));

    CHECK(created == nullptr);
    CHECK(deletions == 1);
}

TEST_CASE("createdOrNull passes a missing resource through", "[rhi]")
{
    CHECK(createdOrNull(std::unique_ptr<FakeResource> {}) == nullptr);
}
