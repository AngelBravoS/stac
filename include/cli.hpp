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

#include <iostream>

#include "entrada.hpp"
#include "muestreoAleatorio.hpp"
#include "salida.hpp"
#include "textosMenus.hpp"
#include "ui.hpp"

#include "distribucionesDiscretas.hpp"
#include "funcMatematicasBasicas.hpp"
#include "generadoresCongruenciales.hpp"
#include "mgi.hpp"
#include "mmc.hpp"
#include "mmInfinit.hpp"
#include "mmi.hpp"
#include "mmik.hpp"
#include "modelo.hpp"

class CLI {
public:
	void eleccion(unsigned int i);

	void menuPrincipal();
	void menuEstadistica();
	void menuAlgebra();
	void menuMetodosNumericos();
	void menuInferencia();
	void menuMuestreo();
	void menuDemografia();
	void menuSinDatos();

	void menu1Var();
	void menu2Var();
	void menuNvar();
	void menu1Matriz();
	void menu2Matrices();
	void menuCombinatoria();
	void menuSimulacion();
	void menuColExpo();
	void menuDistribDiscreta();
	void menuProcesos();
	void menuTablasContingencia();
	void resultadosColasExponencial(double lambdaUsuario, double muUsuario,
																	unsigned int nUsuario, unsigned int cUsuario,
																 unsigned int modeloSeleccionado);

private:
	char opciones[5];
	bool desdeArchivo = false;
	unsigned int tamanyo = 0;
};
