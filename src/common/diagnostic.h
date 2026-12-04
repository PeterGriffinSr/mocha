#pragma once

#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

#include "location.h"
#include "source.h"

enum class Severity : int8_t {
  Error = 0,
  Warning,
  Note,
};

struct Diagnostic {
  Severity severity;
  std::string message;
  Span span;
};

class DiagnosticEngine {
public:
  void report(Severity severity, Span span, std::string message);

  void error(Span span, std::string message) {
    report(Severity::Error, span, std::move(message));
  }
  void warning(Span span, std::string message) {
    report(Severity::Warning, span, std::move(message));
  }
  void note(Span span, std::string message) {
    report(Severity::Note, span, std::move(message));
  }

  [[nodiscard]] bool has_errors() const { return error_count_ > 0; }
  [[nodiscard]] int32_t error_count() const { return error_count_; }
  [[nodiscard]] const std::vector<Diagnostic> &diagnostics() const {
    return diagnostics_;
  }

  void print(const SourceFile &source, FILE *out = stderr) const;

private:
  std::vector<Diagnostic> diagnostics_;
  int32_t error_count_ = 0;
};

std::string_view to_string(Severity severity);
