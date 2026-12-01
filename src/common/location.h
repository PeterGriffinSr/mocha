#pragma once

#include <cstdint>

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
