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

#include "cli.hpp"
#include "ui.hpp"

void CLI::eleccion(unsigned int i) { std::cin >> opciones[i]; }

void CLI::menuPrincipal() {
  do {
    listadOpcionesPrincipales();
    eleccion(0);
    switch (opciones[0]) {
    case '1':
      menuEstadistica();
      break;
    case '2':
      menuAlgebra();
      break;
    case '3':
      menuInferencia();
      break;
    case '4':
      menuMuestreo();
      break;
    case '5':
      menuDemografia();
      break;
    case '7':
      menuSinDatos();
      break;
    case '8':
      ayuda();
      break;
    }
  } while (opciones[0] != '0');
}

void CLI::menuEstadistica() {
  char opcion;
  do {
    listadOpcionesEstadistica();
    eleccion(1);
    opcion = opciones[1];
    switch (opcion) {
    case '1':
      menu1Var();
      break;
    case '2':
      menu2Var();
      break;
    case '3':
      menuNvar();
      break;
    }
  } while (opcion != '0');
}

void CLI::menu1Var() {
  ui::printTitle("Analisis de una variable");
  tamanyo = preguntarNumeroElementos();
  desdeArchivo = preguntarDesdeArchivoOTeclado();
  Vector datos(tamanyo);

  if (desdeArchivo) {
    leerDesdeArchivo(datos);
  } else {
    leerVectorDesdeTeclado(datos);
  }

  ui::printSubtitle("Vector");
  mostrarVector(datos);
  mostrarMedidasTendenciaCentral(datos);
  mostrarMedidasDispersion(datos);
  std::cout << '\n';
}

void CLI::menu2Var() {
  ui::printTitle("Analisis de dos variables");
  desdeArchivo = preguntarDesdeArchivoOTeclado();
  Matriz varXeY;
  if (desdeArchivo) {
    varXeY = leerDesdeArchivo();
  } else {
    unsigned int columnas = preguntarNumeroElementos();
    varXeY = Matriz(2, columnas);
    textoLeerDesdeTeclado();
    editarMatrizVacia(varXeY);
  }

  Vector varX = extraerVariable(varXeY, 0);
  ui::printSubtitle("Variable X");
  mostrarVector(varX);
  mostrarMedidasTendenciaCentral(varX);
  mostrarMedidasDispersion(varX);

  Vector varY = extraerVariable(varXeY, 1);
  ui::printSubtitle("Variable Y");
  mostrarVector(varY);
  mostrarMedidasTendenciaCentral(varY);
  mostrarMedidasDispersion(varY);

  mostrarMedidasRegresionCorrelacion(varXeY, varX, varY);
  std::cout << '\n';
}

void CLI::menuNvar() {
  ui::printTitle("Analisis de n-variables");
  desdeArchivo = preguntarDesdeArchivoOTeclado();
  Matriz matrizA;
  if (desdeArchivo) {
    matrizA = leerDesdeArchivo();
  } else {
    unsigned int filas = numeroFilas();
    unsigned int columnas = numeroColumnas();
    matrizA = Matriz(filas, columnas);
    textoLeerDesdeTeclado();
    editarMatrizVacia(matrizA);
  }
  ui::printSubtitle("Matriz");
  mostrarMatriz(matrizA);
  std::cout << '\n';
}

void CLI::menuProcesos() {}

void CLI::menuInferencia() {
  ui::printTitle("Inferencia");
  tamanyo = preguntarNumeroElementos();
  desdeArchivo = preguntarDesdeArchivoOTeclado();
  Vector vectorA(tamanyo);

  if (desdeArchivo) {
    leerDesdeArchivo(vectorA);
  } else {
    std::cout << "Introduce los elementos uno a uno separados por espacios:\n";
    for (unsigned int i = 0; i < vectorA.size(); i++) {
      std::cin >> vectorA[i];
    }
    std::cout << '\n';
  }
  ui::printSubtitle("Vector");
  mostrarVector(vectorA);
}

