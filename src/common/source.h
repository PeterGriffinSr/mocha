#pragma once

#include <string>
#include <string_view>
#include <utility>

#include "location.h"

class SourceFile {
public:
  SourceFile(std::string path, std::string text)
      : path_(std::move(path)), text_(std::move(text)) {}

  static SourceFile load(const std::string &path);

  [[nodiscard]] const std::string &path() const { return path_; }
  [[nodiscard]] std::string_view text() const { return text_; }

  [[nodiscard]] std::string_view line_at(const Location &loc) const;

private:
  std::string path_;
  std::string text_;
};
