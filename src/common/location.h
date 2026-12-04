#pragma once

#include <cstdint>
#include <format>
#include <string>

struct Location {
  int32_t line = 1;
  int32_t column = 1;
  int32_t offset = 0;
};

struct Span {
  Location begin;
  Location end;

  static constexpr Span merge(const Span &a, const Span &b) {
    return Span{
        a.begin.offset <= b.begin.offset ? a.begin : b.begin,
        a.end.offset >= b.end.offset ? a.end : b.end,
    };
  }

  [[nodiscard]] constexpr int32_t length() const {
    return end.offset - begin.offset;
  }
};

inline std::string to_string(const Location &loc) {
  return std::format("{}:{}", loc.line, loc.column);
}

inline std::string to_string(const Span &span) {
  return std::format("{}-{}", to_string(span.begin), to_string(span.end));
}
