#include <stdexcept>

#include "Anetaret.h"
#include "testim.h"

int main() {
    KONTROLLO(emailValid("ana@example.com"));
    KONTROLLO(!emailValid("ana"));
    KONTROLLO(!emailValid("@example.com"));
    KONTROLLO(!emailValid("ana@.com"));
    KONTROLLO(!emailValid("ana@example."));
    KONTROLLO(!emailValid("ana@@example.com"));

    RegjistriAnetareve regjistri;
    const int ana = regjistri.shto(" Ana Test ", "Ana@Example.com");
    KONTROLLO(regjistri.gjej(ana)->emri == "Ana Test");
    KONTROLLO(regjistri.gjej(ana)->email == "ana@example.com");

    KONTROLLO_GABIM(regjistri.shto("Tjeter", "ANA@example.com"), std::invalid_argument);
    KONTROLLO_GABIM(regjistri.shto("", "bora@example.com"), std::invalid_argument);

    const int bora = regjistri.shto("Bora Test", "bora@example.com");
    KONTROLLO(bora != ana);
    KONTROLLO(regjistri.kerko("BORA").size() == 1);

    regjistri.fshi(ana);
    KONTROLLO(regjistri.gjej(ana) == nullptr);
    KONTROLLO_GABIM(regjistri.fshi(ana), std::invalid_argument);

    return perfundo();
}
