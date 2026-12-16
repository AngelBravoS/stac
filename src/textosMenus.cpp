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

#include "textosMenus.hpp"
#include "ui.hpp"
#include <iostream>

void introduccion() { ui::printTitle("STAC v0.90.6"); }

void ayuda() {
  ui::printTitle("Ayuda");

  ui::printSubtitle("Analisis estadistico de una variable");
  std::cout
      << "  Resumenes descriptivos:\n"
      << "    Medidas de posicion central, dispersion, kurtosis, asimetria\n"
      << "  Inferencia:\n"
      << "    Contrastes en poblaciones normales\n"
      << "      Relativo a la media\n"
      << "      Relativo a la varianza\n"
      << "    Test de la Chi-Cuadrado\n"
      << "    Test de la t de Student\n";

  ui::printSubtitle("Analisis estadistico de dos variables");
  std::cout << "  Rectas de regresion\n"
            << "  Independencia\n";

  ui::printSubtitle("Analisis estadistico de n-variables");
  std::cout << "  Analisis multivariante\n"
            << "  Procesos estocasticos\n";

  ui::printSubtitle("Algebra lineal");
  std::cout << "  De una matriz:\n"
            << "    Traza, Determinante, Traspuesta, Adjunta, Inversa\n"
            << "    Gauss, Gauss-Jordan\n"
            << "    Descomposicion LU (Doolittle y Crout), Cholesky\n"
            << "  De dos matrices:\n"
            << "    Suma, Multiplicacion, Kronecker\n";

  ui::printSubtitle("Muestreo");
  std::cout << "  MAS, CRI, SRD, CRD\n"
            << "  Estratificado\n"
            << "  Conglomerados (1 etapa y bietapico)\n"
            << "  Sistematico\n";

  ui::printSubtitle("Analisis sin datos");
  std::cout << "  Combinatoria\n"
            << "  Distribuciones discretas de probabilidad\n"
            << "  Generadores congruenciales\n"
            << "  Modelos de colas exponenciales\n";
}

void ayudaTipoMuestreo() {
  ui::printBoxed(
      {"Codigos de tipo de muestreo:", "",
       "  MAS   Muestreo aleatorio simple (sin reemplazo, prob. iguales)",
       "  CRI   Con reemplazo, probabilidades iguales",
       "  SRD   Sin reemplazo, probabilidades desiguales",
       "  CRD   Con reemplazo, probabilidades desiguales",
       "  EST   Estratificado", "  C1I   Conglomerados 1 etapa, prob. iguales",
       "  C1D   Conglomerados 1 etapa, prob. desiguales",
       "  C2II  Conglomerados bietapico, prob. iguales/iguales",
       "  C2ID  Conglomerados bietapico, prob. iguales/desiguales",
       "  C2DI  Conglomerados bietapico, prob. desiguales/iguales",
       "  C2DD  Conglomerados bietapico, prob. desiguales/desiguales",
       "  SIS   Sistematico"});
}

void listadOpcionesPrincipales() {
  ui::printTitle("Menú principal");
  std::cout << "  '1' Estadística descriptiva\n"
            << "  '2' Álgebra matricial\n"
            << "  '3' Inferencia\n"
            << "  '4' Muestreo\n"
            << "  '5' Demografía\n"
            << "  '7' Análisis sin datos\n"
            << "  '8' Ayuda\n"
            << "  '0' Salir\n";
  ui::printPrompt();
}

void listadOpcionesEstadistica() {
  ui::printTitle("Estadística descriptiva");
  std::cout << "  '1' Análisis de una variable\n"
            << "  '2' Análisis de dos variables\n"
            << "  '3' Análisis de n-variables\n"
            << "  '0' Volver al menú principal\n";
  ui::printPrompt();
}

void listadOpcionesAlgebra() {
  ui::printTitle("Álgebra matricial");
  std::cout << "  '1' Operaciones con una matriz\n"
            << "  '2' Operaciones con dos matrices\n"
            << "  '3' Métodos numéricos\n"
            << "  '0' Volver al menú principal\n";
  ui::printPrompt();
}

void listadOpciones2Variables() {
  ui::printSubtitle("Analisis de dos variables");
  std::cout << "  '1' Medidas estadisticas basicas\n"
            << "  '2' Tablas de contingencia bidimensionales\n"
            << "  '0' Volver al menu principal\n";
  ui::printPrompt();
}

void listadOpciones1Matriz() {
  ui::printSubtitle("Calculos de una matriz");
  std::cout << "  '1'  Traza\n"
            << "  '2'  Determinante\n"
            << "  '3'  Traspuesta\n"
            << "  '4'  Adjunta\n"
            << "  '5'  Inversa\n"
            << "  '6'  Gauss\n"
            << "  '7'  Gauss-Jordan\n"
            << "  '8'  Valores y vectores propios\n"
            << "  '9'  Descomposicion LU (Doolittle y Crout)\n"
            << "  '10' Descomposicion Cholesky\n"
            << "  '0'  Volver al menu anterior\n";
  ui::printPrompt();
}

void listadOpciones2Matrices() {
  ui::printSubtitle("Calculos de dos matrices");
  std::cout << "  '1' Suma\n"
            << "  '2' Multiplicacion\n"
            << "  '3' Kronecker\n"
            << "  '0' Volver al menu anterior\n";
  ui::printPrompt();
}

void listadoMenuSinDatos() {
  ui::printSubtitle("Analisis sin datos");
  std::cout << "  '1' Combinatoria\n"
            << "  '2' Simulacion\n"
            << "  '3' Colas exponenciales\n"
            << "  '4' Distribuciones de probabilidad discretas\n"
            << "  '0' Volver al menu principal\n";
  ui::printPrompt();
}

void listadOpcionesColasExponencial() {
  ui::printSubtitle("Modelos de colas exponenciales");
  std::cout << "  '1' M/M/1\n"
            << "  '2' M/M/1/K\n"
            << "  '3' M/M/C\n"
            << "  '4' M/M/Inf\n"
            << "  '5' M/G/I\n"
            << "  '0' Menu anterior\n";
  ui::printPrompt();
}

void listadOpcionesSimula() {
  ui::printSubtitle("Simulacion");
  std::cout << "  '1' Calcular secuencia de generadores congruenciales\n"
            << "  '2' Comprobar periodo de un generador congruencial\n"
            << "  '3' Generar valores aleatorios de distribuciones\n"
            << "  '0' Menu anterior\n";
  ui::printPrompt();
}

void listadOpcionestipoGenerador() {
  ui::printSubtitle("Tipo de generador");
  std::cout << "  '1' Generador congruencial mixto\n"
            << "  '2' Generador congruencial multiplicativo\n"
            << "  '0' Menu anterior\n";
  ui::printPrompt();
}

void textoLeerDesdeTeclado() {
  ui::printInfo("Introduce los elementos uno a uno separados por espacios.");
  ui::printInfo("Pulsa intro para terminar o pasar a la fila siguiente.");
}
