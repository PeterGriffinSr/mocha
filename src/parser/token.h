#pragma once

#include "diagnostic.h"
#include "location.h"
#include <cstdint>
#include <functional>
#include <string>
#include <string_view>
#include <variant>

enum class Literal : int8_t {
  Int = 0,
  Float,
  String,
};

enum class Keyword : int8_t {
  Fn = 0,
  Let,
  If,
  Else,
  Return,
  Struct,
  Extern,
  Import,
  Package,
  True,
  False,
};

enum class Type : int8_t {
  Int8 = 0,
  Int16,
  Int32,
  Int64,
  Float32,
  Float64,
  String,
  Bool,
};

enum class Punctuation : int8_t {
  LeftParen = 0,
  RightParen,
  LeftBrace,
  RightBrace,
  Comma,
  Colon,
  Semicolon,
  Dot,
  Ellipsis,
  Arrow,
};

enum class Operator : int8_t {
  Plus = 0,
  Minus,
  Star,
  Slash,
  Percent,
  Assign,
  Equal,
  NotEqual,
  Less,
  LessThanEqual,
  Greater,
  GreaterThanEqual,
  LogicalAnd,
  LogicalOr,
  Not,
};

enum class SpecialToken : int8_t { Eof = 0, Error, Identifier };

using TokenType =
    std::variant<Literal, Keyword, Type, Punctuation, Operator, SpecialToken>;

struct Token {
  TokenType type;
  std::string text;
  Span span;
};

using TokenCallback = std::function<bool(const Token &)>;

void lex_file(FILE *input, DiagnosticEngine &diags,
              const TokenCallback &on_token);
void lex_string(std::string_view source, DiagnosticEngine &diags,
                const TokenCallback &on_token);
