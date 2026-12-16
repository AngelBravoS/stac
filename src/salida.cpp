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

#include "salida.hpp"
#include "ui.hpp"
#include <iostream>

void mostrarVector(Vector &v1) {
  std::cout << "( ";
  for (unsigned int i = 0; i < v1.size(); i++) {
    std::cout << v1[i] << " ";
  }
  std::cout << ")\n";
}

void mostrarMatriz(Matriz &m1) {
  std::cout << '\n';
  for (unsigned int i = 0; i < m1.RowCount(); i++) {
    std::cout << "( ";
    for (unsigned int j = 0; j < m1.ColumnCount(); j++) {
      std::cout << m1[i][j] << " ";
    }
    std::cout << ")\n";
  }
}

static void mostrarModa(Vector &modas) {
  if (modas.size() == 0) {
    ui::printRow("Moda", "(sin moda)");
  } else if (modas.size() == 1) {
    ui::printRow("Moda", modas[0]);
  } else if (modas.size() == 2) {
    std::cout << std::left << "Bimodal = " << modas[0] << ", " << modas[1]
              << '\n';
  } else {
    std::cout << std::left << "Multimodal (" << modas.size() << ") = ";
    for (unsigned int i = 0; i < modas.size(); i++) {
      if (i > 0) {
        std::cout << ", ";
      }
      std::cout << modas[i];
    }
    std::cout << '\n';
  }
}

void mostrarMedidasTendenciaCentral(Vector &datos) {
  ui::printSubtitle("Sumatorias");
  ui::printRow("SumXi", sumatoria(datos, 1));
  ui::printRow("SumXi^2", sumatoria(datos, 2));

  ui::printSubtitle("Medidas de tendencia central");
  ui::printRow("Media aritmetica", mediaAritmetica(datos));
  ui::printRow("Media geometrica", mediaGeometrica(datos));
  ui::printRow("Media armonica", mediaArmonica(datos));
  ui::printRow("Media cuadratica", mediaCuadratica(datos));
  ui::printRow("Mediana", mediana(datos));
  Vector modas = moda(datos);
  mostrarModa(modas);
}

void mostrarMedidasDispersion(Vector &datos) {
  ui::printSubtitle("Medidas de dispersion");
  ui::printRow("Varianza", varianza(datos));
  ui::printRow("Varianza muestral", varianzaMuestral(datos));
  ui::printRow("Desviacion tipica", desviacionTipica(datos));
  ui::printRow("Desviacion tipica muestral", desviacionTipicaMuestral(datos));
  ui::printRow("Coef. variacion Pearson", coeficienteVarPearson(datos));
  ui::printRow("Norma", norma(datos));

  ui::printSubtitle("Medidas de forma");
  ui::printRow("Coef. asimetria de Fisher", coeficienteAsimetriaFisher(datos));
  ui::printRow("Coef. apuntamiento de Fisher", coefApuntFisher(datos));
}

void mostrarMedidasRegresionCorrelacion(Matriz &varXeY, Vector &varX,
                                        Vector &varY) {
  ui::printSubtitle("Sumatorias");
  ui::printRow("SumXYi", sumatoria2Var(varXeY, 1, 1));
  ui::printRow("Covarianza X e Y", covarianza(varXeY));

  ui::printSubtitle("Regresion");
  std::cout << "  Recta Y sobre X: y = " << coeficienteRegresion(varXeY, varX)
            << "x + (" << rectaRegresion(varXeY, varX) + mediaAritmetica(varY)
            << ")\n";
  std::cout << "  Recta X sobre Y: x = " << coeficienteRegresion(varXeY, varY)
            << "y + (" << rectaRegresion(varXeY, varY) + mediaAritmetica(varX)
            << ")\n";

  ui::printSubtitle("Correlacion");
  ui::printRow("Coef. correlacion lineal", coeficienteCorrelacion(varXeY));
}

