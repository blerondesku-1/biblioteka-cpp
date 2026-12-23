#include <stdexcept>

#include "Katalogu.h"
#include "testim.h"

int main() {
    Katalogu katalogu;
    const int id = katalogu.shto(" Lahuta e Malcis ", "Gjergj Fishta", 1937, 1);

    KONTROLLO(katalogu.gjej(id) != nullptr);
    KONTROLLO(katalogu.gjej(id)->titulli == "Lahuta e Malcis");
    KONTROLLO(katalogu.gjej(99) == nullptr);

    KONTROLLO(katalogu.kerko("FISHTA").size() == 1);
    KONTROLLO(katalogu.kerko("lahuta").size() == 1);
    KONTROLLO(katalogu.kerko("kadare").empty());

    KONTROLLO_GABIM(katalogu.shto("", "Autori", 2000, 1), std::invalid_argument);
    KONTROLLO_GABIM(katalogu.shto("Titulli", "Autori", 2000, 0), std::invalid_argument);
    KONTROLLO_GABIM(katalogu.shto("Titulli", "Autori", 0, 1), std::invalid_argument);

    katalogu.merrKopje(id);
    KONTROLLO(katalogu.gjej(id)->teLira == 0);
    KONTROLLO_GABIM(katalogu.merrKopje(id), std::logic_error);
    KONTROLLO_GABIM(katalogu.fshi(id), std::logic_error);

    katalogu.ktheKopje(id);
    KONTROLLO_GABIM(katalogu.ktheKopje(id), std::logic_error);
    katalogu.fshi(id);
    KONTROLLO(katalogu.lista().empty());

    return perfundo();
}
