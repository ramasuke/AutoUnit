#include <sstream>

#include <gtest/gtest.h>

#include "auto_unit_gen/options.h"

namespace
{

TEST(OptionsTest, ReadsOutputDirAndInputs)
{
	const char* argv[] = {"auto_unit_gen", "--output-dir", "out", "a.h", "b.h"};
	std::ostringstream err;
	const auto options = auto_unit_gen::ParseArguments(5, argv, err);
	ASSERT_TRUE(options);
	EXPECT_EQ(options->output_dir, "out");
	ASSERT_EQ(options->inputs.size(), 2u);
}

TEST(OptionsTest, NeedsOutputDir)
{
	const char* argv[] = {"auto_unit_gen", "a.h"};
	std::ostringstream err;
	EXPECT_FALSE(auto_unit_gen::ParseArguments(2, argv, err));
	EXPECT_NE(err.str().find("--output-dir"), std::string::npos);
}

}  // namespace