void CLI::menuMuestreo() {
  ui::printTitle("Muestreo");

  // ── Fuente de datos ───────────────────────────────────────────────────────
  desdeArchivo = preguntarDesdeArchivoOTeclado();

  Matriz datos;
  if (desdeArchivo) {
    ui::printInfo("El archivo debe tener 1 fila (xi), 2 filas (fi+xi o xi+pi) "
                  "o 3 filas (fi+xi+pi)");
    datos = leerDesdeArchivo();
  } else {
    bool agrupados = preguntarSiAgrupados();
    char resp;
    std::cout << "Hay probabilidades de inclusion (pi)? s/n: ";
    std::cin >> resp;
    bool tienePi = (resp == 's');
    unsigned int filas = 1 + (agrupados ? 1 : 0) + (tienePi ? 1 : 0);
    unsigned int cols = preguntarNumeroElementos();
    datos = Matriz(filas, cols);
    textoLeerDesdeTeclado();
    editarMatrizVacia(datos);
  }

  // ── Tipo de muestreo ──────────────────────────────────────────────────────
  Muestreo::Tipo tipo;
  std::string codigo;
  do {
    std::cout << "Tipo de muestreo (? para ayuda): ";
    std::cin >> codigo;
    if (codigo == "?") {
      ayudaTipoMuestreo();
    }
  } while (codigo == "?" || !Muestreo::parseTipo(codigo, tipo));

  MuestreoAleatorio muestra(datos, tipo);

  // ── N poblacional ─────────────────────────────────────────────────────────
  unsigned int N = 0;
  std::cout << "Valor de N (0 si desconocido): ";
  std::cin >> N;

  // ── Bucle de estimadores ──────────────────────────────────────────────────
  char opcion;
  do {
    ui::printSubtitle("Estimador");
    std::cout << "  '1' Media\n"
              << "  '2' Total\n"
              << "  '3' Proporcion\n"
              << "  '0' Salir\n";
    ui::printPrompt();
    std::cin >> opcion;

    switch (opcion) {
    case '1':
      mostrarResultadosMuestreo(muestra, Muestreo::Estimador::Media, N);
      break;
    case '2':
      mostrarResultadosMuestreo(muestra, Muestreo::Estimador::Total, N);
      break;
    case '3':
      mostrarResultadosMuestreo(muestra, Muestreo::Estimador::Proporcion, N);
      break;
    case '0':
      break;
    default:
      ui::printError("Opcion no reconocida");
      break;
    }
  } while (opcion != '0');
}

void CLI::menuSinDatos() {
  do {
    listadoMenuSinDatos();
    eleccion(0);
    switch (opciones[0]) {
    case '1':
      menuCombinatoria();
      break;
    case '2':
      menuSimulacion();
      break;
    case '3':
      menuColExpo();
      break;
    case '4':
      menuDistribDiscreta();
      break;
    }
  } while (opciones[0] != '0');
}

