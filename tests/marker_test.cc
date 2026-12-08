#include <string>
#include <type_traits>
#include <unordered_set>
#include <utility>

#include <gtest/gtest.h>

#include "auto_unit/auto_unit.h"

namespace
{

AUTO_UNIT(UserId, int, Comparable | Hash);
AUTO_UNIT(Plain, int);
AUTO_UNIT(Name, std::string, Hash);
AUTO_UNIT(Score, int, Implicit | Additive);

struct Hp
{
	AUTO_UNIT_OF(Hp, int, Additive | Comparable)

	static constexpr int kMax = 100;
	constexpr bool IsDead() const { return AsPrimitive() <= 0; }
};

template <class T>
concept Hashable = requires(const T& value) { std::hash<T>{}(value); };

TEST(MarkerTest, HoldsValue)
{
	constexpr UserId id(42);
	static_assert(std::is_same_v<UserId::value_type, int>);
	static_assert(id.AsPrimitive() == 42);
	EXPECT_EQ(id.AsPrimitive(), 42);
	EXPECT_EQ(UserId().AsPrimitive(), 0);
}

TEST(MarkerTest, IsAsSmallAsTheValue)
{
	static_assert(sizeof(UserId) == sizeof(int));
	static_assert(sizeof(Name) == sizeof(std::string));
	static_assert(std::is_trivially_copyable_v<UserId>);
}

TEST(MarkerTest, Concept)
{
	static_assert(auto_unit::Unit<UserId>);
	static_assert(auto_unit::Unit<Plain>);
	static_assert(!auto_unit::Unit<int>);
	static_assert(Plain::kAutoUnitOptions == auto_unit::Option::None);
	static_assert(UserId::kAutoUnitOptions ==
	              (auto_unit::Option::Comparable | auto_unit::Option::Hash));
}

TEST(MarkerTest, NotImplicitFromValue)
{
	static_assert(!std::is_convertible_v<int, UserId>);
	static_assert(std::is_constructible_v<UserId, int>);
	// 別の Unit とは混ざらない。
	static_assert(!std::is_constructible_v<UserId, Plain>);
	static_assert(!std::is_convertible_v<UserId, int>);
}

TEST(MarkerTest, Implicit)
{
	static_assert(std::is_convertible_v<int, Score>);
	Score score = 10;
	score = score + 5;
	EXPECT_EQ(score.AsPrimitive(), 15);
	EXPECT_EQ((1 + score).AsPrimitive(), 16);
	EXPECT_TRUE(score == 15);
}

TEST(MarkerTest, Equality)
{
	static_assert(Plain(1) == Plain(1));
	static_assert(Plain(1) != Plain(2));
	EXPECT_EQ(Name("a"), Name("a"));
	EXPECT_NE(Name("a"), Name("b"));
}

TEST(MarkerTest, MovesTheValueIn)
{
	std::string text(100, 'x');
	const char* data = text.data();
	Name name(std::move(text));
	EXPECT_EQ(name.AsPrimitive().data(), data);
}

TEST(MarkerTest, OwnMembers)
{
	static_assert(Hp(0).IsDead());
	static_assert(!Hp(Hp::kMax).IsDead());
	EXPECT_EQ((Hp(30) + Hp(12)).AsPrimitive(), 42);
}

TEST(MarkerTest, Hash)
{
	static_assert(Hashable<UserId>);
	static_assert(Hashable<Name>);
	static_assert(!Hashable<Plain>);
	static_assert(!Hashable<Hp>);

	EXPECT_EQ(std::hash<UserId>{}(UserId(7)), std::hash<int>{}(7));
	std::unordered_set<Name> names{Name("a"), Name("b"), Name("a")};
	EXPECT_EQ(names.size(), 2u);
	EXPECT_TRUE(names.contains(Name("b")));
}

}  // namespace
