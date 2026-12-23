#include "Menu.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>

#include "Data.h"
#include "Teksti.h"

namespace {

struct FundiHyrjes {};

std::string lexoTekst(const std::string& pyetja) {
    std::cout << pyetja;
    std::string rreshti;
    if (!std::getline(std::cin, rreshti)) throw FundiHyrjes{};
    return shkurto(rreshti);
}

int lexoNumer(const std::string& pyetja) {
    while (true) {
        const std::string teksti = lexoTekst(pyetja);
        try {
            std::size_t lexuar = 0;
            const int numri = std::stoi(teksti, &lexuar);
            if (lexuar == teksti.size()) return numri;
        } catch (const std::exception&) {
            // Vazhdon te mesazhi më poshtë.
        }
        std::cout << "Ju lutem shkruani një numër të plotë.\n";
    }
}

void shfaqOpsionet() {
    std::cout << "\n===== BIBLIOTEKA =====\n"
                 " 1. Shto libër\n"
                 " 2. Lista e librave\n"
                 " 3. Kërko libër\n"
                 " 4. Fshi libër\n"
                 " 5. Regjistro anëtar\n"
                 " 6. Lista e anëtarëve\n"
                 " 7. Fshi anëtar\n"
                 " 8. Huazo libër\n"
                 " 9. Kthe libër\n"
                 "10. Huazimet aktive\n"
                 "11. Huazimet me vonesë\n"
                 " 0. Dil\n";
}

}  // namespace

Menu::Menu(const std::string& dosjaTeDhenave)
    : huazimet_(katalogu_, anetaret_), ruajtja_(dosjaTeDhenave) {
    ruajtja_.ngarko(katalogu_, anetaret_, huazimet_);
}

void Menu::nis() {
    try {
        while (true) {
            shfaqOpsionet();
            const int zgjedhja = lexoNumer("Zgjedhja: ");
            if (zgjedhja == 0) break;
            try {
                ekzekuto(zgjedhja);
                ruajtja_.ruaj(katalogu_, anetaret_, huazimet_);
            } catch (const std::exception& gabimi) {
                std::cout << "Gabim: " << gabimi.what() << '\n';
            }
        }
    } catch (const FundiHyrjes&) {
        std::cout << '\n';
    }
    std::cout << "Mirupafshim!\n";
}

void Menu::ekzekuto(int zgjedhja) {
    switch (zgjedhja) {
        case 1: {
            const std::string titulli = lexoTekst("Titulli: ");
            const std::string autori = lexoTekst("Autori: ");
            const int viti = lexoNumer("Viti i botimit: ");
            const int kopje = lexoNumer("Numri i kopjeve: ");
            std::cout << "Libri u shtua me ID " << katalogu_.shto(titulli, autori, viti, kopje)
                      << ".\n";
            break;
        }
        case 2:
            shfaqLibrat(katalogu_.lista());
            break;
        case 3:
            shfaqLibrat(katalogu_.kerko(lexoTekst("Titulli ose autori: ")));
            break;
        case 4:
            katalogu_.fshi(lexoNumer("ID e librit: "));
            std::cout << "Libri u fshi.\n";
            break;
        case 5: {
            const std::string emri = lexoTekst("Emri dhe mbiemri: ");
            const std::string email = lexoTekst("Email: ");
            std::cout << "Anëtari u regjistrua me ID " << anetaret_.shto(emri, email) << ".\n";
            break;
        }
        case 6:
            shfaqAnetaret();
            break;
        case 7:
            huazimet_.fshiAnetarin(lexoNumer("ID e anëtarit: "));
            std::cout << "Anëtari u fshi.\n";
            break;
        case 8: {
            const int libri = lexoNumer("ID e librit: ");
            const int anetari = lexoNumer("ID e anëtarit: ");
            const int sot = ditaSot();
            const int id = huazimet_.huazo(libri, anetari, sot);
            std::cout << "Huazimi " << id << " u regjistrua. Afati: "
                      << dataNeTekst(sot + SherbimiHuazimeve::DITET_E_HUAZIMIT) << ".\n";
            break;
        }
        case 9: {
            const int gjoba = huazimet_.kthe(lexoNumer("ID e huazimit: "), ditaSot());
            std::cout << "Libri u kthye.";
            if (gjoba > 0)
                std::cout << " Gjoba për vonesë: " << gjoba / 100 << '.' << std::setfill('0')
                          << std::setw(2) << gjoba % 100 << std::setfill(' ') << " EUR.";
            std::cout << '\n';
            break;
        }
        case 10:
            shfaqHuazimet(huazimet_.aktive());
            break;
        case 11:
            shfaqHuazimet(huazimet_.meVonese(ditaSot()));
            break;
        default:
            std::cout << "Zgjedhja nuk ekziston.\n";
    }
}

void Menu::shfaqLibrat(const std::vector<Libri>& librat) const {
    if (librat.empty()) std::cout << "Nuk ka libra.\n";
    for (const Libri& l : librat)
        std::cout << '[' << l.id << "] " << l.titulli << " - " << l.autori << " (" << l.viti
                  << "), të lira: " << l.teLira << '/' << l.kopje << '\n';
}

void Menu::shfaqAnetaret() const {
    if (anetaret_.lista().empty()) std::cout << "Nuk ka anëtarë.\n";
    for (const Anetari& a : anetaret_.lista())
        std::cout << '[' << a.id << "] " << a.emri << " <" << a.email << ">\n";
}

void Menu::shfaqHuazimet(const std::vector<Huazimi>& huazimet) const {
    if (huazimet.empty()) std::cout << "Nuk ka huazime.\n";
    for (const Huazimi& h : huazimet) {
        // Huazimet aktive kanë gjithmonë libër dhe anëtar ekzistues.
        std::cout << '[' << h.id << "] " << katalogu_.gjej(h.idLibri)->titulli << " -> "
                  << anetaret_.gjej(h.idAnetari)->emri << ", afati " << dataNeTekst(h.afati)
                  << '\n';
    }
}
