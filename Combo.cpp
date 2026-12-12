#include "Combo.h"

Combo::Combo(const std::string& codigo, const std::string& nombre) : Item(codigo, nombre), n(0) {
    	for (int i = 0; i < MAX_PARTES; ++i) {
        	partes[i] = nullptr;
        	cantidades[i] = 0;
    	}
}

bool Combo::agregar(Item* item, int cant) {
    	if (item == nullptr || cant <= 0 || n >= MAX_PARTES) return false;
    	partes[n] = item;
    	cantidades[n] = cant;
    	++n;
    	return true;
}

int Combo::getNumPartes() const {
    	return n;
}

Item* Combo::getParte(int indice) const {
    	if (indice < 0 || indice >= n) return nullptr;
    	return partes[indice];
}

int Combo::getCantidad(int indice) const {
    	if (indice < 0 || indice >= n) return 0;
    	return cantidades[indice];
}

Dinero Combo::precio() const {
    	Dinero suma;
    	for (int i = 0; i < n; ++i) {
        	if (partes[i] != nullptr) suma = suma + (partes[i]->precio() * cantidades[i]);
    	}
    	return suma.porcentaje(90);
}

int Combo::disponibles() const {
    	if (n <= 0) return 0;

    	int minCombos = -1;
    	for (int i = 0; i < n; ++i) {
        	if (partes[i] == nullptr || cantidades[i] <= 0) return 0;
        	int dispParte = partes[i]->disponibles();
        	int posibles = dispParte / cantidades[i];
        	if (minCombos == -1 || posibles < minCombos) minCombos = posibles;
    	}

    	return (minCombos < 0) ? 0 : minCombos;
}

void Combo::agregarDemanda(int* demanda, int cant) const {
    	if (demanda == nullptr || cant <= 0) return;
    	for (int i = 0; i < n; ++i) {
        	if (partes[i] != nullptr && cantidades[i] > 0) partes[i]->agregarDemanda(demanda, cantidades[i] * cant);
    	}
}

bool Combo::esCombo() const {
    	return true;
}

bool Combo::estaVencido() const {
    	return false;
}

void Combo::registrarVenta(int) {
    	// Un combo no acumula stock ni ventas propias
}

int Combo::getStockActual() const {
    	return -1;
}

int Combo::getUnidadesVendidas() const {
    	return 0;
}
