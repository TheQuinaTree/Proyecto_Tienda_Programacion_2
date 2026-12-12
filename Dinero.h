#ifndef DINERO_H
#define DINERO_H

#include <iostream>
#include <string>

class Dinero {
	private:
    		long long cent;

	public:
    		Dinero();
    		explicit Dinero(long long centimos);

    		static Dinero desdeTexto(const std::string& s);

    		long long getCentimos() const;
    		Dinero porcentaje(int pct) const;

    		Dinero operator+(const Dinero& otro) const;
    		Dinero operator*(int k) const;
    		bool operator==(const Dinero& otro) const;
    		bool operator<(const Dinero& otro) const;
};

Dinero operator*(int k, const Dinero& d);
std::ostream& operator<<(std::ostream& os, const Dinero& d);

#endif // DINERO_H
