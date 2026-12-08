# AutoUnit

[English](README.md)

値を 1 つだけ包む型 (`UserId`・`Hp`・`Meter` など) を、印を 1 行書くだけで作る C++20 のライブラリです。
C# の [Cysharp/UnitGenerator](https://github.com/Cysharp/UnitGenerator) にあたるものを、[AutoSerial](https://github.com/ramasuke/AutoSerial) と同じく「印 + 生成ツール」の形で作ります。

> 作り始めたところです。今は印 (`AUTO_UNIT_OF`) と生成ツールの入口だけがあります。

## 書き方 (予定)

```cpp
#include "auto_unit/marker.h"

struct UserId
{
	AUTO_UNIT_OF(UserId, int, AUTO_UNIT_COMPARABLE, AUTO_UNIT_HASH)
};

struct Hp
{
	AUTO_UNIT_OF(Hp, int, AUTO_UNIT_ARITHMETIC, AUTO_UNIT_COMPARABLE, AUTO_UNIT_MIN_MAX)
};
```

`auto_unit_gen` がヘッダーを読み、`<ヘッダー名>.auto_unit.h` に演算子・`std::hash`・`std::formatter` などを書きます。

| 印 | 作るもの |
|---|---|
| (なし) | `explicit` のコンストラクタ、`AsPrimitive()`、`==` |
| `AUTO_UNIT_ARITHMETIC` | `+ - * /` |
| `AUTO_UNIT_COMPARABLE` | `< <= > >=` |
| `AUTO_UNIT_VALUE_OPERATORS` | `++ --`・単項 `+ -` |
| `AUTO_UNIT_MIN_MAX` | `Min`・`Max` |
| `AUTO_UNIT_HASH` | `std::hash` |
| `AUTO_UNIT_FORMAT` | `std::formatter`・`operator<<` |
| `AUTO_UNIT_IMPLICIT` | 中の値の型からの暗黙の変換 |

## ビルド

```sh
cmake --preset debug
cmake --build --preset debug
ctest --test-dir build/debug --output-on-failure
```

## ライセンス

MIT
