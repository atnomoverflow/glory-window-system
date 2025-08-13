#pragma once
namespace GloryWindowSystem {
template <typename T> T GWSmax(T a, T b) { return a > b ? a : b; }
template <typename T> T GWSmin(T a, T b) { return a < b ? a : b; }
} // namespace GloryWindowSystem