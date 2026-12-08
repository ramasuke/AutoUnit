// SPDX-License-Identifier: MIT
#ifndef AUTO_UNIT_MARKER_H_
#define AUTO_UNIT_MARKER_H_

// 生成ツールが読む印。型の中に書く。
//   AUTO_UNIT_OF(Type, Value, Options...)
//     Type    この型の名前
//     Value   中に持つ値の型 (int・float・std::string など)
//     Options 生成する機能 (AUTO_UNIT_ARITHMETIC など、下の印)。無ければ値の出し入れと == だけ。
// コンパイラから見ると、値を 1 つ持つだけの型になる。演算子などは生成ツールが作る。
#define AUTO_UNIT_OF(Type, Value, ...) \
public:                                \
	using value_type = Value;          \
	constexpr Type() = default;        \
	constexpr explicit Type(Value value) : value_(value) {} \
	constexpr const Value& AsPrimitive() const noexcept { return value_; } \
                                       \
private:                               \
	Value value_{};                    \
                                       \
public:

// 生成する機能の印 (UnitGenerator の UnitGenerateOptions にあたる)。
#define AUTO_UNIT_ARITHMETIC       // + - * /
#define AUTO_UNIT_COMPARABLE       // < <= > >=
#define AUTO_UNIT_VALUE_OPERATORS  // ++ -- 単項 + -
#define AUTO_UNIT_MIN_MAX          // Min・Max
#define AUTO_UNIT_HASH             // std::hash
#define AUTO_UNIT_FORMAT           // std::formatter・operator<<
#define AUTO_UNIT_IMPLICIT         // 中の値の型からの暗黙の変換

#endif  // AUTO_UNIT_MARKER_H_
