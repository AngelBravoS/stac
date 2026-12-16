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

#ifndef _CALCULOSTABLASCONTBID_HPP_
#define _CALCULOSTABLASCONTBID_HPP_

#include "calculosNVar.hpp"

class CalculosTablasContBid : public CalculosNVar {
	public:
		//======== constructor ======== 
		CalculosTablasContBid(bool archivo, unsigned int longitudFila, unsigned int longitudColumna);
		//-------- funciones especificas de 2 variables --------
		//matrizConMarginales();
};

#endif /* _CALCULOSTABLASCONTBID_HPP_ */
