#include "Perecible.h"

Perecible::Perecible(const std::string& codigo, const std::string& nombre, const Dinero& base, int stock, int dias, int indiceCatalogo) : Producto(codigo, nombre, base, stock, indiceCatalogo), dias(dias) {}

int Perecible::getDias() const {
    	return dias;
}

bool Perecible::vencido() const {
    	return dias <= 0;
}

Dinero Perecible::precio() const {
    	if (dias <= 0) return Dinero(0);
    	if (dias <= 2) return base.porcentaje(50);
    	if (dias <= 5) return base.porcentaje(80);
    	return base;
}
