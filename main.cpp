#include <iostream>
#include <string>
#include "Tienda.h"

int main(int argc, char* argv[]) {
    	std::string archivoProductos = "datos_01/productos.txt";
    	std::string archivoPedidos = "datos_01/pedidos.txt";
    	std::string archivoReporte = "datos_01/reporte_01.txt";

    	if (argc >= 3) {
        	archivoProductos = argv[1];
        	archivoPedidos = argv[2];
    	}
    	if (argc >= 4) {
        	archivoReporte = argv[3];
    	}

    	Tienda tienda;
    	if (!tienda.cargar(archivoProductos)) return 1;

    	tienda.procesarPedidos(archivoPedidos, archivoReporte);
    	return 0;
}
