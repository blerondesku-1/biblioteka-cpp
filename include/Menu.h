#pragma once

#include <string>

#include "Anetaret.h"
#include "Huazimet.h"
#include "Katalogu.h"
#include "Ruajtja.h"

class Menu {
public:
    explicit Menu(const std::string& dosjaTeDhenave);

    // Shfaq menunë derisa përdoruesi zgjedh daljen ose hyrja mbaron.
    void nis();

private:
    void ekzekuto(int zgjedhja);
    void shfaqLibrat(const std::vector<Libri>& librat) const;
    void shfaqAnetaret() const;
    void shfaqHuazimet(const std::vector<Huazimi>& huazimet) const;

    Katalogu katalogu_;
    RegjistriAnetareve anetaret_;
    SherbimiHuazimeve huazimet_;
    Ruajtja ruajtja_;
};
