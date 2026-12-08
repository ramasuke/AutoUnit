# AutoUnit

[日本語](README.ja.md)

A C++20 library that generates single-value wrapper types (`UserId`, `Hp`, `Meter`, ...) from a one-line marker.
It is the C++ counterpart of [Cysharp/UnitGenerator](https://github.com/Cysharp/UnitGenerator), built in the same "marker + generator" style as [AutoSerial](https://github.com/ramasuke/AutoSerial).

> Work in progress: only the marker (`AUTO_UNIT_OF`) and the generator's entry point exist so far.

```cpp
#include "auto_unit/marker.h"

struct Hp
{
	AUTO_UNIT_OF(Hp, int, AUTO_UNIT_ARITHMETIC, AUTO_UNIT_COMPARABLE)
};
```

## Build

```sh
cmake --preset debug
cmake --build --preset debug
ctest --test-dir build/debug --output-on-failure
```

## License

MIT
