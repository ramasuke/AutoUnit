# AutoUnit

[日本語](README.ja.md)

A C++20 library that makes single-value wrapper types (`UserId`, `Hp`, `Meter`, ...) in one line.
It is the C++ counterpart of [Cysharp/UnitGenerator](https://github.com/Cysharp/UnitGenerator). It is header-only: there is no generator and no build step.

```cpp
#include "auto_unit/auto_unit.h"

AUTO_UNIT(UserId, int, Comparable | Hash);
AUTO_UNIT(Hp, int, Additive | Scalable | Comparable);

void Damage(UserId target, Hp amount);

Damage(UserId(1), Hp(30));  // OK
Damage(Hp(30), UserId(1));  // error: the arguments are swapped
Damage(1, 30);              // error: no implicit conversion from int
Hp(10) + UserId(1);         // error: different units do not mix
```

## Install

| You use | Do this |
|---|---|
| Visual Studio | Install the NuGet package `AutoUnit` ([docs/nuget.md](docs/nuget.md), Japanese) |
| CMake | Add the five lines below |
| Anything else | Add `include` to your include path |

```cmake
include(FetchContent)
FetchContent_Declare(AutoUnit
	GIT_REPOSITORY https://github.com/ramasuke/AutoUnit.git
	GIT_TAG v0.1.0)
FetchContent_MakeAvailable(AutoUnit)
target_link_libraries(game PRIVATE auto_unit::auto_unit)
```

## Usage

```cpp
// One line makes the whole type.
AUTO_UNIT(UserId, int, Comparable | Hash);

// To add functions or constants, write the marker inside your own type.
struct Hp
{
	AUTO_UNIT_OF(Hp, int, Additive | Scalable | Comparable)

	static constexpr int kMax = 100;
	constexpr bool IsDead() const { return AsPrimitive() <= 0; }
};
```

The arguments are the type name, the type of the value it holds, and the features to enable, joined with `|`. With no features you get a type that only stores the value and compares with `==`.

| Feature | What you get |
|---|---|
| (none) | `explicit` constructor, `AsPrimitive()`, `==` `!=` |
| `Additive` | `Unit + Unit`, `Unit - Unit`, `+=` `-=`, unary `+` `-` |
| `Scalable` | `Unit * number`, `number * Unit`, `Unit / number`, `*=` `/=`, `Unit / Unit` (a plain number) |
| `Comparable` | `<` `<=` `>` `>=` `<=>` |
| `Incrementable` | `++` `--` |
| `Hash` | `std::hash` (usable as a `std::unordered_map` key) |
| `Format` | `operator<<`, `std::format` |
| `Implicit` | implicit conversion from the value type |

- There is no `Unit * Unit` (`Hp * Hp`, or `Meter * Meter` giving a `Meter`, would be wrong).
- A "number" for `Scalable` is an arithmetic type such as `int` or `float`.
- For min, max and clamp, add `Comparable` and use `std::min`, `std::max` and `std::clamp`.
- `std::format` support lives in `auto_unit/format.h`, which `auto_unit/auto_unit.h` includes. In headers where you do not want `<format>`, include only `auto_unit/marker.h`.

## Value types

The value is not limited to `int` or `float`. `std::string` and your own types work too. Each operator calls the same operator of the value, so an operator the value type lacks is simply not there.

```cpp
AUTO_UNIT(Name, std::string, Comparable | Hash);

struct Vec2 { float x, y; /* has + - * / == */ };
AUTO_UNIT(Position, Vec2, Additive);
AUTO_UNIT(Velocity, Vec2, Additive | Scalable);
```

A unit holds exactly one value. When you need several, wrap one type that holds them, like `Vec2` above.

## Rules

- You can add functions and constants, but not data members (it is a compile error).
- The markers do not work inside a function. Write them in a namespace or inside a type.
- For a type with a comma (`std::pair<int, int>`), make an alias with `using` first.
- If the value type lacks what a feature needs (`Comparable` without `<`, for example), it is a compile error.

## Build (the tests of this repository)

```sh
cmake --preset debug
cmake --build --preset debug
ctest --test-dir build/debug --output-on-failure
```

## License

MIT
