#pragma once

// Поиск InfVerif.exe из WDK, запуск и разбор его вывода в диагностические сообщения.

#include "infvalidator.h"

#include <stop_token>
#include <vector>

namespace inf {

// Путь к InfVerif.exe из последней установленной версии Windows Kits; пусто, если не найден
wstring findInfVerif();

// Режимы проверки InfVerif
struct InfVerifMode {
    wstring key;        // /w, /u, /h, /k или пусто
    wstring title;
};
const std::vector<InfVerifMode> &infVerifModes();

StringList infVerifArguments(const wstring &modeKey, const wstring &file);

struct InfVerifResult {
    bool started = false;
    bool valid = false;
    unsigned long exitCode = 0;
    wstring commandLine;
    wstring output;
    wstring error;               // ошибка запуска, тайм-аут или ненулевой код завершения
    std::vector<Diagnostic> diagnostics;
};

// Запустить InfVerif для файла и дождаться завершения
InfVerifResult runInfVerif(const wstring &tool, const wstring &modeKey, const wstring &file, unsigned long timeoutMs = 60000,
                            std::stop_token stop = {});

// Разбор вывода: строки вида "ERROR(1233) in путь, line 1: текст"
std::vector<Diagnostic> parseInfVerifOutput(const wstring &output, bool *valid = nullptr);

} // namespace inf
