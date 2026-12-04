#pragma once

#include "diagnostic.h"
#include "location.h"
#include <concepts>
#include <cstdint>
#include <format>
#include <generator>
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

enum class Precedence : int8_t {
  None = 0,
  Assignment,
  LogicalOr,
  LogicalAnd,
  Equality,
  Comparison,
  Additive,
  Multiplicative,
  Unary,
  Postfix,
};

constexpr Precedence precedence_of(Operator op) {
  switch (op) {
  case Operator::Assign:
    return Precedence::Assignment;
  case Operator::LogicalOr:
    return Precedence::LogicalOr;
  case Operator::LogicalAnd:
    return Precedence::LogicalAnd;
  case Operator::Equal:
  case Operator::NotEqual:
    return Precedence::Equality;
  case Operator::Less:
  case Operator::LessThanEqual:
  case Operator::Greater:
  case Operator::GreaterThanEqual:
    return Precedence::Comparison;
  case Operator::Plus:
  case Operator::Minus:
    return Precedence::Additive;
  case Operator::Star:
  case Operator::Slash:
  case Operator::Percent:
    return Precedence::Multiplicative;
  case Operator::Not:
    return Precedence::None;
  }
  return Precedence::None;
}

constexpr Precedence precedence_of(const TokenType &type) {
  if (const auto *op = std::get_if<Operator>(&type))
    return precedence_of(*op);

  if (const auto *p = std::get_if<Punctuation>(&type)) {
    if (*p == Punctuation::LeftParen || *p == Punctuation::Dot) {
      return Precedence::Postfix;
    }
  }
  return Precedence::None;
}

constexpr bool is_right_assoc(Precedence prec) {
  return prec == Precedence::Assignment;
}

constexpr std::string_view to_string(Literal lit) {
  switch (lit) {
  case Literal::Int:
    return "Int";
  case Literal::Float:
    return "Float";
  case Literal::String:
    return "String";
  }
  return "<unknown>";
}

constexpr std::string_view to_string(Keyword kw) {
  switch (kw) {
  case Keyword::Fn:
    return "fn";
  case Keyword::Let:
    return "let";
  case Keyword::If:
    return "if";
  case Keyword::Else:
    return "else";
  case Keyword::Return:
    return "return";
  case Keyword::Struct:
    return "struct";
  case Keyword::Extern:
    return "extern";
  case Keyword::True:
    return "true";
  case Keyword::False:
    return "false";
  }
  return "<unknown>";
}

constexpr std::string_view to_string(Type type) {
  switch (type) {
  case Type::Int8:
    return "i8";
  case Type::Int16:
    return "i16";
  case Type::Int32:
    return "i32";
  case Type::Int64:
    return "i64";
  case Type::Float32:
    return "f32";
  case Type::Float64:
    return "f64";
  case Type::String:
    return "string";
  case Type::Bool:
    return "bool";
  }
  return "<unknown>";
}

constexpr std::string_view to_string(Punctuation p) {
  switch (p) {
  case Punctuation::LeftParen:
    return "(";
  case Punctuation::RightParen:
    return ")";
  case Punctuation::LeftBrace:
    return "{";
  case Punctuation::RightBrace:
    return "}";
  case Punctuation::Comma:
    return ",";
  case Punctuation::Colon:
    return ":";
  case Punctuation::Semicolon:
    return ";";
  case Punctuation::Dot:
    return ".";
  case Punctuation::Ellipsis:
    return "...";
  case Punctuation::Arrow:
    return "->";
  }
  return "<unknown>";
}

constexpr std::string_view to_string(Operator op) {
  switch (op) {
  case Operator::Plus:
    return "+";
  case Operator::Minus:
    return "-";
  case Operator::Star:
    return "*";
  case Operator::Slash:
    return "/";
  case Operator::Percent:
    return "%";
  case Operator::Assign:
    return "=";
  case Operator::Equal:
    return "==";
  case Operator::NotEqual:
    return "!=";
  case Operator::Less:
    return "<";
  case Operator::LessThanEqual:
    return "<=";
  case Operator::Greater:
    return ">";
  case Operator::GreaterThanEqual:
    return ">=";
  case Operator::LogicalAnd:
    return "&&";
  case Operator::LogicalOr:
    return "||";
  case Operator::Not:
    return "!";
  }
  return "<unknown>";
}

constexpr std::string_view to_string(SpecialToken s) {
  switch (s) {
  case SpecialToken::Eof:
    return "Eof";
  case SpecialToken::Error:
    return "Error";
  case SpecialToken::Identifier:
    return "Identifier";
  }
  return "<unknown>";
}

[[nodiscard]] constexpr std::string_view to_string(const TokenType &type) {
  return std::visit([](auto kind) { return to_string(kind); }, type);
}

struct Token {
  TokenType type;
  std::string_view text;
  Span span;

  [[nodiscard]] constexpr Precedence precedence() const {
    return precedence_of(type);
  }
};

constexpr std::string_view category_of(Literal) { return "Literal"; }
constexpr std::string_view category_of(Keyword) { return "Keyword"; }
constexpr std::string_view category_of(Type) { return "Type"; }
constexpr std::string_view category_of(Punctuation) { return "Punctuation"; }
constexpr std::string_view category_of(Operator) { return "Operator"; }
constexpr std::string_view category_of(SpecialToken) { return "Special"; }

[[nodiscard]] inline std::string to_string(const Token &token) {
  std::string_view category =
      std::visit([](auto kind) { return category_of(kind); }, token.type);

  return std::format("{} {}({}) '{}'", to_string(token.span), category,
                     to_string(token.type), token.text);
}

std::generator<Token> lex_string(std::string_view source,
                                 DiagnosticEngine &diags);

template <std::same_as<std::string> S>
std::generator<Token> lex_string(S &&, DiagnosticEngine &) = delete;
