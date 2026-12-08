# AutoUnit

[English](README.md)

値を 1 つだけ包む型 (`UserId`・`Hp`・`Meter` など) を、1 行で作る C++20 のライブラリです。
C# の [Cysharp/UnitGenerator](https://github.com/Cysharp/UnitGenerator) にあたるものです。ヘッダーだけでできていて、生成ツールもビルドの手順も要りません。

```cpp
#include "auto_unit/auto_unit.h"

AUTO_UNIT(UserId, int, Comparable | Hash);
AUTO_UNIT(Hp, int, Additive | Scalable | Comparable);

void Damage(UserId target, Hp amount);

Damage(UserId(1), Hp(30));  // OK
Damage(Hp(30), UserId(1));  // コンパイルエラー: 引数の順が逆
Damage(1, 30);              // コンパイルエラー: int からは勝手に変換しない
Hp(10) + UserId(1);         // コンパイルエラー: 別の型とは混ざらない
```

## 入れる

| 使っているもの | やること |
|---|---|
| Visual Studio | NuGet のパッケージ `AutoUnit` を入れる ([docs/nuget.md](docs/nuget.md)) |
| CMake | 下の 5 行を足す |
| それ以外 | `include` を include のパスに足す |

```cmake
include(FetchContent)
FetchContent_Declare(AutoUnit
	GIT_REPOSITORY https://github.com/ramasuke/AutoUnit.git
	GIT_TAG v0.1.0)
FetchContent_MakeAvailable(AutoUnit)
target_link_libraries(game PRIVATE auto_unit::auto_unit)
```

## 書き方

```cpp
// 1 行で型ごと作る
AUTO_UNIT(UserId, int, Comparable | Hash);

// 関数や定数を足したいときは、型の中に書く
struct Hp
{
	AUTO_UNIT_OF(Hp, int, Additive | Scalable | Comparable)

	static constexpr int kMax = 100;
	constexpr bool IsDead() const { return AsPrimitive() <= 0; }
};
```

引数は、型の名前・中に持つ値の型・出す機能です。機能は `|` でつなぎます。省くと、値の出し入れと `==` だけの型になります。

| 機能 | 出すもの |
|---|---|
| (なし) | `explicit` のコンストラクタ、`AsPrimitive()`、`==` `!=` |
| `Additive` | `Unit + Unit`、`Unit - Unit`、`+=` `-=`、単項 `+` `-` |
| `Scalable` | `Unit * 数`、`数 * Unit`、`Unit / 数`、`*=` `/=`、`Unit / Unit` (単位の無い数になる) |
| `Comparable` | `<` `<=` `>` `>=` `<=>` |
| `Incrementable` | `++` `--` |
| `Hash` | `std::hash` (`std::unordered_map` のキーにできる) |
| `Format` | `operator<<`、`std::format` |
| `Implicit` | 中の値の型からの暗黙の変換 |

- `Unit * Unit` は出しません (`Hp * Hp` や、`Meter * Meter` が `Meter` になるのは意味が合わないため)。
- `Scalable` の「数」は、`int`・`float` などの算術型です。
- 最小・最大・範囲に収めるのは、`Comparable` を付ければ `std::min`・`std::max`・`std::clamp` がそのまま使えます。
- `std::format` は `auto_unit/format.h` にあります (`auto_unit/auto_unit.h` が一緒に読みます)。`<format>` を読みたくないヘッダーでは、`auto_unit/marker.h` だけを include します。

## 中に持つ値の型

`int` や `float` に限りません。`std::string` や自作の型も包めます。演算子は中の値の演算子をそのまま呼ぶので、中の型に無い演算は出ません。

```cpp
AUTO_UNIT(Name, std::string, Comparable | Hash);

struct Vec2 { float x, y; /* + - * / == を持つ */ };
AUTO_UNIT(Position, Vec2, Additive);
AUTO_UNIT(Velocity, Vec2, Additive | Scalable);
```

Unit が持つ値は 1 つだけです。複数の値を持たせたいときは、上の `Vec2` のように、複数の値を持つ型を 1 つ包みます。

## 決まりごと

- 関数や定数は足せますが、メンバ変数は足せません (コンパイルエラーになります)。
- 関数の中では使えません。名前空間か、型の中に書きます。
- カンマを含む型 (`std::pair<int, int>` など) は、`using` で別名にしてから渡します。
- 付けた機能に必要な演算が中の型に無いとき (`Comparable` なのに `<` が無いなど) は、コンパイルエラーになります。

## ビルド (このリポジトリのテスト)

```sh
cmake --preset debug
cmake --build --preset debug
ctest --test-dir build/debug --output-on-failure
```

## ライセンス

MIT
