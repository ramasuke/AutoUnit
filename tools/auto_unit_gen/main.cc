#include <iostream>
#include <string_view>

#include "auto_unit_gen/options.h"

int main(int argc, char** argv)
{
	for (int index = 1; index < argc; ++index)
	{
		if (std::string_view(argv[index]) == "--version")
		{
			std::cout << "auto_unit_gen " AUTO_UNIT_GEN_VERSION "\n";
			return 0;
		}
	}
	const auto options = auto_unit_gen::ParseArguments(argc, argv, std::cerr);
	if (!options)
	{
		return 2;
	}
	// TODO: ヘッダーを読んで AUTO_UNIT_OF を探し、<名前>.auto_unit.h を書く。
	std::cerr << "auto_unit_gen: generation is not implemented yet\n";
	return 1;
}