void CLI::menuDistribDiscreta() {
  char eleccionNivel2;
  unsigned int n, N, r, k, probabilidad;
  float p;
  do {
    ui::printSubtitle("Distribuciones discretas");
    std::cout << "  '1' Bernouilli\n"
              << "  '2' Binomial\n"
              << "  '3' Binomial negativa\n"
              << "  '4' Hipergeometrica\n"
              << "  '5' Poisson\n"
              << "  '6' Geometrica\n"
              << "  '0' Volver al menu principal\n";
    ui::printPrompt();
    std::cin >> eleccionNivel2;
    if (eleccionNivel2 == '0') {
      break;
    }
    std::cout << "Valor de x: ";
    std::cin >> probabilidad;
    switch (eleccionNivel2) {
    case '1':
      std::cout << "Valor de p: ";
      std::cin >> p;
      std::cout << "Distribucion Bernuilli X~>B(" << p << ")\n";
      ui::printRow("P[X=" + std::to_string(probabilidad) + "]",
                   bernouilli(p, probabilidad));
      break;
    case '2':
      std::cout << "Valor de p: ";
      std::cin >> p;
      std::cout << "Valor de n: ";
      std::cin >> n;
      std::cout << "Distribucion Binomial X~>B(" << n << "," << p << ")\n";
      ui::printRow("P[X=" + std::to_string(probabilidad) + "]",
                   binomial(n, p, probabilidad));
      break;
    case '3':
      std::cout << "Valor de p: ";
      std::cin >> p;
      std::cout << "Valor de n: ";
      std::cin >> n;
      std::cout << "Distribucion Binomial negativa X~>BN(" << n << "," << p
                << ")\n";
      ui::printRow("P[X=" + std::to_string(probabilidad) + "]",
                   binomialNegativa(n, p, probabilidad));
      break;
    case '4':
      std::cout << "Parametro N: ";
      std::cin >> N;
      std::cout << "Parametro n: ";
      std::cin >> n;
      std::cout << "Parametro r: ";
      std::cin >> r;
      std::cout << "Distribucion Hipergeometrica X~>H(" << N << "," << n << ","
                << r << ")\n";
      ui::printRow("P[X=" + std::to_string(probabilidad) + "]",
                   hipergeometrica(N, n, r, probabilidad));
      break;
    case '5':
      std::cout << "Valor de lambda: ";
      std::cin >> p;
      std::cout << "Distribucion Poisson X~>P(" << p << ")\n";
      ui::printRow("P[X=" + std::to_string(probabilidad) + "]",
                   poisson(p, probabilidad));
      break;
    case '6':
      std::cout << "Valor de p: ";
      std::cin >> p;
      std::cout << "Distribucion Geometrica X~>G(" << p << ")\n";
      ui::printRow("P[X=" + std::to_string(probabilidad) + "]",
                   geometrica(p, probabilidad));
      break;
    case '7':
      std::cout << "Numero de probabilidades asociadas: ";
      std::cin >> k;
      std::cout << "Distribucion Multinomial X~>M(" << p << ")\n";
      ui::printRow("P[X=" + std::to_string(probabilidad) + "]",
                   geometrica(p, probabilidad));
      break;
    default:
      ui::printError("Opcion no reconocida");
      break;
    }
    ui::printSeparator();
  } while (eleccionNivel2 != '0');
}

void CLI::menuCombinatoria() {
  unsigned short int m, n, cantidadn;
  double resultado;
  char eleccionNivel2, eleccionNivel3;
  ui::printTitle("Combinatoria");
  std::cout << "(p)ermutaciones, (v)ariaciones o (c)ombinaciones: ";
  std::cin >> eleccionNivel2;
  std::cout << "Repeticion? (s)i/(n)o: ";
  std::cin >> eleccionNivel3;
  switch (eleccionNivel2) {
  case 'p':
    switch (eleccionNivel3) {
    case 's':
      ui::printSubtitle("Permutaciones con repeticion");
      std::cout << "Valor de m: ";
      std::cin >> m;
      std::cout << "Cantidad de n diferentes: ";
      std::cin >> cantidadn;
      resultado = 1;
      for (unsigned short int i = 0; i < cantidadn; i++) {
        std::cout << "n" << (i + 1) << ": ";
        std::cin >> n;
        resultado = resultado * factorial(n);
      }
      resultado = int(convierteDoubleEnInt((factorial(m) / resultado)));
      ui::printRow("PRm,n", resultado);
      break;
    case 'n':
      ui::printSubtitle("Permutaciones sin repeticion");
      std::cout << "Valor de n: ";
      std::cin >> n;
      resultado = int(convierteDoubleEnInt(permutaciones(n)));
      ui::printRow("Pn = n!", resultado);
      break;
    }
    break;
  case 'v':
    switch (eleccionNivel3) {
    case 's':
      ui::printSubtitle("Variaciones con repeticion");
      std::cout << "Valor de m: ";
      std::cin >> m;
      std::cout << "Valor de n: ";
      std::cin >> n;
      resultado = int(convierteDoubleEnInt(variacionesRep(m, n)));
      ui::printRow("VRm,n", resultado);
      break;
    case 'n':
      ui::printSubtitle("Variaciones sin repeticion");
      std::cout << "valor de m: ";
      std::cin >> m;
      std::cout << "valor de n: ";
      std::cin >> n;
      resultado = int(convierteDoubleEnInt(variaciones(m, n)));
      ui::printRow("Vm,n", resultado);
      break;
    }
    break;
  case 'c':
    switch (eleccionNivel3) {
    case 's':
      ui::printSubtitle("Combinaciones con repeticion");
      std::cout << "Valor de m: ";
      std::cin >> m;
      std::cout << "Valor de n: ";
      std::cin >> n;
      resultado = int(convierteDoubleEnInt(combinacionesRep(m, n)));
      ui::printRow("CRm,n", resultado);
      break;
    case 'n':
      ui::printSubtitle("Combinaciones sin repeticion");
      std::cout << "Valor de m: ";
      std::cin >> m;
      std::cout << "Valor de n: ";
      std::cin >> n;
      resultado = int(convierteDoubleEnInt(combinaciones(m, n)));
      ui::printRow("Cm,n", resultado);
      break;
    }
    break;
  }
}

