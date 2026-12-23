#pragma once

#include <string>
#include <vector>

#include "Anetaret.h"
#include "Huazimet.h"
#include "Katalogu.h"

// Ruan dhe lexon të dhënat në tre skedarë CSV brenda një dosjeje.
class Ruajtja {
public:
    explicit Ruajtja(std::string dosja) : dosja_(std::move(dosja)) {}

    void ruaj(const Katalogu& katalogu, const RegjistriAnetareve& anetaret,
              const SherbimiHuazimeve& huazimet) const;

    // Skedarët që mungojnë trajtohen si bosh (nisja e parë e programit).
    void ngarko(Katalogu& katalogu, RegjistriAnetareve& anetaret,
                SherbimiHuazimeve& huazimet) const;

private:
    std::string dosja_;
};

// Fushat me presje ose thonjëza shkruhen brenda thonjëzave.
std::string fushaCsv(const std::string& vlera);
std::vector<std::string> ndajCsv(const std::string& rreshti);
