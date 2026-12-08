#include <concepts>
#include <format>
#include <sstream>
#include <string>

#include <gtest/gtest.h>

#include "auto_unit/auto_unit.h"

namespace
{

AUTO_UNIT(Hp, int, Format);
AUTO_UNIT(Meter, double, Format);
AUTO_UNIT(Name, std::string, Format);
AUTO_UNIT(Plain, int);

// std::formattable は C++23 なので、formatter が作れるかで見る。
template <class T>
concept Formattable = std::default_initializable<std::formatter<T, char>>;

template <class T>
concept Streamable =
    requires(std::ostream& os, const T& value) { os << value; };

TEST(FormatTest, Stream)
{
	static_assert(Streamable<Hp>);
	static_assert(!Streamable<Plain>);

	std::ostringstream os;
	os << Hp(42) << ' ' << Name("slime");
	EXPECT_EQ(os.str(), "42 slime");

	std::wostringstream wide;
	wide << Hp(7);
	EXPECT_EQ(wide.str(), L"7");
}

TEST(FormatTest, Format)
{
	static_assert(Formattable<Hp>);
	static_assert(!Formattable<Plain>);

	EXPECT_EQ(std::format("{}", Hp(42)), "42");
	EXPECT_EQ(std::format("{:>5}", Hp(42)), "   42");
	EXPECT_EQ(std::format("{:.2f}", Meter(1.5)), "1.50");
	EXPECT_EQ(std::format("[{}]", Name("slime")), "[slime]");
	EXPECT_EQ(std::format(L"{}", Hp(42)), L"42");
}

}  // namespace
