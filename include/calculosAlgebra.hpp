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

#ifndef _CALCULOSALGEBRA_HPP_
#define _CALCULOSALGEBRA_HPP_

//#include <stdexcept> // Para manejo de excepciones
#include <cmath>
#include "vector.hpp"
#include "matriz.hpp"
//#include <iostream>
//#include <algorithm>

Matriz operator+(Matriz &m1, Matriz &m2);

Matriz operator*(Matriz &m1, double scalar);
Matriz operator*(double scalar,  Matriz &m1);
Matriz operator*(Matriz &m1,  Matriz &m2);

Matriz kronecker(Matriz &m1, Matriz &m2);

Matriz scalar_multiplication(Matriz &m1, double scalar);

Vector vectorDiagonal(Matriz &m1);

double traza(Matriz &m1);
double determinante(Matriz &m1);
//double cofactor(Matriz &m, unsigned int i, unsigned int j);

Matriz menor(Matriz &m1, unsigned int fila, unsigned int columna);
Matriz identidad(unsigned int rows, unsigned int cols);
Matriz traspuesta(Matriz &m1);
Matriz adjunta(Matriz &m1);
Matriz triangular(Matriz &m1);
Matriz inversa(Matriz &m1);
Matriz gauss(Matriz &m1);
Vector gaussJordan(Matriz &m1);

void descomposicionDoolittle(Matriz &m1, Matriz &L, Matriz &U);
void descomposicionCrout(Matriz &m1, Matriz &L, Matriz &U);
Matriz descomposicionCholesky(Matriz &m1);

#endif /* _CALCULOSALGEBRA_HPP_ */