void CLI::menuSimulacion() {
  unsigned int a, b, m, X0;
  do {
    listadOpcionesSimula();
    eleccion(3);
    switch (opciones[3]) {
    case '1': {
      listadOpcionestipoGenerador();
      eleccion(4);
      std::cout << "valor de a: ";
      std::cin >> a;
      if (opciones[4] == '1') {
        std::cout << "valor de b: ";
        std::cin >> b;
      } else {
        b = 0;
      }
      std::cout << "valor de m: ";
      std::cin >> m;
      std::cout << "valor de X0: ";
      std::cin >> X0;
      if ((m <= a || m <= b) && opciones[4] == '1') {
        ui::printError("Secuencia no valida (m debe ser mayor que a y b)");
        exit(-1);
      } else {
        ui::printSuccess("Secuencia generada:");
        GeneradoresCongruenciales generador(a, b, m, X0);
        generador.crearSecuencia();
        generador.mostrarSecuencia();
      }
      break;
    }
    case '2': {
      listadOpcionestipoGenerador();
      eleccion(4);
      std::cout << "valor de a: ";
      std::cin >> a;
      if (opciones[4] == '1') {
        std::cout << "valor de b: ";
        std::cin >> b;
      } else {
        b = 0;
      }
      std::cout << "valor de m: ";
      std::cin >> m;
      if (opciones[4] == '2') {
        std::cout << "valor de X0: ";
        std::cin >> X0;
      }
      switch (opciones[4]) {
      case 'x': {
        GeneradoresCongruenciales generador(a, b, m);
        generador.comprobarPeriodo(opciones[4]);
        generador.mostrarComprobacionPeriodo();
        break;
      }
      case 'm': {
        GeneradoresCongruenciales generador(a, b, m, X0);
        generador.comprobarPeriodo(opciones[4]);
        generador.mostrarComprobacionPeriodo();
        break;
      }
      }
      break;
    }
    case '3':
      ui::printWarning(
          "Generacion de distribuciones aleatorias: pendiente de implementar");
      break;
    }
  } while (opciones[3] != '0');
}

void CLI::menuColExpo() {
  ui::printTitle("Modelos de colas exponenciales");
  unsigned int modeloSeleccionado;
  unsigned int nUsuario, cUsuario = 0;
  double lambdaUsuario, muUsuario;
  listadOpcionesColasExponencial();
  std::cin >> modeloSeleccionado;
  if (modeloSeleccionado != 0) {
    std::cout << "Valor Lambda: ";
    std::cin >> lambdaUsuario;
    std::cout << "Valor Mu: ";
    std::cin >> muUsuario;
    switch (modeloSeleccionado) {
    case 2:
      std::cout << "Valor k para calcular Pk (-0 para ninguno): ";
      std::cin >> nUsuario;
      break;
    case 3:
      std::cout << "Valor n para calcular Pn (-0 para ninguno): ";
      std::cin >> nUsuario;
      std::cout << "Valor c: ";
      std::cin >> cUsuario;
      break;
    default:
      std::cout << "Valor n para calcular Pn (-0 para ninguno): ";
      std::cin >> nUsuario;
      break;
    }
    std::cout << '\n';
    resultadosColasExponencial(lambdaUsuario, muUsuario, nUsuario, cUsuario,
                               modeloSeleccionado);
  }
}

