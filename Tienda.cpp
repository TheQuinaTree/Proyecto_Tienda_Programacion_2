#include "Tienda.h"

Tienda::Tienda() : nItems(0), ingresos() {
    	for (int i = 0; i < MAX_ITEMS; ++i) items[i] = nullptr;
}

Tienda::~Tienda() {
    	for (int i = 0; i < nItems; ++i) {
        	delete items[i];
        	items[i] = nullptr;
    	}
    	nItems = 0;
}

int Tienda::buscarIndice(const std::string& codigo) const {
    	for (int i = 0; i < nItems; ++i) {
        	if (items[i] != nullptr && items[i]->getCodigo() == codigo) return i;
    	}
    	return -1;
}

void Tienda::emitir(std::ofstream& rep, const std::string& texto) const {
    	rep << texto;
    	std::cout << texto;
}

bool Tienda::cargar(const std::string& archivo) {
    	std::ifstream in(archivo.c_str());
    	if (!in.is_open()) {
        	std::cerr << "Error: no se pudo abrir el archivo " << archivo << "\n";
        	return false;
    	}

    	for (int i = 0; i < nItems; ++i) {
        	delete items[i];
        	items[i] = nullptr;
    	}
    	nItems = 0;
    	ingresos = Dinero();

    	std::string tipo;
    	while (in >> tipo) {
        	if (nItems >= MAX_ITEMS) break;

        	if (tipo == "PRODUCTO") {
            		std::string cod, nom, precioStr;
            		int stock;
            		if (!(in >> cod >> nom >> precioStr >> stock)) break;
            		Dinero precioBase = Dinero::desdeTexto(precioStr);
            		items[nItems] = new Producto(cod, nom, precioBase, stock, nItems);
            		++nItems;
        	} else if (tipo == "PERECIBLE") {
            		std::string cod, nom, precioStr;
            		int stock, dias;
            		if (!(in >> cod >> nom >> precioStr >> stock >> dias)) break;
            		Dinero precioBase = Dinero::desdeTexto(precioStr);
            		items[nItems] = new Perecible(cod, nom, precioBase, stock, dias, nItems);
            		++nItems;
        	} else if (tipo == "COMBO") {
            		std::string cod, nom;
            		int nPartes;
            		if (!(in >> cod >> nom >> nPartes)) break;
            		Combo* combo = new Combo(cod, nom);
            		for (int i = 0; i < nPartes; ++i) {
                		std::string codParte;
                		int cantParte;
                		if (!(in >> codParte >> cantParte)) break;
                		int idxParte = buscarIndice(codParte);
                		if (idxParte >= 0) combo->agregar(items[idxParte], cantParte);
            		}
            		items[nItems] = combo;
            		++nItems;
        	}
    	}

    	in.close();
    	return true;
}

void Tienda::procesarPedidoDesdeFlujo(std::ifstream& in, const std::string& cliente, int k, int numeroPedido, std::ofstream& rep) {
    	std::string* codLinea = (k > 0) ? new std::string[k] : nullptr;
    	int* cantLinea = (k > 0) ? new int[k] : nullptr;
    	int leidas = 0;
    	for (int i = 0; i < k; ++i) {
        	if (in >> codLinea[i] >> cantLinea[i]) ++leidas;
		else break;
    	}

    	// 1. Verificar códigos inexistentes en el orden en que aparecen en el pedido
    	std::string motivoError = "";
    	for (int i = 0; i < leidas; ++i) {
        	if (buscarIndice(codLinea[i]) == -1) {
            		motivoError = "no existe " + codLinea[i];
            		break;
        	}
    	}

    	int* demanda = (nItems > 0) ? new int[nItems] : nullptr;
    	for (int i = 0; i < nItems; ++i) demanda[i] = 0;

    	if (motivoError.empty()) {
        	for (int i = 0; i < leidas; ++i) {
            		int idx = buscarIndice(codLinea[i]);
            		if (idx >= 0 && items[idx] != nullptr) items[idx]->agregarDemanda(demanda, cantLinea[i]);
        	}

        	// 2. Verificar perecibles vencidos en el orden de productos.txt
        	for (int i = 0; i < nItems; ++i) {
            		if (demanda[i] > 0 && items[i] != nullptr && !items[i]->esCombo() && items[i]->estaVencido()) {
                		motivoError = "vencido " + items[i]->getCodigo();
                		break;
            		}
        	}
    	}

    	if (motivoError.empty()) {
        	// 3. Verificar stock suficiente en el orden de productos.txt
        	for (int i = 0; i < nItems; ++i) {
            		if (demanda[i] > 0 && items[i] != nullptr && !items[i]->esCombo()) {
                		if (demanda[i] > items[i]->disponibles()) {
                    			motivoError = "sin stock " + items[i]->getCodigo();
                    			break;
                		}
            		}
        	}
    	}

    	if (!motivoError.empty()) {
        	emitir(rep, "Pedido " + std::to_string(numeroPedido) + " (" + cliente + "): RECHAZADO " + motivoError + "\n");
    	} else {
        	Dinero totalPedido;
        	for (int i = 0; i < leidas; ++i) {
            		int idx = buscarIndice(codLinea[i]);
            		if (idx >= 0 && items[idx] != nullptr) {
                		totalPedido = totalPedido + (items[idx]->precio() * cantLinea[i]);
            		}
        	}

        	for (int i = 0; i < nItems; ++i) {
            		if (demanda[i] > 0 && items[i] != nullptr && !items[i]->esCombo()) items[i]->registrarVenta(demanda[i]);
        	}

        	ingresos = ingresos + totalPedido;
        	emitir(rep, "Pedido " + std::to_string(numeroPedido) + " (" + cliente + "): ATENDIDO S/ ");
        	rep << totalPedido << "\n";
        	std::cout << totalPedido << "\n";
    	}

    	delete[] demanda;
    	delete[] cantLinea;
    	delete[] codLinea;
}

