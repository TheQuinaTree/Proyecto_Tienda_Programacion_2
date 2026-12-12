#include "Dinero.h"

Dinero::Dinero() : cent(0) {}

Dinero::Dinero(long long centimos) : cent(centimos) {}

Dinero Dinero::desdeTexto(const std::string& s) {
    long long soles = 0;
    long long centimos = 0;
    int digitosDecimales = 0;
    bool despuesDePunto = false;

    for (size_t i = 0; i < s.size(); ++i) {
        char c = s[i];
        if (c == '.') {
            despuesDePunto = true;
        } else if (c >= '0' && c <= '9') {
            int digito = c - '0';
            if (!despuesDePunto) {
                soles = soles * 10 + digito;
            } else if (digitosDecimales < 2) {
                centimos = centimos * 10 + digito;
                digitosDecimales++;
            }
        }
    }

    if (digitosDecimales == 1) {
        centimos *= 10;
    }

    return Dinero(soles * 100 + centimos);
}

long long Dinero::getCentimos() const {
    return cent;
}

Dinero Dinero::porcentaje(int pct) const {
    // La división entera descarta automáticamente las fracciones de céntimo
    return Dinero((cent * pct) / 100);
}

Dinero Dinero::operator+(const Dinero& otro) const {
    return Dinero(cent + otro.cent);
}

Dinero Dinero::operator*(int k) const {
    return Dinero(cent * k);
}

bool Dinero::operator==(const Dinero& otro) const {
    return cent == otro.cent;
}

bool Dinero::operator<(const Dinero& otro) const {
    return cent < otro.cent;
}

Dinero operator*(int k, const Dinero& d) {
    return d * k;
}

std::ostream& operator<<(std::ostream& os, const Dinero& d) {
    long long c = d.getCentimos();
    long long soles = c / 100;
    long long centimos = c % 100;
    if (centimos < 0) {
        centimos = -centimos;
    }

    os << soles << '.';
    if (centimos < 10) {
        os << '0';
    }
    os << centimos;
    return os;
}