void CLI::resultadosColasExponencial(double lambdaUsuario, double muUsuario,
                                     unsigned int nUsuario,
                                     unsigned int cUsuario,
                                     unsigned int modeloSeleccionado) {
  ui::printSubtitle("Resultados");
  switch (modeloSeleccionado) {
  case 1: {
    MMI colaMMI(lambdaUsuario, muUsuario, nUsuario);
    ui::printTable({{"Lq (clientes en cola)", colaMMI.lq()},
                    {"L'q (cola cuando no vacia)", colaMMI.lq2()},
                    {"L (clientes en el sistema)", colaMMI.l()},
                    {"Wq (espera en cola)", colaMMI.wq()},
                    {"W (espera en el sistema)", colaMMI.w()},
                    {"P0 (sistema ocioso)", colaMMI.p0()}});
    if (nUsuario != 0) {
      ui::printRow("P" + std::to_string(nUsuario), colaMMI.pn());
    }
    break;
  }
  case 2: {
    MMIK colaMMIK(lambdaUsuario, muUsuario, nUsuario);
    ui::printTable({{"P0", colaMMIK.p0()},
                    {"Lq (clientes en cola)", colaMMIK.lq()},
                    {"L (clientes en el sistema)", colaMMIK.l()},
                    {"Wq (espera en cola)", colaMMIK.wq()},
                    {"W (espera en el sistema)", colaMMIK.w()}});
    ui::printRow("P" + std::to_string(nUsuario), colaMMIK.pn());
    break;
  }
  case 3: {
    MMC colaMMC(lambdaUsuario, muUsuario, nUsuario, cUsuario);
    ui::printTable({{"P0", colaMMC.p0()},
                    {"Lq (clientes en cola)", colaMMC.lq()},
                    {"L (clientes en el sistema)", colaMMC.l()},
                    {"Wq (espera en cola)", colaMMC.wq()},
                    {"W (espera en el sistema)", colaMMC.w()}});
    ui::printRow("P" + std::to_string(nUsuario), colaMMC.pn());
    break;
  }
  case 4: {
    MMINFINIT colaMMINFINIT(lambdaUsuario, muUsuario, nUsuario);
    ui::printTable({{"P0", colaMMINFINIT.p0()},
                    {"Pn", colaMMINFINIT.pn()},
                    {"Lq (clientes en cola)", colaMMINFINIT.lq()},
                    {"L (clientes en el sistema)", colaMMINFINIT.l()},
                    {"Wq (espera en cola)", colaMMINFINIT.wq()},
                    {"W (espera en el sistema)", colaMMINFINIT.w()}});
    break;
  }
  case 5: {
    MGI colaMGI(lambdaUsuario, muUsuario, nUsuario);
    ui::printRow("L (clientes en el sistema)", colaMGI.l());
    break;
  }
  }
  std::cout << '\n';
}

void CLI::menuAlgebra() {
  char opcion;
  do {
    listadOpcionesAlgebra();
    eleccion(1);
    opcion = opciones[1];
    switch (opcion) {
    case '1':
      menu1Matriz();
      break;
    case '2':
      menu2Matrices();
      break;
    case '3':
      menuMetodosNumericos();
      break;
    }
  } while (opcion != '0');
}

void CLI::menu1Matriz() {
  Matriz matrizA = crearMatriz();
  ui::printSubtitle("Matriz A");
  mostrarMatriz(matrizA);
  std::cout << '\n';
  mostrarCalculos1Matriz(matrizA);
}

void CLI::menu2Matrices() {
  ui::printSubtitle("Matriz A");
  Matriz matrizA = crearMatriz();
  ui::printSubtitle("Matriz B");
  Matriz matrizB = crearMatriz();
  ui::printSubtitle("Matriz A");
  mostrarMatriz(matrizA);
  ui::printSubtitle("Matriz B");
  mostrarMatriz(matrizB);
  std::cout << '\n';
  mostrarCalculos2Matrices(matrizA, matrizB);
}

void CLI::menuMetodosNumericos() {
  ui::printWarning("Métodos numéricos: pendiente de implementar");
}

void CLI::menuDemografia() {
  ui::printWarning("Demografía: pendiente de implementar");
}
