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
 
#include "muestreoAleatorio.hpp"

MuestreoAleatorio::MuestreoAleatorio(Matriz datos, Muestreo::Tipo tipo)
    : datos(datos), tipo(tipo) {}

namespace Muestreo {

bool parseTipo(const std::string &codigo, Tipo &tipo) {
  static const std::map<std::string, Tipo> tabla = {
      {"MAS", Tipo::SinReemplazoIguales},
      {"CRI", Tipo::ConReemplazoIguales},
      {"SRD", Tipo::SinReemplazoDesiguales},
      {"CRD", Tipo::ConReemplazoDesiguales}};
  auto it = tabla.find(codigo);
  if (it == tabla.end()) {
    return false;
  }
  tipo = it->second;
  return true;
}

bool parseEstimador(const std::string &codigo, Estimador &estimador) {
  static const std::map<std::string, Estimador> tabla = {
      {"media", Estimador::Media},
      {"total", Estimador::Total},
      {"proporcion", Estimador::Proporcion}};
  auto it = tabla.find(codigo);
  if (it == tabla.end()) {
    return false;
  }
  estimador = it->second;
  return true;
}

} // namespace Muestreo
