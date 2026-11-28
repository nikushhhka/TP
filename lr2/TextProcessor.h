#pragma once

#include <filesystem>
#include <iosfwd>

// Считывает английский текст и выводит его с преобразованными начальными гласными.
void processTextFile(const std::filesystem::path& path, std::ostream& out);
