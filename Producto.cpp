#include "Producto.h"

Producto::Producto(const std::string& codigo, const std::string& nombre, const Dinero& base, int stock, int indiceCatalogo): Item(codigo, nombre), base(base), stock(stock), vendidos(0), indiceCatalogo(indiceCatalogo) {}

Dinero Producto::getBase() const {
    	return base;
}

int Producto::getStock() const {
    	return stock;
}

int Producto::getVendidos() const {
    	return vendidos;
}

int Producto::getIndiceCatalogo() const {
    	return indiceCatalogo;
}

bool Producto::vencido() const {
    	return false;
}

void Producto::vender(int k) {
    	if (k <= 0) return;
    	if (k > stock) k = stock;
    	stock -= k;
    	vendidos += k;
}

Dinero Producto::precio() const {
    	return base;
}

int Producto::disponibles() const {
    	if (vencido()) return 0;
    	return stock;
}

void Producto::agregarDemanda(int* demanda, int cant) const {
    	if (demanda != nullptr && indiceCatalogo >= 0 && cant > 0) demanda[indiceCatalogo] += cant;
}

bool Producto::esCombo() const {
    	return false;
}

bool Producto::estaVencido() const {
    	return vencido();
}

void Producto::registrarVenta(int cant) {
    	vender(cant);
}

int Producto::getStockActual() const {
    	return stock;
}

int Producto::getUnidadesVendidas() const {
    	return vendidos;
}
