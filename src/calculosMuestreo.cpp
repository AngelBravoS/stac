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

#include "calculosMuestreo.hpp"
#include "calculos1Var.hpp"
#include <cmath>
#include <stdexcept>

namespace CalculosMuestreo {

// ── Extracción de datos ─────────────────────────────────────────────────────

bool tieneFi(const MuestreoAleatorio &muestra) {
  return muestra.tipo == Muestreo::Tipo::SinReemplazoIguales ||
         muestra.tipo == Muestreo::Tipo::ConReemplazoIguales;
}

bool tienePi(const MuestreoAleatorio &muestra) {
  return muestra.tipo == Muestreo::Tipo::SinReemplazoDesiguales ||
         muestra.tipo == Muestreo::Tipo::ConReemplazoDesiguales;
}

Vector extraerXi(const MuestreoAleatorio &muestra) { return muestra.datos[0]; }

Vector extraerFi(const MuestreoAleatorio &muestra) {
  if (muestra.datos.RowCount() < 2)
    throw std::runtime_error("La matriz no contiene fila de frecuencias");
  return muestra.datos[1];
}

Vector extraerPi(const MuestreoAleatorio &muestra) {
  unsigned int fila = (muestra.datos.RowCount() == 3) ? 2 : 1;
  if (muestra.datos.RowCount() < fila + 1)
    throw std::runtime_error("La matriz no contiene fila de probabilidades");
  return muestra.datos[fila];
}

unsigned int tamanoMuestral(const MuestreoAleatorio &muestra) {
  return muestra.datos[0].size();
}

// ── Estimadores ─────────────────────────────────────────────────────────────

double media(const MuestreoAleatorio &muestra) {
  Vector xi = extraerXi(muestra);

  switch (muestra.tipo) {
  case Muestreo::Tipo::SinReemplazoIguales:
  case Muestreo::Tipo::ConReemplazoIguales: {
    return mediaAritmetica(xi);
  }
  case Muestreo::Tipo::SinReemplazoDesiguales:
  case Muestreo::Tipo::ConReemplazoDesiguales: {
    Vector pi = extraerPi(muestra);
    unsigned int n = tamanoMuestral(muestra);
    double suma = 0;
    for (unsigned int i = 0; i < n; ++i) {
      suma += xi[i] / pi[i];
    }
    return suma / n;
  }
  }
  return 0;
}

double total(const MuestreoAleatorio &muestra, unsigned int N) {
  return N * media(muestra);
}

double proporcion(const MuestreoAleatorio &muestra) {
  Vector xi = extraerXi(muestra);
  return mediaAritmetica(xi);
}

// ── Varianzas del estimador ─────────────────────────────────────────────────

double varianzaMedia(const MuestreoAleatorio &muestra, unsigned int N) {
  Vector xi = extraerXi(muestra);
  unsigned int n = tamanoMuestral(muestra);
  double S2 = varianzaMuestral(xi);
  double f = static_cast<double>(n) / N;

  switch (muestra.tipo) {
  case Muestreo::Tipo::SinReemplazoIguales: {
    return (1.0 - f) * S2 / n;
  }
  case Muestreo::Tipo::ConReemplazoIguales: {
    return S2 / n;
  }
  case Muestreo::Tipo::SinReemplazoDesiguales:
  case Muestreo::Tipo::ConReemplazoDesiguales: {
    Vector pi = extraerPi(muestra);
    double suma = 0;
    double med = media(muestra);
    for (unsigned int i = 0; i < n; ++i) {
      double di = (xi[i] / pi[i]) - med;
      suma += pi[i] * di * di;
    }
    return (1.0 - f) * suma / (n * (n - 1));
  }
  }
  return 0;
}

double varianzaTotal(const MuestreoAleatorio &muestra, unsigned int N) {
  return static_cast<double>(N) * N * varianzaMedia(muestra, N);
}

double varianzaProporcion(const MuestreoAleatorio &muestra, unsigned int N) {
  unsigned int n = tamanoMuestral(muestra);
  double P = proporcion(muestra);
  double Q = 1.0 - P;
  double f = static_cast<double>(n) / N;

  switch (muestra.tipo) {
  case Muestreo::Tipo::SinReemplazoIguales: {
    return (1.0 - f) * (P * Q) / (n - 1);
  }
  case Muestreo::Tipo::ConReemplazoIguales: {
    return (P * Q) / (n - 1);
  }
  case Muestreo::Tipo::SinReemplazoDesiguales:
  case Muestreo::Tipo::ConReemplazoDesiguales: {
    Vector xi = extraerXi(muestra);
    Vector pi = extraerPi(muestra);
    double suma = 0;
    for (unsigned int i = 0; i < n; ++i) {
      double di = (xi[i] / pi[i]) - P;
      suma += pi[i] * di * di;
    }
    return (1.0 - f) * suma / (n * (n - 1));
  }
  }
  return 0;
}

// ── Error de estimación ─────────────────────────────────────────────────────

double errorEstimacion(double varianza) { return std::sqrt(varianza); }

// ── Intervalo de confianza ──────────────────────────────────────────────────

double ICInferior(double estimador, double error, double z) {
  return estimador - z * error;
}

double ICSuperior(double estimador, double error, double z) {
  return estimador + z * error;
}

} // namespace CalculosMuestreo