void Tienda::escribirReporteFinal(std::ofstream& rep) const {
    	emitir(rep, "Ingresos: S/ ");
    	rep << ingresos << "\n";
    	std::cout << ingresos << "\n";

    	// Mas vendidos: solo productos base con unidades vendidas > 0
    	int maxVendidos = (nItems > 0) ? nItems : 1;
    	int* idxVendidos = new int[maxVendidos];
    	int nVendidos = 0;

    	for (int i = 0; i < nItems; ++i) {
        	if (items[i] != nullptr && !items[i]->esCombo() && items[i]->getUnidadesVendidas() > 0) idxVendidos[nVendidos++] = i;
    	}

    	// Ordenación propia (Insertion Sort): mayor a menor vendidos; empate por código ascendente
    	for (int i = 1; i < nVendidos; ++i) {
        	int actual = idxVendidos[i];
        	int j = i - 1;
        	while (j >= 0) {
            		Item* itActual = items[actual];
            		Item* itPrev = items[idxVendidos[j]];
            		bool debeIrAntes = false;
            		if (itActual->getUnidadesVendidas() != itPrev->getUnidadesVendidas()) {
                		debeIrAntes = itActual->getUnidadesVendidas() > itPrev->getUnidadesVendidas();
            		} else {
                		debeIrAntes = itActual->getCodigo() < itPrev->getCodigo();
            		}
            		if (debeIrAntes) {
                		idxVendidos[j + 1] = idxVendidos[j];
                		--j;
            		} else {
                		break;
            		}
        	}
        	idxVendidos[j + 1] = actual;
    	}

    	emitir(rep, "Mas vendidos\n");
    	if (nVendidos == 0) {
        	emitir(rep, "ninguno\n");
    	} else {
        	for (int i = 0; i < nVendidos; ++i) {
            		Item* p = items[idxVendidos[i]];
            		emitir(rep, std::to_string(i + 1) + ". " + p->getNombre() + " " + std::to_string(p->getUnidadesVendidas()) + "\n");
        	}
    	}
    	delete[] idxVendidos;

    	// Agotados: productos con stock == 0 en el orden de productos.txt
    	emitir(rep, "Agotados\n");
    	bool hayAgotados = false;
    	for (int i = 0; i < nItems; ++i) {
        	if (items[i] != nullptr && !items[i]->esCombo() && items[i]->getStockActual() == 0) {
            		emitir(rep, items[i]->getCodigo() + " " + items[i]->getNombre() + "\n");
            		hayAgotados = true;
        	}
    	}
    	if (!hayAgotados) emitir(rep, "ninguno\n");

    	// Combos: en el orden de productos.txt
    	emitir(rep, "Combos\n");
    	bool hayCombos = false;
    	for (int i = 0; i < nItems; ++i) {
        	if (items[i] != nullptr && items[i]->esCombo()) {
            		emitir(rep, items[i]->getCodigo() + " " + items[i]->getNombre() + " S/ ");
            		rep << items[i]->precio();
            		std::cout << items[i]->precio();
            		emitir(rep, " disponibles=" + std::to_string(items[i]->disponibles()) + "\n");
            		hayCombos = true;
        	}
    	}
    	if (!hayCombos) {
        	emitir(rep, "ninguno\n");
    	}
}

void Tienda::procesarPedidos(const std::string& archivo, const std::string& archivoReporte) {
    	std::ifstream in(archivo.c_str());
    	if (!in.is_open()) {
        	std::cerr << "Error: no se pudo abrir el archivo " << archivo << "\n";
        	return;
    	}

    	std::ofstream rep(archivoReporte.c_str());
    	if (!rep.is_open()) {
        	std::cerr << "Error: no se pudo crear el archivo " << archivoReporte << "\n";
        	in.close();
        	return;
    	}

    	std::string etiqueta;
    	int numeroPedido = 0;
    	while (in >> etiqueta) {
        	if (etiqueta == "PEDIDO") {
            		std::string cliente;
            		int k;
            		if (!(in >> cliente >> k) || k < 0) {
                		break;
            		}
            		++numeroPedido;
            		procesarPedidoDesdeFlujo(in, cliente, k, numeroPedido, rep);
        	}
    	}

    	escribirReporteFinal(rep);

    	rep.close();
    	in.close();
}

void Tienda::reporteFinal(const std::string& archivoReporte) const {
    	std::ofstream rep(archivoReporte.c_str());
    	if (!rep.is_open()) {
        	std::cerr << "Error: no se pudo crear el archivo " << archivoReporte << "\n";
        	return;
    	}
    	escribirReporteFinal(rep);
    	rep.close();
}
