#include <type_traits>

#include <gtest/gtest.h>

#include "auto_unit/auto_unit.h"

namespace
{

struct UserId
{
	AUTO_UNIT_OF(UserId, int, AUTO_UNIT_COMPARABLE)
};

TEST(MarkerTest, HoldsValue)
{
	constexpr UserId id(42);
	static_assert(std::is_same_v<UserId::value_type, int>);
	EXPECT_EQ(id.AsPrimitive(), 42);
	EXPECT_EQ(UserId().AsPrimitive(), 0);
}

TEST(MarkerTest, NotImplicitFromValue)
{
	static_assert(!std::is_convertible_v<int, UserId>);
}

}  // namespace
