%top{
#include "token.h"
#include "location.h"
#include "diagnostic.h"
#include <string>

struct LexContext {
  Location tok_begin;
  Location cur;

  std::string str_buf;
  Location str_begin;

  Location comment_begin;

  TokenType tok_type = SpecialToken::Eof;
  std::string tok_text;
  Location tok_end;

  DiagnosticEngine* diags = nullptr;
};
}

%{
static void advance(LexContext& ctx, const char* text, int len) {
  for (int i = 0; i < len; ++i) {
    ++ctx.cur.offset;
    if (text[i] == '\n') {
      ++ctx.cur.line;
      ctx.cur.column = 1;
    } else {
      ++ctx.cur.column;
    }
  }
}

#define CTX (*yyextra)

#define YY_USER_ACTION              \
  CTX.tok_begin = CTX.cur;          \
  advance(CTX, yytext, yyleng);     \
  CTX.tok_end = CTX.cur;

#define EMIT(t)            \
  do {                     \
    CTX.tok_type = (t);    \
    return 1;              \
  } while (0)

#define EMIT_TEXT(t)       \
  do {                     \
    CTX.tok_text = yytext; \
    EMIT(t);               \
  } while (0)

#define REPORT(begin, end, msg) CTX.diags->error(Span{(begin), (end)}, (msg))

#define REPORT_HERE(msg) REPORT(CTX.tok_begin, CTX.cur, (msg))
%}

%option reentrant extra-type="LexContext*"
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
"return"                { EMIT(Keyword::Return); }
"struct"                { EMIT(Keyword::Struct); }
"extern"                { EMIT(Keyword::Extern); }
"import"                { EMIT(Keyword::Import); }
"package"               { EMIT(Keyword::Package); }
"true"                  { EMIT(Keyword::True); }
"false"                 { EMIT(Keyword::False); }

"int8"                  { EMIT(Type::Int8); }
"int16"                 { EMIT(Type::Int16); }
"int32"                 { EMIT(Type::Int32); }
"int64"                 { EMIT(Type::Int64); }
"float32"               { EMIT(Type::Float32); }
"float64"               { EMIT(Type::Float64); }
"string"                { EMIT(Type::String); }
"bool"                  { EMIT(Type::Bool); }

{DIGIT}+"."{DIGIT}+([eE][+-]?{DIGIT}+)?  { EMIT_TEXT(Literal::Float); }
{DIGIT}+[eE][+-]?{DIGIT}+                { EMIT_TEXT(Literal::Float); }
{DIGIT}+                                 { EMIT_TEXT(Literal::Int); }
{IDENT}                                  { EMIT_TEXT(SpecialToken::Identifier); }

\"                      { CTX.str_buf.clear(); CTX.str_begin = CTX.tok_begin; BEGIN(STRING); }
<STRING>\"              { BEGIN(INITIAL); CTX.tok_text = CTX.str_buf; CTX.tok_begin = CTX.str_begin; EMIT(Literal::String); }
<STRING>\\n             { CTX.str_buf += '\n'; }
<STRING>\\t             { CTX.str_buf += '\t'; }
<STRING>\\r             { CTX.str_buf += '\r'; }
<STRING>\\0             { CTX.str_buf += '\0'; }
<STRING>\\\\            { CTX.str_buf += '\\'; }
<STRING>\\\"            { CTX.str_buf += '"'; }
<STRING>\\.             { REPORT_HERE(std::string("unknown escape sequence '") + yytext + "'"); CTX.str_buf += yytext[1]; }
<STRING>\n              { REPORT(CTX.str_begin, CTX.tok_begin, "unterminated string literal"); BEGIN(INITIAL); CTX.tok_text = CTX.str_buf; CTX.tok_end = CTX.tok_begin; CTX.tok_begin = CTX.str_begin; EMIT(Literal::String); }
<STRING>[^\\\"\n]+      { CTX.str_buf += yytext; }
<STRING><<EOF>>         { REPORT(CTX.str_begin, CTX.cur, "unterminated string literal"); BEGIN(INITIAL); CTX.tok_text = CTX.str_buf; CTX.tok_begin = CTX.str_begin; CTX.tok_end = CTX.cur; EMIT(Literal::String); }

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

.                       { REPORT_HERE(std::string("unexpected character '") + yytext + "'"); }

<<EOF>>                 { CTX.tok_begin = CTX.tok_end = CTX.cur; EMIT(SpecialToken::Eof); }

%%

namespace {

void run(yyscan_t scanner, LexContext& ctx, const TokenCallback& on_token) {
  for (;;) {
    ctx.tok_text.clear();
    yylex(scanner);
    const Token token{ctx.tok_type, ctx.tok_text,
                      Span{ctx.tok_begin, ctx.tok_end}};

    const auto* special = std::get_if<SpecialToken>(&token.type);
    const bool last = special != nullptr && *special == SpecialToken::Eof;
    if (!on_token(token) || last) {
      return;
    }
  }
}

class Scanner {
 public:
  explicit Scanner(DiagnosticEngine& diags) {
    ctx_.diags = &diags;
    yylex_init_extra(&ctx_, &scanner_);
  }
  ~Scanner() { yylex_destroy(scanner_); }

  Scanner(const Scanner&) = delete;
  Scanner& operator=(const Scanner&) = delete;
  Scanner(Scanner&&) = delete;
  Scanner& operator=(Scanner&&) = delete;

  [[nodiscard]] yyscan_t get() const { return scanner_; }
  LexContext& context() { return ctx_; }

 private:
  LexContext ctx_;
  yyscan_t scanner_ = nullptr;
};

}  // namespace

void lex_file(FILE* input, DiagnosticEngine& diags,
              const TokenCallback& on_token) {
  Scanner scanner{diags};
  yyset_in(input, scanner.get());
  run(scanner.get(), scanner.context(), on_token);
}

void lex_string(std::string_view source, DiagnosticEngine& diags,
                const TokenCallback& on_token) {
  Scanner scanner{diags};
  yy_scan_bytes(source.data(), static_cast<int>(source.size()), scanner.get());
  run(scanner.get(), scanner.context(), on_token);
}
