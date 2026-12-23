#pragma once

#include <vector>

#include "Anetaret.h"
#include "Katalogu.h"

struct Huazimi {
    int id = 0;
    int idLibri = 0;
    int idAnetari = 0;
    int ditaHuazimit = 0;
    int afati = 0;
    bool kthyer = false;
};

class SherbimiHuazimeve {
public:
    static constexpr int DITET_E_HUAZIMIT = 14;
    static constexpr int MAKS_HUAZIME = 3;
    static constexpr int GJOBA_CENT_PER_DITE = 20;

    SherbimiHuazimeve(Katalogu& katalogu, RegjistriAnetareve& anetaret)
        : katalogu_(katalogu), anetaret_(anetaret) {}

    // Huazon një kopje dhe kthen ID-në e huazimit.
    int huazo(int idLibri, int idAnetari, int dita);

    // Kthen librin dhe jep gjobën në cent (0 kur nuk ka vonesë).
    int kthe(int idHuazimi, int dita);

    std::vector<Huazimi> aktive() const;
    std::vector<Huazimi> meVonese(int dita) const;

    // Fshin anëtarin vetëm kur nuk ka huazime aktive.
    void fshiAnetarin(int idAnetari);

    // Rikthen një huazim të ruajtur më parë, pa ndryshuar kopjet e lira.
    void rikthe(const Huazimi& huazimi);

    const std::vector<Huazimi>& lista() const { return huazimet_; }

private:
    int numriAktive(int idAnetari) const;

    Katalogu& katalogu_;
    RegjistriAnetareve& anetaret_;
    std::vector<Huazimi> huazimet_;
    int idTjeter_ = 1;
};
