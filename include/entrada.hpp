#pragma once

#include "vector.hpp"
#include "matriz.hpp"
#include "mas.hpp"
#include "textosMenus.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <cstdlib>
#include <string>

unsigned int numeroFilas();
unsigned int numeroColumnas();
unsigned int preguntarNumeroElementos();
unsigned int preguntarNumeroColumnas(bool agrupados);

bool preguntarSiAgrupados();
bool preguntarSiNExiste();
unsigned int preguntarEstimador();
unsigned int preguntarTipoDeMuestreo();

Matriz crearMatriz();
Matriz crearMatrizVacia();
void editarMatrizVacia(Matriz &m1);

bool preguntarDesdeArchivoOTeclado();

Matriz leerDesdeArchivo();
void leerDesdeArchivo(Vector &v1);
void leerVectorDesdeTeclado(Vector &datos);

void desagruparDesdeTeclado();
void desagruparDesdeArchivo();

void setDimensionMatriz();
//void crearMatrizVacia();
void editarMatrizVacia();
