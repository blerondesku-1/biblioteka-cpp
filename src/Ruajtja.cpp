#include "Ruajtja.h"

#include <filesystem>
#include <fstream>
#include <functional>
#include <stdexcept>

namespace fs = std::filesystem;

std::string fushaCsv(const std::string& vlera) {
    if (vlera.find_first_of(",\"") == std::string::npos) return vlera;
    std::string rezultati = "\"";
    for (char c : vlera) {
        if (c == '"') rezultati += '"';
        rezultati += c;
    }
    return rezultati + '"';
}

std::vector<std::string> ndajCsv(const std::string& rreshti) {
    std::vector<std::string> fushat(1);
    bool neThonjeza = false;
    for (std::size_t i = 0; i < rreshti.size(); ++i) {
        const char c = rreshti[i];
        if (c == '"') {
            if (neThonjeza && i + 1 < rreshti.size() && rreshti[i + 1] == '"') {
                fushat.back() += '"';
                ++i;
            } else {
                neThonjeza = !neThonjeza;
            }
        } else if (c == ',' && !neThonjeza) {
            fushat.emplace_back();
        } else if (c != '\r') {
            fushat.back() += c;
        }
    }
    return fushat;
}

namespace {

void shkruaj(const fs::path& rruga, const std::function<void(std::ostream&)>& permbajtja) {
    std::ofstream dalja(rruga);
    permbajtja(dalja);
    dalja.close();
    if (!dalja) throw std::runtime_error("Nuk u ruajt skedari " + rruga.string());
}

void lexo(const fs::path& rruga, std::size_t numriFushave,
          const std::function<void(const std::vector<std::string>&)>& perRresht) {
    if (!fs::exists(rruga)) return;
    std::ifstream hyrja(rruga);
    if (!hyrja) throw std::runtime_error("Nuk u hap skedari " + rruga.string());

    std::string rreshti;
    for (int numri = 1; std::getline(hyrja, rreshti); ++numri) {
        if (rreshti.empty()) continue;
        try {
            const auto fushat = ndajCsv(rreshti);
            if (fushat.size() != numriFushave) throw std::invalid_argument("numër i gabuar fushash");
            perRresht(fushat);
        } catch (const std::exception& gabimi) {
            throw std::runtime_error(rruga.string() + ", rreshti " + std::to_string(numri) + ": " +
                                     gabimi.what());
        }
    }
}

}  // namespace

void Ruajtja::ruaj(const Katalogu& katalogu, const RegjistriAnetareve& anetaret,
                   const SherbimiHuazimeve& huazimet) const {
    const fs::path dosja(dosja_);
    fs::create_directories(dosja);

    shkruaj(dosja / "librat.csv", [&](std::ostream& dalja) {
        for (const Libri& l : katalogu.lista())
            dalja << l.id << ',' << fushaCsv(l.titulli) << ',' << fushaCsv(l.autori) << ','
                  << l.viti << ',' << l.kopje << ',' << l.teLira << '\n';
    });
    shkruaj(dosja / "anetaret.csv", [&](std::ostream& dalja) {
        for (const Anetari& a : anetaret.lista())
            dalja << a.id << ',' << fushaCsv(a.emri) << ',' << fushaCsv(a.email) << '\n';
    });
    shkruaj(dosja / "huazimet.csv", [&](std::ostream& dalja) {
        for (const Huazimi& h : huazimet.lista())
            dalja << h.id << ',' << h.idLibri << ',' << h.idAnetari << ',' << h.ditaHuazimit << ','
                  << h.afati << ',' << (h.kthyer ? 1 : 0) << '\n';
    });
}

void Ruajtja::ngarko(Katalogu& katalogu, RegjistriAnetareve& anetaret,
                     SherbimiHuazimeve& huazimet) const {
    const fs::path dosja(dosja_);
    lexo(dosja / "librat.csv", 6, [&](const std::vector<std::string>& f) {
        katalogu.rikthe({std::stoi(f[0]), f[1], f[2], std::stoi(f[3]), std::stoi(f[4]),
                         std::stoi(f[5])});
    });
    lexo(dosja / "anetaret.csv", 3, [&](const std::vector<std::string>& f) {
        anetaret.rikthe({std::stoi(f[0]), f[1], f[2]});
    });
    lexo(dosja / "huazimet.csv", 6, [&](const std::vector<std::string>& f) {
        huazimet.rikthe({std::stoi(f[0]), std::stoi(f[1]), std::stoi(f[2]), std::stoi(f[3]),
                         std::stoi(f[4]), f[5] == "1"});
    });
}
