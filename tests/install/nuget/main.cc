// Uses the AutoUnit installed from NuGet, written the way the README shows.
#include <iostream>
#include <unordered_map>

#include "auto_unit/auto_unit.h"

AUTO_UNIT(UserId, int, Comparable | Hash);

struct Hp
{
	AUTO_UNIT_OF(Hp, int, Additive | Scalable | Comparable | Format)
	constexpr bool IsDead() const { return AsPrimitive() <= 0; }
};

int main()
{
	std::unordered_map<UserId, Hp> hps;
	hps[UserId(1)] = Hp(100);
	hps[UserId(1)] -= Hp(30) * 2;

	const Hp hp = hps[UserId(1)];
	std::cout << std::format("hp = {}", hp) << '\n';
	return hp == Hp(40) && !hp.IsDead() ? 0 : 1;
}
