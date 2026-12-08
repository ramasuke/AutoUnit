#include "auto_unit_gen/options.h"

#include <string_view>

namespace auto_unit_gen
{

std::optional<Options> ParseArguments(int argc, const char* const* argv, std::ostream& err)
{
	Options options;
	for (int index = 1; index < argc; ++index)
	{
		const std::string_view argument = argv[index];
		if (argument == "--output-dir")
		{
			if (index + 1 >= argc)
			{
				err << "auto_unit_gen: --output-dir needs a directory\n";
				return std::nullopt;
			}
			options.output_dir = argv[++index];
		}
		else if (argument.starts_with("--"))
		{
			err << "auto_unit_gen: unknown option " << argument << "\n";
			return std::nullopt;
		}
		else
		{
			options.inputs.emplace_back(argument);
		}
	}
	if (options.output_dir.empty())
	{
		err << "auto_unit_gen: --output-dir is required\n";
		return std::nullopt;
	}
	if (options.inputs.empty())
	{
		err << "auto_unit_gen: no input headers\n";
		return std::nullopt;
	}
	return options;
}

}  // namespace auto_unit_gen
