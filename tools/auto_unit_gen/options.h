#ifndef AUTO_UNIT_GEN_OPTIONS_H_
#define AUTO_UNIT_GEN_OPTIONS_H_

#include <filesystem>
#include <optional>
#include <ostream>
#include <vector>

namespace auto_unit_gen
{

// コマンドラインで受け取るもの。
struct Options
{
	std::filesystem::path output_dir;
	std::vector<std::filesystem::path> inputs;
};

// 引数を読む。間違っていれば err に書いて nullopt を返す。
std::optional<Options> ParseArguments(int argc, const char* const* argv, std::ostream& err);

}  // namespace auto_unit_gen

#endif  // AUTO_UNIT_GEN_OPTIONS_H_
