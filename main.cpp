#include <iostream>
#include <limits>
#include <string>
#include "Tienda.h"

namespace {

void limpiarEntrada() {
    	std::cin.clear();
    	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void ejecutarConjunto(const std::string& archivoProductos,
                      const std::string& archivoPedidos,
                      const std::string& archivoReporte) {
    	Tienda tienda;
    	if (!tienda.cargar(archivoProductos)) {
        	return;
    	}
    	tienda.procesarPedidos(archivoPedidos, archivoReporte);
}

} // namespace

int main(int argc, char* argv[]) {
    	if (argc >= 3) {
        	std::string archivoProductos = argv[1];
        	std::string archivoPedidos = argv[2];
        	std::string archivoReporte = (argc >= 4) ? argv[3] : "reporte.txt";
        	ejecutarConjunto(archivoProductos, archivoPedidos, archivoReporte);
        	return 0;
    	}

    	while (true) {
        	std::cout << "\n=== MENU TIENDA ===\n";
        	std::cout << "1. Usar datos_01 (datos_01/productos.txt y datos_01/pedidos.txt)\n";
        	std::cout << "2. Usar datos_02 (datos_02/productos.txt y datos_02/pedidos.txt)\n";
        	std::cout << "3. Usar datos_03 (datos_03/productos.txt y datos_03/pedidos.txt)\n";
        	std::cout << "4. Ingresar rutas personalizadas\n";
        	std::cout << "0. Salir\n";
        	std::cout << "Opcion: ";

        	int opcion = -1;
        	if (!(std::cin >> opcion)) {
            		limpiarEntrada();
            		std::cout << "Entrada no valida. Intenta de nuevo.\n";
            		continue;
        	}
        	limpiarEntrada();

        	if (opcion == 0) {
            		break;
        	}

        	std::string carpeta = "";
        	std::string rutaProductos = "";
        	std::string rutaPedidos = "";
        	std::string rutaReporte = "reporte.txt";

        	if (opcion == 1) {
            		carpeta = "datos_01";
        	} else if (opcion == 2) {
            		carpeta = "datos_02";
        	} else if (opcion == 3) {
            		carpeta = "datos_03";
        	} else if (opcion == 4) {
            		std::cout << "Ruta productos.txt: ";
            		std::getline(std::cin, rutaProductos);
            		std::cout << "Ruta pedidos.txt: ";
            		std::getline(std::cin, rutaPedidos);
            		std::cout << "Ruta reporte.txt (Enter para 'reporte.txt'): ";
            		std::string repIngresado;
            		std::getline(std::cin, repIngresado);
            		if (!repIngresado.empty()) {
                		rutaReporte = repIngresado;
            		}
        	} else {
            		std::cout << "Opcion fuera de rango.\n";
            		continue;
        	}

        	if (opcion >= 1 && opcion <= 3) {
            		rutaProductos = carpeta + "/productos.txt";
            		rutaPedidos = carpeta + "/pedidos.txt";
            		rutaReporte = carpeta + "/reporte.txt";
        	}

        	ejecutarConjunto(rutaProductos, rutaPedidos, rutaReporte);
    	}

    	return 0;
}