void mostrarResultadosMuestreo(MuestreoAleatorio &muestra,
                               Muestreo::Estimador estimador, unsigned int N) {
  switch (estimador) {
  case Muestreo::Estimador::Media:
    ui::printSubtitle("Media");
    break;
  case Muestreo::Estimador::Total:
    ui::printSubtitle("Total");
    break;
  case Muestreo::Estimador::Proporcion:
    ui::printSubtitle("Proporcion");
    break;
  }

  double estimadorValor = 0;
  double varianzaValor = 0;

  switch (estimador) {
  case Muestreo::Estimador::Media:
    estimadorValor = CalculosMuestreo::media(muestra);
    varianzaValor = CalculosMuestreo::varianzaMedia(muestra, N);
    break;
  case Muestreo::Estimador::Total:
    estimadorValor = CalculosMuestreo::total(muestra, N);
    varianzaValor = CalculosMuestreo::varianzaTotal(muestra, N);
    break;
  case Muestreo::Estimador::Proporcion:
    estimadorValor = CalculosMuestreo::proporcion(muestra);
    varianzaValor = CalculosMuestreo::varianzaProporcion(muestra, N);
    break;
  }

  double error = CalculosMuestreo::errorEstimacion(varianzaValor);
  ui::printTable({{"Estimador", estimadorValor},
                  {"Varianza", varianzaValor},
                  {"Error de estimacion", error},
                  {"IC 95% inferior",
                   CalculosMuestreo::ICInferior(estimadorValor, error, 1.96)},
                  {"IC 95% superior",
                   CalculosMuestreo::ICSuperior(estimadorValor, error, 1.96)}});
}

void mostrarCalculos1Matriz(Matriz &matrizA) {
  int opciones;
  do {
    listadOpciones1Matriz();
    std::cin >> opciones;
    ui::printSubtitle("Matriz A");
    mostrarMatriz(matrizA);
    std::cout << '\n';
    switch (opciones) {
    case 1:
      ui::printRow("Traza", traza(matrizA));
      break;
    case 2:
      ui::printRow("Determinante", determinante(matrizA));
      break;
    case 3: {
      Matriz resultado = traspuesta(matrizA);
      ui::printSubtitle("Matriz A traspuesta");
      mostrarMatriz(resultado);
      break;
    }
    case 4: {
      Matriz resultado = adjunta(matrizA);
      ui::printSubtitle("Matriz A adjunta");
      mostrarMatriz(resultado);
      break;
    }
    case 5: {
      Matriz resultado = inversa(matrizA);
      ui::printSubtitle("Matriz A inversa");
      mostrarMatriz(resultado);
      break;
    }
    case 6: {
      Matriz resultado = gauss(matrizA);
      ui::printSubtitle("Matriz A triangularizada (Gauss)");
      mostrarMatriz(resultado);
      break;
    }
    case 7: {
      Vector resultado = gaussJordan(matrizA);
      ui::printSubtitle("Soluciones del sistema (Gauss-Jordan)");
      for (unsigned int i = 0; i < matrizA.RowCount(); i++) {
        std::cout << "  X" << i + 1 << " = " << resultado[i] << "\n";
      }
      break;
    }
    case 8:
      ui::printWarning("Valores y vectores propios: pendiente de implementar");
      break;
    case 9: {
      Matriz matrizL(matrizA.RowCount(), matrizA.ColumnCount());
      Matriz matrizU(matrizA.RowCount(), matrizA.ColumnCount());
      ui::printSubtitle("Descomposicion Doolittle");
      descomposicionDoolittle(matrizA, matrizL, matrizU);
      std::cout << "  Matriz L\n";
      mostrarMatriz(matrizL);
      std::cout << "  Matriz U\n";
      mostrarMatriz(matrizU);
      ui::printSubtitle("Descomposicion Crout");
      descomposicionCrout(matrizA, matrizL, matrizU);
      std::cout << "  Matriz L\n";
      mostrarMatriz(matrizL);
      std::cout << "  Matriz U\n";
      mostrarMatriz(matrizU);
      break;
    }
    case 10: {
      Matriz resultado = descomposicionCholesky(matrizA);
      ui::printSubtitle("Descomposicion Cholesky (L)");
      mostrarMatriz(resultado);
      break;
    }
    }
    std::cout << '\n';
  } while (opciones != 0);
}

void mostrarCalculos2Matrices(Matriz &matrizA, Matriz &matrizB) {
  char opciones;
  do {
    listadOpciones2Matrices();
    std::cin >> opciones;
    ui::printSubtitle("Matriz A");
    mostrarMatriz(matrizA);
    ui::printSubtitle("Matriz B");
    mostrarMatriz(matrizB);
    std::cout << '\n';
    switch (opciones) {
    case '1': {
      Matriz resultado = matrizA + matrizB;
      ui::printSubtitle("A + B");
      mostrarMatriz(resultado);
      break;
    }
    case '2': {
      Matriz resultado = matrizA * matrizB;
      ui::printSubtitle("A x B");
      mostrarMatriz(resultado);
      break;
    }
    case '3': {
      Matriz resultado = kronecker(matrizA, matrizB);
      ui::printSubtitle("Kronecker (A, B)");
      mostrarMatriz(resultado);
      break;
    }
    }
    std::cout << '\n';
  } while (opciones != '0');
}
