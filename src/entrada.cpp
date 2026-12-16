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

#include "entrada.hpp"

Matriz leerDesdeArchivo() {
  std::fstream archivo;
  archivo.open("datos.dat", std::ios::in);
  if (!archivo.is_open())
    throw std::runtime_error("Fichero inexistente o no se puede abrir");

  std::vector<Vector> filas;
  std::string linea;
  while (std::getline(archivo, linea)) {
    if (linea.empty())
      continue;
    std::istringstream iss(linea);
    std::vector<double> valores;
    double v;
    while (iss >> v)
      valores.push_back(v);
    if (!valores.empty()) {
      Vector fila(static_cast<unsigned int>(valores.size()));
      for (unsigned int i = 0; i < valores.size(); i++)
        fila[i] = valores[i];
      filas.push_back(fila);
    }
  }
  archivo.close();

  if (filas.empty())
    throw std::runtime_error("El archivo no contiene datos");

  unsigned int numFilas = static_cast<unsigned int>(filas.size());
  unsigned int numCols = filas[0].size();
  Matriz m(numFilas, numCols);
  for (unsigned int i = 0; i < numFilas; i++)
    m[i] = filas[i];
  return m;
}

void leerDesdeArchivo(Vector &v1) {
  std::fstream archivo;
  archivo.open("datos.dat", std::ios::in);
  if (!archivo.is_open())
    throw std::runtime_error("Fichero inexistente o no se puede abrir");
  for (unsigned int i = 0; i < v1.size(); i++)
    archivo >> v1[i];
  archivo.close();
}

void leerVectorDesdeTeclado(Vector &datos) {
  textoLeerDesdeTeclado();
  for (unsigned int i = 0; i < datos.size(); i++) {
    std::cin >> datos[i];
  }
  std::cout << std::endl;
}

unsigned int numeroFilas() {
  unsigned int filas;
  std::cout << "Número de filas: ";
  std::cin >> filas;
  return filas;
}

unsigned int numeroColumnas() {
  unsigned int columnas;
  std::cout << "Número de columnas: ";
  std::cin >> columnas;
  return columnas;
}

unsigned int preguntarNumeroElementos() {
  unsigned int n;
  std::cout << "Número de elementos: ";
  std::cin >> n;
  return n;
}

unsigned int preguntarNumeroColumnas(bool agrupados) {
  unsigned int columna;
  if (agrupados == true) {
    std::cout << "Número de datos agrupados que contiene la muestra: ";
  } else {
    std::cout << "Tamaño de la muestra: ";
  }
  std::cin >> columna;
  return columna;
}

Matriz crearMatrizVacia() {
  Matriz m(numeroFilas(), numeroColumnas());
  return m;
}

void editarMatrizVacia(Matriz &m1) {
  for (unsigned int i = 0; i < m1.RowCount(); i++) {
    for (unsigned int j = 0; j < m1.ColumnCount(); j++) {
      std::cin >> m1[i][j];
    }
  }
  std::cout << '\n';
}

Matriz crearMatriz() {
  if (preguntarDesdeArchivoOTeclado()) {
    return leerDesdeArchivo();
  }
  Matriz m = crearMatrizVacia();
  textoLeerDesdeTeclado();
  editarMatrizVacia(m);
  return m;
}

bool preguntarDesdeArchivoOTeclado() {
  char opcion;
  std::cout << "¿Leer desde un archivo? s/n: ";
  std::cin >> opcion;
  return opcion == 's';
}

bool preguntarSiAgrupados() {
  char respuesta;
  std::cout << "¿Los datos están agrupados? s/n: ";
  std::cin >> respuesta;
  return respuesta == 's';
}

bool preguntarSiNExiste() {
  char respuesta;
  std::cout << "¿Valor de N? s/n: ";
  std::cin >> respuesta;
  return respuesta == 's';
}

unsigned int preguntarEstimador() {
  unsigned int estimador;
  std::cout << "Selecciona el estimador:\n"
            << "'1' media\n"
            << "'2' total\n"
            << "'3' proporción\n"
            << "> ";
  std::cin >> estimador;
  return estimador;
}

unsigned int preguntarTipoDeMuestreo() {
  unsigned int respuesta;
  std::cout << "Selecciona el tipo de muestreo:\n"
            << "'1' muestreo MAS\n"
            << "'2' muestreo con reemplazo y probabilidades iguales\n"
            << "'3' muestreo con reemplazo y probabilidades desiguales\n"
            << "'4' muestreo sin reemplazo y probabilidades desiguales\n"
            << "> ";
  std::cin >> respuesta;
  return respuesta;
}
/*
void desagruparDesdeTeclado() {
        double xi;
        double totalElementos = 0;

        unsigned int fi;
        unsigned int longitudVectorInicial = longitudVector;
        unsigned int x = 0;
        unsigned int n = 0;

        std::vector<unsigned int> vectorfi;
        std::vector<double> vectorxi;

        for (unsigned int i = 0; i < longitudVector; i++) {
                std::cin >> fi;
                vectorfi.push_back(fi);
        }
        std::cout << '\n';

        for (unsigned int i = 0; i < longitudVector; i++) {
                std::cin >> xi;
                vectorxi.push_back(xi);
        }
        std::cout << '\n';

        for (unsigned int i = 0; i < longitudVector; i++) {
                totalElementos += potencia(vectorfi[i], 1);
        }
        longitudVector = convierteDoubleEnInt(totalElementos);

        for (unsigned int j = 0; j < longitudVectorInicial; j++) {
                n = vectorfi[j];
                for (unsigned int i = 0; i < n; i++) {
                        vector.push_back(vectorxi[x]);
                }
                x++;
        }
}

void desagruparDesdeArchivo() {
        std::fstream archivo;
        archivo.open("datos.dat", std::ios::in | std::ios::binary);

        double elem = 0;
        double totalElementos = 0;

        unsigned int longitudVectorInicial = longitudVector;
        unsigned int x = 0;
        unsigned int n = 0;

        std::vector<double> vectorxi;
        std::vector<unsigned int> vectorfi;
        std::vector<double> vectorArchivo;

        while (!archivo.eof()) {
                archivo >> elem;
                vectorArchivo.push_back(elem);
        }

        for (unsigned int i = 0; i < longitudVector; i++) {
                vectorfi.push_back(convierteDoubleEnInt(vectorArchivo[i]));
                vectorxi.push_back(vectorArchivo[i+longitudVector]);
        }

        for (unsigned int i = 0; i < longitudVector; i++) {
                totalElementos += potencia(vectorfi[i], 1);
        }
        longitudVector = convierteDoubleEnInt(totalElementos);

        for (unsigned int j = 0; j < longitudVectorInicial; j++) {
                n = vectorfi[j];
                for (unsigned int i = 0; i < n; i++) {
                        vector.push_back(vectorxi[x]);
                }
                x++;
        }
}*/
