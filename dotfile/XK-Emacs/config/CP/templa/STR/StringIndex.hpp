#pragma once
#include "../base.hpp"
#include <stdexcept>

namespace xk::str {
/// @brief Virtual empty-string root, stored separately from zero-based real nodes.
/// 中文：虚拟空串根，独立存储，普通节点从 0 开始编号。
inline constexpr int ROOT = -1;
/// @brief Extra length-minus-one root used only by the palindromic tree.
/// 中文：仅回文树使用的长度为 -1 的辅助虚根。
inline constexpr int ODD_ROOT = -2;
/// @brief Missing node/link sentinel; never use it as an array index.
/// 中文：不存在的节点/链接标记，禁止用作数组下标。
inline constexpr int NONE = -3;
inline int lowercase_symbol(unsigned char c) {
    if(c<'a' || c>'z')throw invalid_argument("alphabet must be lowercase a..z");
    return c-'a';
}
inline void check_lowercase(const string& s) {for(unsigned char c:s)lowercase_symbol(c);}
} // namespace xk::str
