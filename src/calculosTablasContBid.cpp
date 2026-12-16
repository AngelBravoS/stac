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

#include <iostream>
#include <cmath>
#include "calculosTablasContBid.hpp"
#include "funcMatematicasBasicas.hpp"

//Límite máximo en unsigned short int: 65535
//Límite máximo en unsigned int: 4.294.967.295

CalculosTablasContBid::CalculosTablasContBid(bool archivo, unsigned int longitudFila, unsigned int longitudColumna) {
	desdeArchivo = archivo;
	filas = longitudFila;
	columnas = longitudColumna;
}

void CalculosTablasContBid::matrizConMarginales (){
	filasMatrizResuelta = filas+2;
	columnasMatrizResuelta = columnas+2;
	copiarMatrizResuelta();
	}

