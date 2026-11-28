#include "TextProcessor.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {
bool isEnglishLetter(char character) {
    return (character >= 'A' && character <= 'Z') ||
           (character >= 'a' && character <= 'z');
}

char upperFirstVowel(char character) {
    switch (character) {
        case 'a':
            return 'A';
        case 'e':
            return 'E';
        case 'i':
            return 'I';
        case 'o':
            return 'O';
        case 'u':
            return 'U';
        default:
            return character;
    }
}
}

void processTextFile(const std::filesystem::path& path, std::ostream& out) {
    std::ifstream file(path, std::ios::binary);
    if (!file) {
        throw std::runtime_error("Не удалось открыть текстовый файл.");
    }

    // Не выводим частичный результат при ошибке чтения файла.
    std::ostringstream contents;
    char sourceCharacter;
    while (file.get(sourceCharacter)) {
        contents.put(sourceCharacter);
    }
    if (!file.eof() || file.bad() || !contents) {
        throw std::runtime_error("Ошибка чтения текстового файла.");
    }
    const std::string text = contents.str();
    std::istringstream input(text);

    bool beginning = true;
    char character;
    while (input.get(character)) {
        if (isEnglishLetter(character)) {
            out.put(beginning ? upperFirstVowel(character) : character);
            beginning = false;
        } else {
            out.put(character);
            // Апостроф между буквами считается частью английского слова.
            const int next = input.peek();
            const bool internalApostrophe =
                character == '\'' && !beginning &&
                next != std::char_traits<char>::eof() &&
                isEnglishLetter(static_cast<char>(next));
            if (!internalApostrophe) {
                beginning = true;
            }
        }
    }
    if (!out) {
        throw std::runtime_error("Ошибка вывода преобразованного текста.");
    }
}
