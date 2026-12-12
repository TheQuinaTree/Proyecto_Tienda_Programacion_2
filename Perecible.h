#ifndef PERECIBLE_H
#define PERECIBLE_H

#include "Producto.h"

class Perecible : public Producto {
	private:
    		int dias;

	public:
    		Perecible(const std::string& codigo, const std::string& nombre, const Dinero& base, int stock, int dias, int indiceCatalogo = -1);

    	virtual ~Perecible() = default;

    	int getDias() const;

    	virtual bool vencido() const override;
    	virtual Dinero precio() const override;
};

#endif // PERECIBLE_H
