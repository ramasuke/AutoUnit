# Visual Studio (NuGet) で使う

NuGet のパッケージ `AutoUnit` をインストールすると、vcxproj に `include` のパスが入ります。`#include "auto_unit/auto_unit.h"` がそのまま通ります。ヘッダーだけのライブラリなので、ほかに足されるものはありません。

プロジェクトの「C++ 言語標準」は C++20 以上にします。

## インストールする

1. プロジェクトを右クリックし、「NuGet パッケージの管理」を開きます。
2. パッケージ ソースが nuget.org になっていることを確かめ、`AutoUnit` を探して「インストール」を押します。
3. vcxproj の最後に `AutoUnit.targets` の `Import` が入ります。

## 自分でパッケージを作る

リポジトリからパッケージを作り、ローカルのフォルダを置き場にすることもできます。

```
cmake --preset package
cmake --build --preset package
```

`build/package/nuget/AutoUnit.<版>.nupkg` ができます。Visual Studio の「ツール > NuGet パッケージ マネージャー > パッケージ マネージャー設定 > パッケージ ソース」で `build/package/nuget` のフォルダを足すと、そこから入れられます。

## 使う

```cpp
#include "auto_unit/auto_unit.h"

AUTO_UNIT(UserId, int, Comparable | Hash);
AUTO_UNIT(Hp, int, Additive | Scalable | Comparable);
```

書き方は [README](../README.ja.md) を見てください。

## 気をつけること

- コマンドラインのビルドと CI では、先に復元を呼びます: `msbuild x.vcxproj -t:Restore -p:RestorePackagesConfig=true`
- ヘッダーは BOM 付きの UTF-8 です。`/utf-8` を付けていないプロジェクトでも、そのまま読めます。
