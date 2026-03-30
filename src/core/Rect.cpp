#include "Rect.h"
#include <cassert>
#include <iostream>

using namespace std;

Rect::Rect() : x(0.f), y(0.f), width(0.f), height(0.f) {}

Rect::Rect(const float newX, const float newY, const float newW, const float newH) : x(newX), y(newY){
    assert(newW >= 0.f);
    assert(newH >= 0.f);

    width = newW;
    height = newH;
}

bool Rect::intersects(const Rect& other) const {
    return !(x + width <= other.x ||
             y + height <= other.y ||
             other.x + other.width <= x ||
             other.y + other.height <= y);
}

void Rect::testRegression() {

    cout << "[DEBUT] - Test de regression sur la structure Rect." << endl;

    // Aucune précondition stricte n'est testée pour Rect :
    // cette structure est un utilitaire générique de géométrie.
    // Les tests portent ici sur les postconditions des constructeurs
    // et de la méthode intersects().

    // =========================================================
    // TEST 1 : constructeur par défaut
    // Postconditions attendues :
    // - x vaut 0.f
    // - y vaut 0.f
    // - width vaut 0.f
    // - height vaut 0.f
    // =========================================================
    {
        Rect r;

        assert(r.x == 0.f);
        assert(r.y == 0.f);
        assert(r.width == 0.f);
        assert(r.height == 0.f);

        cout << "[TEST 1] - Aucune erreur detectee lors de l'appel au constructeur par defaut." << endl;
    }

    // =========================================================
    // TEST 2 : constructeur paramétré
    // Postconditions attendues :
    // - les quatre attributs prennent les valeurs passées en paramètre
    // =========================================================
    {
        Rect r(10.f, 20.f, 30.f, 40.f);

        assert(r.x == 10.f);
        assert(r.y == 20.f);
        assert(r.width == 30.f);
        assert(r.height == 40.f);

        cout << "[TEST 2] - Aucune erreur detectee lors de l'appel au constructeur parametre." << endl;
    }

    // =========================================================
    // TEST 3 : intersects() avec recouvrement
    // Postconditions attendues :
    // - la méthode renvoie true si les deux rectangles se recouvrent
    // =========================================================
    {
        Rect r1(0.f, 0.f, 10.f, 10.f);
        Rect r2(5.f, 5.f, 10.f, 10.f);

        assert(r1.intersects(r2) == true);
        assert(r2.intersects(r1) == true);

        cout << "[TEST 3] - Aucune erreur detectee lors de l'appel a intersects() avec deux rectangles en recouvrement." << endl;
    }

    // =========================================================
    // TEST 4 : intersects() sans recouvrement
    // Postconditions attendues :
    // - la méthode renvoie false si les deux rectangles sont séparés
    // =========================================================
    {
        Rect r1(0.f, 0.f, 10.f, 10.f);
        Rect r2(20.f, 20.f, 5.f, 5.f);

        assert(r1.intersects(r2) == false);
        assert(r2.intersects(r1) == false);

        cout << "[TEST 4] - Aucune erreur detectee lors de l'appel a intersects() avec deux rectangles separes." << endl;
    }

    // =========================================================
    // TEST 5 : intersects() avec contact par le bord
    // Postconditions attendues :
    // - la méthode renvoie false si les deux rectangles se touchent
    //   exactement par le bord sans recouvrement
    // =========================================================
    {
        Rect r1(0.f, 0.f, 10.f, 10.f);
        Rect r2(10.f, 0.f, 5.f, 5.f);

        assert(r1.intersects(r2) == false);
        assert(r2.intersects(r1) == false);

        cout << "[TEST 5] - Aucune erreur detectee lors de l'appel a intersects() avec deux rectangles dont seuls les bords se touchent." << endl;
    }

    // =========================================================
    // TEST 6 : intersects() avec un rectangle contenu dans un autre
    // Postconditions attendues :
    // - la méthode renvoie true si un rectangle est entièrement contenu dans l'autre
    // =========================================================
    {
        Rect r1(0.f, 0.f, 20.f, 20.f);
        Rect r2(5.f, 5.f, 2.f, 2.f);

        assert(r1.intersects(r2) == true);
        assert(r2.intersects(r1) == true);

        cout << "[TEST 6] - Aucune erreur detectee lors de l'appel a intersects() avec inclusion complete." << endl;
    }

    cout << "[FIN] - Test de regression sur Rect : OK !" << endl;
}