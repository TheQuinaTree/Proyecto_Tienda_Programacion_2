#ifndef ITEM_H
#define ITEM_H

#include <string>
#include "Dinero.h"

class Item {
	protected:
    		std::string codigo;
    		std::string nombre;

	public:
    		Item(const std::string& codigo, const std::string& nombre);
    		virtual ~Item() = default;

    		std::string getCodigo() const;
    		std::string getNombre() const;

    		virtual Dinero precio() const = 0;
    		virtual int disponibles() const = 0;
    		virtual void agregarDemanda(int* demanda, int cant) const = 0;

    		virtual bool esCombo() const = 0;
	    	virtual bool estaVencido() const = 0;
    		virtual void registrarVenta(int cant) = 0;
    		virtual int getStockActual() const = 0;
    		virtual int getUnidadesVendidas() const = 0;
};

#endif // ITEM_H
