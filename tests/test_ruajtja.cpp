#include <filesystem>
#include <fstream>
#include <stdexcept>

#include "Ruajtja.h"
#include "testim.h"

int main() {
    KONTROLLO(fushaCsv("a,\"b\"") == "\"a,\"\"b\"\"\"");
    KONTROLLO(ndajCsv("1,\"a,\"\"b\"\"\",").size() == 3);
    KONTROLLO(ndajCsv("1,\"a,\"\"b\"\"\",")[1] == "a,\"b\"");

    const auto dosja = std::filesystem::temp_directory_path() / "biblioteka_test_ruajtja";
    std::filesystem::remove_all(dosja);
    const Ruajtja ruajtja(dosja.string());

    {
        Katalogu katalogu;
        RegjistriAnetareve anetaret;
        SherbimiHuazimeve huazimet(katalogu, anetaret);
        ruajtja.ngarko(katalogu, anetaret, huazimet);  // dosja ende nuk ekziston
        KONTROLLO(katalogu.lista().empty());

        const int libri = katalogu.shto("Titull, me \"presje\"", "Autori Ë", 1999, 2);
        const int ana = anetaret.shto("Ana Test", "ana@example.com");
        huazimet.huazo(libri, ana, 50);
        ruajtja.ruaj(katalogu, anetaret, huazimet);
    }
    {
        Katalogu katalogu;
        RegjistriAnetareve anetaret;
        SherbimiHuazimeve huazimet(katalogu, anetaret);
        ruajtja.ngarko(katalogu, anetaret, huazimet);
        KONTROLLO(katalogu.gjej(1)->titulli == "Titull, me \"presje\"");
        KONTROLLO(katalogu.gjej(1)->teLira == 1);
        KONTROLLO(anetaret.lista().size() == 1);
        KONTROLLO(huazimet.aktive().size() == 1);
        KONTROLLO(huazimet.kthe(1, 60) == 0);
    }
    {
        std::ofstream(dosja / "librat.csv") << "jo-numer,x,y,2000,1,1\n";
        Katalogu katalogu;
        RegjistriAnetareve anetaret;
        SherbimiHuazimeve huazimet(katalogu, anetaret);
        KONTROLLO_GABIM(ruajtja.ngarko(katalogu, anetaret, huazimet), std::runtime_error);
    }

    std::filesystem::remove_all(dosja);
    return perfundo();
}
