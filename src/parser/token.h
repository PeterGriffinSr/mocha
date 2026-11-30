#pragma once

#include "location.h"
#include <cstdint>
#include <string>
#include <variant>
#include <vector>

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
  While,
  Return,
  Struct,
  Extern,
  True,
  False,
};

enum class Type : int8_t {
  Int = 0,
  Float,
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

std::vector<Token> lex(FILE *input);