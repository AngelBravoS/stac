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
 
#pragma once

#include "muestreoAleatorio.hpp"
#include "vector.hpp"

// ── Índices de filas en la Matriz de datos ──────────────────────────────────
// Fila 0: xi  (siempre presente)
// Fila 1: fi  (si agrupado) o pi (si prob. desiguales sin agrupar)
// Fila 2: pi  (si agrupado con prob. desiguales)

namespace CalculosMuestreo {

// ── Extracción de datos ─────────────────────────────────────────────────────
Vector extraerXi(const MuestreoAleatorio &muestra);
Vector extraerFi(const MuestreoAleatorio &muestra);
Vector extraerPi(const MuestreoAleatorio &muestra);
bool tieneFi(const MuestreoAleatorio &muestra);
bool tienePi(const MuestreoAleatorio &muestra);

// ── Tamaño muestral ─────────────────────────────────────────────────────────
unsigned int tamanoMuestral(const MuestreoAleatorio &muestra);

// ── Estimadores ─────────────────────────────────────────────────────────────
double media(const MuestreoAleatorio &muestra);
double total(const MuestreoAleatorio &muestra, unsigned int N);
double proporcion(const MuestreoAleatorio &muestra);

// ── Varianzas del estimador ─────────────────────────────────────────────────
double varianzaMedia(const MuestreoAleatorio &muestra, unsigned int N);
double varianzaTotal(const MuestreoAleatorio &muestra, unsigned int N);
double varianzaProporcion(const MuestreoAleatorio &muestra, unsigned int N);

// ── Error de estimación ─────────────────────────────────────────────────────
double errorEstimacion(double varianza);

// ── Intervalo de confianza ──────────────────────────────────────────────────
// z: valor crítico (ej. 1.96 para 95%)
double ICInferior(double estimador, double error, double z);
double ICSuperior(double estimador, double error, double z);

} // namespace CalculosMuestreo
