%{
#include "token.h"
#include "location.h"

#include <string>
#include <vector>

static Location tok_begin;
static Location cur;
static std::string str_buf;
static Location str_begin;

static TokenType tok_type = SpecialToken::Eof;
static std::string tok_text;

static void advance(const char* text, int len) {
  for (int i = 0; i < len; ++i) {
    ++cur.offset;
    if (text[i] == '\n') {
      ++cur.line;
      cur.column = 1;
    } else {
      ++cur.column;
    }
  }
}

#define YY_USER_ACTION   \
  tok_begin = cur;       \
  advance(yytext, yyleng);

#define EMIT(t)        \
  do {                 \
    tok_type = (t);    \
    return 1;          \
  } while (0)

#define EMIT_TEXT(t)   \
  do {                 \
    tok_text = yytext; \
    EMIT(t);           \
  } while (0)

#define LEX_ERROR(msg)               \
  do {                               \
    tok_text = (msg);                \
    EMIT(SpecialToken::Error);       \
  } while (0)
%}

%option noyywrap nounput noinput never-interactive nounistd

%x STRING
%x BLOCK_COMMENT

DIGIT   [0-9]
ALPHA   [A-Za-z_]
IDENT   {ALPHA}({ALPHA}|{DIGIT})*

%%

[ \t\r\n]+              { /* skip whitespace */ }
"//"[^\n]*              { /* line comment */ }

"fn"                    { EMIT(Keyword::Fn); }
"let"                   { EMIT(Keyword::Let); }
"if"                    { EMIT(Keyword::If); }
"else"                  { EMIT(Keyword::Else); }
"while"                 { EMIT(Keyword::While); }
"return"                { EMIT(Keyword::Return); }
"struct"                { EMIT(Keyword::Struct); }
"extern"                { EMIT(Keyword::Extern); }
"true"                  { EMIT(Keyword::True); }
"false"                 { EMIT(Keyword::False); }

"int"                   { EMIT(Type::Int); }
"float"                 { EMIT(Type::Float); }
"str"                   { EMIT(Type::String); }
"bool"                  { EMIT(Type::Bool); }

{DIGIT}+"."{DIGIT}+([eE][+-]?{DIGIT}+)?  { EMIT_TEXT(Literal::Float); }
{DIGIT}+[eE][+-]?{DIGIT}+                { EMIT_TEXT(Literal::Float); }
{DIGIT}+                                 { EMIT_TEXT(Literal::Int); }
{IDENT}                                  { EMIT_TEXT(SpecialToken::Identifier); }

\"                      { str_buf.clear(); str_begin = tok_begin; BEGIN(STRING); }
<STRING>\"              { BEGIN(INITIAL); tok_text = str_buf; tok_begin = str_begin; EMIT(Literal::String); }
<STRING>\\n             { str_buf += '\n'; }
<STRING>\\t             { str_buf += '\t'; }
<STRING>\\r             { str_buf += '\r'; }
<STRING>\\0             { str_buf += '\0'; }
<STRING>\\\\            { str_buf += '\\'; }
<STRING>\\\"            { str_buf += '"'; }
<STRING>\\.             { BEGIN(INITIAL); LEX_ERROR(std::string("unknown escape sequence '") + yytext + "'"); }
<STRING>\n              { BEGIN(INITIAL); LEX_ERROR("newline in string literal"); }
<STRING>[^\\\"\n]+      { str_buf += yytext; }
<STRING><<EOF>>         { BEGIN(INITIAL); tok_begin = str_begin; LEX_ERROR("unterminated string literal"); }

"..."                   { EMIT(Punctuation::Ellipsis); }
"->"                    { EMIT(Punctuation::Arrow); }
"=="                    { EMIT(Operator::Equal); }
"!="                    { EMIT(Operator::NotEqual); }
"<="                    { EMIT(Operator::LessThanEqual); }
">="                    { EMIT(Operator::GreaterThanEqual); }
"&&"                    { EMIT(Operator::LogicalAnd); }
"||"                    { EMIT(Operator::LogicalOr); }

"("                     { EMIT(Punctuation::LeftParen); }
")"                     { EMIT(Punctuation::RightParen); }
"{"                     { EMIT(Punctuation::LeftBrace); }
"}"                     { EMIT(Punctuation::RightBrace); }
","                     { EMIT(Punctuation::Comma); }
";"                     { EMIT(Punctuation::Semicolon); }
":"                     { EMIT(Punctuation::Colon); }
"."                     { EMIT(Punctuation::Dot); }

"+"                     { EMIT(Operator::Plus); }
"-"                     { EMIT(Operator::Minus); }
"*"                     { EMIT(Operator::Star); }
"/"                     { EMIT(Operator::Slash); }
"%"                     { EMIT(Operator::Percent); }
"="                     { EMIT(Operator::Assign); }
"<"                     { EMIT(Operator::Less); }
">"                     { EMIT(Operator::Greater); }
"!"                     { EMIT(Operator::Not); }

.                       { LEX_ERROR(std::string("unexpected character '") + yytext + "'"); }

<<EOF>>                 { tok_begin = cur; EMIT(SpecialToken::Eof); }

%%

std::vector<Token> lex(FILE* input) {
  yyrestart(input);
  BEGIN(INITIAL);
  cur = Location{};

  std::vector<Token> tokens;
  for (;;) {
    tok_text.clear();
    yylex();
    tokens.push_back(Token{tok_type, tok_text, Span{tok_begin, cur}});

    const auto* special = std::get_if<SpecialToken>(&tok_type);
    if (special &&
        (*special == SpecialToken::Eof || *special == SpecialToken::Error)) {
      break;
    }
  }
  return tokens;
}

