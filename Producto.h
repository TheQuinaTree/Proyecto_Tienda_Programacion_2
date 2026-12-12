#ifndef PRODUCTO_H
#define PRODUCTO_H

#include "Item.h"

class Producto : public Item {
	protected:
    		Dinero base;
    		int stock;
    		int vendidos;
    		int indiceCatalogo;

	public:
    		Producto(const std::string& codigo, const std::string& nombre, const Dinero& base, int stock, int indiceCatalogo = -1);
    		virtual ~Producto() = default;

    		Dinero getBase() const;
    		int getStock() const;
    		int getVendidos() const;
    		int getIndiceCatalogo() const;

    		virtual bool vencido() const;
    		void vender(int k);

    		virtual Dinero precio() const override;
    		virtual int disponibles() const override;
    		virtual void agregarDemanda(int* demanda, int cant) const override;

    		virtual bool esCombo() const override;
    		virtual bool estaVencido() const override;
    		virtual void registrarVenta(int cant) override;
    		virtual int getStockActual() const override;
    		virtual int getUnidadesVendidas() const override;
};

#endif // PRODUCTO_H
