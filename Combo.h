#ifndef COMBO_H
#define COMBO_H

#include "Item.h"

const int MAX_PARTES = 10;

class Combo : public Item {
	private:
    		Item* partes[MAX_PARTES];
    		int cantidades[MAX_PARTES];
    		int n;

	public:
    		Combo(const std::string& codigo, const std::string& nombre);
    		virtual ~Combo() = default;

    		bool agregar(Item* item, int cant);

    		int getNumPartes() const;
    		Item* getParte(int indice) const;
    		int getCantidad(int indice) const;

    		virtual Dinero precio() const override;
    		virtual int disponibles() const override;
    		virtual void agregarDemanda(int* demanda, int cant) const override;

    		virtual bool esCombo() const override;
    		virtual bool estaVencido() const override;
    		virtual void registrarVenta(int cant) override;
    		virtual int getStockActual() const override;
    		virtual int getUnidadesVendidas() const override;
};

#endif // COMBO_H
