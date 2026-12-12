#include "Item.h"

Item::Item(const std::string& codigo, const std::string& nombre) : codigo(codigo), nombre(nombre) {}

std::string Item::getCodigo() const {
    	return codigo;
}

std::string Item::getNombre() const {
    	return nombre;
}
