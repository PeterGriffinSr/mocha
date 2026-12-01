#include "diagnostic.h"

#include <algorithm>
#include <print>
#include <string>
#include <utility>

void DiagnosticEngine::report(Severity severity, Span span,
                              std::string message) {
  if (severity == Severity::Error) {
    ++error_count_;
  }
  diagnostics_.push_back(Diagnostic{severity, std::move(message), span});
}

const char *severity_name(Severity severity) {
  switch (severity) {
  case Severity::Error:
    return "error";
  case Severity::Warning:
    return "warning";
  case Severity::Note:
    return "note";
  }
  return "?";
}

namespace {

void print_one(const Diagnostic &diag, const SourceFile &source, FILE *out) {
  const Location &begin = diag.span.begin;
  const std::string_view line = source.line_at(begin);
  const std::string line_number = std::to_string(begin.line);
  const std::string gutter(line_number.size(), ' ');

  std::println(out, "{}: {}", severity_name(diag.severity), diag.message);
  std::println(out, "{} --> {}:{}:{}", gutter, source.path(), begin.line,
               begin.column);
  std::println(out, "{} |", gutter);
  std::println(out, "{} | {}", line_number, line);

  const auto column = static_cast<size_t>(std::max(begin.column, 1) - 1);
  std::string padding;
  for (size_t i = 0; i < column && i < line.size(); ++i) {
    padding += (line[i] == '\t') ? '\t' : ' ';
  }
  const size_t available = line.size() > column ? line.size() - column : 0;
  const size_t width = std::max<size_t>(
      1, std::min(static_cast<size_t>(std::max(diag.span.length(), 0)),
                  available));

  std::println(out, "{} | {}{}", gutter, padding, std::string(width, '^'));
}

} // namespace

void DiagnosticEngine::print(const SourceFile &source, FILE *out) const {
  for (size_t i = 0; i < diagnostics_.size(); ++i) {
    if (i > 0) {
      std::println(out);
    }
    print_one(diagnostics_[i], source, out);
  }
}
