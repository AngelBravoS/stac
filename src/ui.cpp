/***************************************************************************
 *   Copyright (C) 2018 by Ángel Bravo Sáenz                               *
 *   angelbravosaenz@gmail.com                                             *
 *                                                                         *
 *   This file is part of Stac.                                            *
 *                                                                         *
 *   Stac is free software; you can redistribute it and/or modify          *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; version 2 of the License.               *
 ***************************************************************************/
 
#include "ui.hpp"
#include <iomanip>
#include <iostream>

namespace ui {

static std::string repetir(const std::string &s, unsigned int n) {
  std::string resultado;
  for (unsigned int i = 0; i < n; ++i) {
    resultado += s;
  }
  return resultado;
}

// ── Títulos y estructura ────────────────────────────────────────────────────

void printTitle(const std::string &text) {
  std::string line = repetir("═", static_cast<unsigned int>(text.size()) + 8);
  std::cout << "\n"
            << BOLD << BLUE << "╔" << line << "╗\n"
            << "║    " << text << "    ║\n"
            << "╚" << line << "╝" << RESET << "\n\n";
}

void printSubtitle(const std::string &text) {
  std::cout << "\n" << BOLD << CYAN << text << RESET << "\n";
  std::cout << DIM << repetir("─", static_cast<unsigned int>(text.size()))
            << RESET << "\n";
}

void printSeparator() {
  std::cout << DIM << "────────────────────────────────────────────────"
            << RESET << "\n";
}

void printBoxed(const std::string &text) {
  unsigned int width = static_cast<unsigned int>(text.size()) + 4;
  std::string line = repetir("─", width);
  std::cout << "┌" << line << "┐\n"
            << "│  " << text << "  │\n"
            << "└" << line << "┘\n";
}

void printBoxed(const std::vector<std::string> &lines) {
  unsigned int maxLen = 0;
  for (const auto &l : lines) {
    if (l.size() > maxLen) {
      maxLen = static_cast<unsigned int>(l.size());
    }
  }
  std::string line = repetir("─", maxLen + 4);
  std::cout << "┌" << line << "┐\n";
  for (const auto &l : lines) {
    unsigned int padding = maxLen - static_cast<unsigned int>(l.size());
    std::cout << "│  " << l << std::string(padding, ' ') << "  │\n";
  }
  std::cout << "└" << line << "┘\n";
}

// ── Mensajes de estado ──────────────────────────────────────────────────────

void printError(const std::string &text) {
  std::cout << BOLD << RED << "✗ Error: " << RESET << RED << text << RESET
            << "\n";
}

void printWarning(const std::string &text) {
  std::cout << BOLD << YELLOW << "⚠ Aviso: " << RESET << YELLOW << text << RESET
            << "\n";
}

void printSuccess(const std::string &text) {
  std::cout << BOLD << GREEN << "✓ " << RESET << GREEN << text << RESET << "\n";
}

void printInfo(const std::string &text) {
  std::cout << DIM << "ℹ " << text << RESET << "\n";
}

// ── Resultados tabulados ────────────────────────────────────────────────────

void printRow(const std::string &label, double value, int widthLabel,
              int widthValue) {
  std::ios_base::fmtflags flags = std::cout.flags();
  std::streamsize precision = std::cout.precision();

  std::cout << std::left << std::setw(widthLabel) << label << std::right
            << std::setw(widthValue) << std::fixed << std::setprecision(6)
            << value << "\n";

  std::cout.flags(flags);
  std::cout.precision(precision);
}

void printRow(const std::string &label, int value, int widthLabel,
              int widthValue) {
  std::cout << std::left << std::setw(widthLabel) << label << std::right
            << std::setw(widthValue) << value << "\n";
}

void printRow(const std::string &label, const std::string &value,
              int widthLabel, int widthValue) {
  std::cout << std::left << std::setw(widthLabel) << label << std::right
            << std::setw(widthValue) << value << "\n";
}

void printTable(const std::vector<std::pair<std::string, double>> &rows) {
  printSeparator();
  for (const auto &row : rows) {
    printRow(row.first, row.second);
  }
  printSeparator();
}

// ── Entrada ─────────────────────────────────────────────────────────────────

void printPrompt() { std::cout << BOLD << CYAN << "> " << RESET; }

} // namespace ui
