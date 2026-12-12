#ifndef TIENDA_H
#define TIENDA_H

#include <fstream>
#include <iostream>
#include <string>
#include "Dinero.h"
#include "Item.h"
#include "Producto.h"
#include "Perecible.h"
#include "Combo.h"

const int MAX_ITEMS = 100;

class Tienda {
	private:
    		Item* items[MAX_ITEMS];
    		int nItems;
    		Dinero ingresos;
	
    		int buscarIndice(const std::string& codigo) const;
    		void emitir(std::ofstream& rep, const std::string& texto) const;
    		void procesarPedidoDesdeFlujo(std::ifstream& in, const std::string& cliente,
                                  int k, int numeroPedido, std::ofstream& rep);
    		void escribirReporteFinal(std::ofstream& rep) const;

	public:
    		Tienda();
    		~Tienda();

    		bool cargar(const std::string& archivo);
    		void procesarPedidos(const std::string& archivo, const std::string& archivoReporte = "reporte.txt");
    		void reporteFinal(const std::string& archivoReporte = "reporte.txt") const;
};

#endif // TIENDA_H
