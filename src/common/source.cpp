#include "source.h"

#include <cstddef>
#include <fstream>
#include <iterator>
#include <stdexcept>

SourceFile SourceFile::load(const std::string &path) {
  std::ifstream file(path, std::ios::binary);
  if (!file) {
    throw std::runtime_error("could not open '" + path + "'");
  }
  std::string text{std::istreambuf_iterator<char>(file),
                   std::istreambuf_iterator<char>()};
  return SourceFile{path, std::move(text)};
}

std::string_view SourceFile::line_at(const Location &loc) const {
  const std::string_view text = text_;
  const auto offset = std::min(static_cast<size_t>(loc.offset), text.size());

  const size_t before = text.rfind('\n', offset == 0 ? 0 : offset - 1);
  size_t begin = (before == std::string_view::npos) ? 0 : before + 1;
  if (offset == 0) {
    begin = 0;
  }
  size_t end = text.find('\n', begin);
  if (end == std::string_view::npos) {
    end = text.size();
  }
  if (end > begin && text[end - 1] == '\r') {
    --end;
  }
  return text.substr(begin, end - begin);
}
