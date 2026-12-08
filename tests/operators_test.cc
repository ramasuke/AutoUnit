#include <algorithm>
#include <compare>
#include <concepts>
#include <set>
#include <string>

#include <gtest/gtest.h>

#include "auto_unit/auto_unit.h"

namespace
{

// < と + - * / だけを持つ、<=> の無い型。
struct Vec2
{
	float x = 0.0f;
	float y = 0.0f;

	[[maybe_unused]] friend constexpr bool operator==(const Vec2&,
	                                                  const Vec2&) = default;
	friend constexpr Vec2 operator+(const Vec2& a, const Vec2& b)
	{
		return {a.x + b.x, a.y + b.y};
	}
	friend constexpr Vec2 operator-(const Vec2& a, const Vec2& b)
	{
		return {a.x - b.x, a.y - b.y};
	}
	friend constexpr Vec2 operator*(const Vec2& a, float s)
	{
		return {a.x * s, a.y * s};
	}
	friend constexpr Vec2 operator/(const Vec2& a, float s)
	{
		return {a.x / s, a.y / s};
	}
};

// < だけを持つ型。
struct Rank
{
	int value = 0;

	[[maybe_unused]] friend constexpr bool operator==(const Rank&,
	                                                  const Rank&) = default;
	friend constexpr bool operator<(const Rank& a, const Rank& b)
	{
		return a.value < b.value;
	}
};

AUTO_UNIT(Plain, int);
AUTO_UNIT(Hp, int, Additive | Scalable | Comparable);
AUTO_UNIT(Meter, float, Additive | Scalable | Comparable);
AUTO_UNIT(Small, short, Additive | Scalable);
AUTO_UNIT(Index, int, Incrementable);
AUTO_UNIT(Text, std::string, Additive | Comparable);
AUTO_UNIT(Position, Vec2, Additive | Scalable);
AUTO_UNIT(Level, Rank, Comparable);

template <class A, class B = A>
concept CanAdd = requires(const A& a, const B& b) { a + b; };
template <class A, class B = A>
concept CanSubtract = requires(const A& a, const B& b) { a - b; };
template <class A, class B = A>
concept CanMultiply = requires(const A& a, const B& b) { a* b; };
template <class A, class B = A>
concept CanDivide = requires(const A& a, const B& b) { a / b; };
template <class T>
concept CanNegate = requires(const T& a) { -a; };
template <class T>
concept CanLess = requires(const T& a) { a < a; };
template <class T>
concept CanIncrement = requires(T& a) {
	++a;
	a++;
	--a;
	a--;
};

TEST(OperatorsTest, NothingWithoutOptions)
{
	static_assert(std::equality_comparable<Plain>);
	static_assert(!CanAdd<Plain>);
	static_assert(!CanSubtract<Plain>);
	static_assert(!CanNegate<Plain>);
	static_assert(!CanMultiply<Plain, int>);
	static_assert(!CanMultiply<int, Plain>);
	static_assert(!CanDivide<Plain, int>);
	static_assert(!CanDivide<Plain>);
	static_assert(!CanLess<Plain>);
	static_assert(!std::three_way_comparable<Plain>);
	static_assert(!CanIncrement<Plain>);
}

TEST(OperatorsTest, Additive)
{
	static_assert(Hp(30) + Hp(12) == Hp(42));
	static_assert(Hp(30) - Hp(12) == Hp(18));
	static_assert(-Hp(3) == Hp(-3));
	static_assert(+Hp(3) == Hp(3));
	static_assert(std::same_as<decltype(Hp(1) + Hp(2)), Hp>);

	Hp hp(10);
	hp += Hp(5);
	EXPECT_EQ(hp, Hp(15));
	hp -= Hp(20);
	EXPECT_EQ(hp, Hp(-5));

	// short + short は int になるが、型は Small のまま。
	static_assert(std::same_as<decltype(Small(1) + Small(2)), Small>);
	static_assert((Small(1) + Small(2)).AsPrimitive() == 3);
}

TEST(OperatorsTest, DoesNotMixUnits)
{
	static_assert(!CanAdd<Hp, Meter>);
	static_assert(!CanAdd<Hp, int>);
	static_assert(!CanAdd<int, Hp>);
	static_assert(!CanSubtract<Hp, int>);
	static_assert(!std::equality_comparable_with<Hp, int>);
}

TEST(OperatorsTest, Scalable)
{
	static_assert(Hp(10) * 3 == Hp(30));
	static_assert(3 * Hp(10) == Hp(30));
	static_assert(Hp(10) * 1.5f == Hp(15));
	static_assert(Hp(10) / 4 == Hp(2));
	static_assert(std::same_as<decltype(Hp(10) * 1.5), Hp>);

	// Unit / Unit は、単位の無い数になる。
	static_assert(std::same_as<decltype(Hp(10) / Hp(4)), int>);
	static_assert(Hp(10) / Hp(4) == 2);
	static_assert(std::same_as<decltype(Meter(1.0f) / Meter(4.0f)), float>);
	EXPECT_FLOAT_EQ(Meter(1.0f) / Meter(4.0f), 0.25f);

	// Unit * Unit と 数 / Unit は出さない。
	static_assert(!CanMultiply<Hp>);
	static_assert(!CanMultiply<Hp, Meter>);
	static_assert(!CanDivide<int, Hp>);
	static_assert(!CanDivide<Hp, Meter>);

	Hp hp(10);
	hp *= 3;
	EXPECT_EQ(hp, Hp(30));
	hp /= 4;
	EXPECT_EQ(hp, Hp(7));

	static_assert((Small(3) * 2).AsPrimitive() == 6);
}

TEST(OperatorsTest, Comparable)
{
	static_assert(Hp(1) < Hp(2));
	static_assert(Hp(2) <= Hp(2));
	static_assert(Hp(3) > Hp(2));
	static_assert(Hp(3) >= Hp(3));
	static_assert((Hp(1) <=> Hp(2)) == std::strong_ordering::less);
	static_assert(std::totally_ordered<Hp>);
	static_assert(std::three_way_comparable<Hp, std::strong_ordering>);
	static_assert(std::three_way_comparable<Meter, std::partial_ordering>);

	EXPECT_EQ(std::max(Hp(3), Hp(8)), Hp(8));
	EXPECT_EQ(std::clamp(Hp(120), Hp(0), Hp(100)), Hp(100));
	std::set<Hp> sorted{Hp(3), Hp(1), Hp(2)};
	EXPECT_EQ(*sorted.begin(), Hp(1));
}

TEST(OperatorsTest, ComparableFromLessOnly)
{
	static_assert(Level(Rank{1}) < Level(Rank{2}));
	static_assert(Level(Rank{2}) >= Level(Rank{2}));
	static_assert((Level(Rank{3}) <=> Level(Rank{2})) ==
	              std::weak_ordering::greater);
	static_assert(std::totally_ordered<Level>);
}

TEST(OperatorsTest, Incrementable)
{
	static_assert(CanIncrement<Index>);
	static_assert(!CanIncrement<Hp>);

	Index index(5);
	EXPECT_EQ(++index, Index(6));
	EXPECT_EQ(index++, Index(6));
	EXPECT_EQ(index, Index(7));
	EXPECT_EQ(--index, Index(6));
	EXPECT_EQ(index--, Index(6));
	EXPECT_EQ(index, Index(5));
}

TEST(OperatorsTest, StringValue)
{
	EXPECT_EQ(Text("ab") + Text("cd"), Text("abcd"));
	EXPECT_LT(Text("a"), Text("b"));
	Text text("x");
	text += Text("y");
	EXPECT_EQ(text, Text("xy"));

	// 中の型に無い演算は、出ない。
	static_assert(CanAdd<Text>);
	static_assert(!CanSubtract<Text>);
	static_assert(!CanNegate<Text>);
}

TEST(OperatorsTest, StructValue)
{
	constexpr Position a(Vec2{1.0f, 2.0f});
	constexpr Position b(Vec2{3.0f, 5.0f});
	static_assert(a + b == Position(Vec2{4.0f, 7.0f}));
	static_assert(b - a == Position(Vec2{2.0f, 3.0f}));
	static_assert(a * 2.0f == Position(Vec2{2.0f, 4.0f}));
	static_assert(b / 2.0f == Position(Vec2{1.5f, 2.5f}));

	static_assert(!CanNegate<Position>);
	static_assert(!CanMultiply<float, Position>);
	static_assert(!CanDivide<Position>);
	static_assert(!CanLess<Position>);
	EXPECT_EQ((a + b).AsPrimitive().x, 4.0f);
}

}  // namespace
