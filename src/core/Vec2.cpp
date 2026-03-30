#include "Vec2.h"
#include <cassert>
#include <iostream>

using namespace std;

// Aucune précondition stricte n'est testée pour Vec2 :
// les composantes d'un vecteur peuvent être
// positives, nulles ou négatives selon le contexte.

Vec2::Vec2() : x(0.f), y(0.f) {}

Vec2::Vec2(const float newX, const float newY) : x(newX), y(newY) {}

bool Vec2::operator==(const Vec2& otherVec) const {
    return x == otherVec.x && y == otherVec.y;
}

Vec2& Vec2::operator+=(const Vec2& otherVec) {
    x += otherVec.x;
    y += otherVec.y;
    return *this;
}

void Vec2::testRegression() {

    cout << "[DEBUT] - Test de regression sur la structure Vec2." << endl;

    // =========================================================
    // TEST 1 : constructeur par défaut
    // Postconditions attendues :
    // - x vaut 0.f
    // - y vaut 0.f
    // =========================================================
    {
        Vec2 v;

        assert(v.x == 0.f);
        assert(v.y == 0.f);

        cout << "[TEST 1] - Aucune erreur detectee lors de l'appel au constructeur par defaut." << endl;
    }

    // =========================================================
    // TEST 2 : constructeur paramétré
    // Postconditions attendues :
    // - x prend la valeur newX
    // - y prend la valeur newY
    // =========================================================
    {
        Vec2 v(3.f, -2.f);

        assert(v.x == 3.f);
        assert(v.y == -2.f);

        cout << "[TEST 2] - Aucune erreur detectee lors de l'appel au constructeur parametre." << endl;
    }

    // =========================================================
    // TEST 3 : operator==
    // Postconditions attendues :
    // - renvoie true si les deux composantes sont égales
    // - renvoie false si au moins une composante diffère
    // =========================================================
    {
        Vec2 v1(1.f, 2.f);
        Vec2 v2(1.f, 2.f);
        Vec2 v3(1.f, 3.f);
        Vec2 v4(4.f, 2.f);

        assert((v1 == v2) == true);
        assert((v1 == v3) == false);
        assert((v1 == v4) == false);

        cout << "[TEST 3] - Aucune erreur detectee lors de l'appel a operator==." << endl;
    }

    // =========================================================
    // TEST 4 : operator+=
    // Postconditions attendues :
    // - x est incrémenté de otherVec.x
    // - y est incrémenté de otherVec.y
    // - la référence renvoyée désigne bien le vecteur modifié
    // =========================================================
    {
        Vec2 v1(2.f, 3.f);
        Vec2 v2(4.f, -1.f);

        Vec2& result = (v1 += v2);

        assert(v1.x == 6.f);
        assert(v1.y == 2.f);

        assert(&result == &v1);
        assert(result.x == 6.f);
        assert(result.y == 2.f);

        cout << "[TEST 4] - Aucune erreur detectee lors de l'appel a operator+=." << endl;
    }

    cout << "[FIN] - Test de regression sur Vec2 : OK !" << endl;
}