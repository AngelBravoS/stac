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

#include "matriz.hpp"
#include <map>
#include <string>

namespace Muestreo {

enum class Estimador { Media, Total, Proporcion };

enum class Tipo {
  SinReemplazoIguales,    // MAS
  ConReemplazoIguales,    // CRI
  SinReemplazoDesiguales, // SRD
  ConReemplazoDesiguales  // CRD
};

// Convierte código de texto a Tipo
// Devuelve false si el código no es válido
bool parseTipo(const std::string &codigo, Tipo &tipo);

// Convierte código de texto a Estimador
bool parseEstimador(const std::string &codigo, Estimador &estimador);

} // namespace Muestreo

class MuestreoAleatorio {
public:
  MuestreoAleatorio(Matriz datos, Muestreo::Tipo tipo);

  Matriz datos;
  Muestreo::Tipo tipo;
};
