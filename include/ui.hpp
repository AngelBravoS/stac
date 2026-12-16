#pragma once

#include <string>
#include <vector>
#include <utility>

namespace ui {

  // ── Colores y estilos ANSI ──────────────────────────────────────────────────
  constexpr const char* RESET  = "\033[0m";
  constexpr const char* BOLD   = "\033[1m";
  constexpr const char* DIM    = "\033[2m";
  constexpr const char* RED    = "\033[31m";
  constexpr const char* GREEN  = "\033[32m";
  constexpr const char* YELLOW = "\033[33m";
  constexpr const char* BLUE   = "\033[34m";
  constexpr const char* CYAN   = "\033[36m";

  // ── Títulos y estructura ────────────────────────────────────────────────────
  void printTitle(const std::string& text);
  void printSubtitle(const std::string& text);
  void printSeparator();
  void printBoxed(const std::string& text);
  void printBoxed(const std::vector<std::string>& lines);

  // ── Mensajes de estado ──────────────────────────────────────────────────────
  void printError(const std::string& text);
  void printWarning(const std::string& text);
  void printSuccess(const std::string& text);
  void printInfo(const std::string& text);

  // ── Resultados tabulados ────────────────────────────────────────────────────
  void printRow(const std::string& label, double value,
                int widthLabel = 32, int widthValue = 14);
  void printRow(const std::string& label, int value,
                int widthLabel = 32, int widthValue = 14);
  void printRow(const std::string& label, const std::string& value,
                int widthLabel = 32, int widthValue = 14);
  void printTable(const std::vector<std::pair<std::string, double>>& rows);

  // ── Entrada ─────────────────────────────────────────────────────────────────
  void printPrompt();

} // namespace ui
