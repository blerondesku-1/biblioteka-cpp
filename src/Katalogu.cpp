#include "Katalogu.h"

#include <algorithm>
#include <stdexcept>

#include "Teksti.h"

int Katalogu::shto(const std::string& titulli, const std::string& autori, int viti, int kopje) {
    Libri libri{idTjeter_, shkurto(titulli), shkurto(autori), viti, kopje, kopje};
    rikthe(libri);
    return libri.id;
}

void Katalogu::rikthe(const Libri& libri) {
    if (libri.titulli.empty() || libri.autori.empty())
        throw std::invalid_argument("Titulli dhe autori janë të detyrueshëm.");
    if (libri.viti < 1 || libri.viti > 9999)
        throw std::invalid_argument("Viti i botimit nuk është i vlefshëm.");
    if (libri.kopje < 1 || libri.teLira < 0 || libri.teLira > libri.kopje)
        throw std::invalid_argument("Numri i kopjeve nuk është i vlefshëm.");
    if (libri.id < 1 || gjej(libri.id))
        throw std::invalid_argument("ID e librit nuk është e vlefshme.");

    librat_.push_back(libri);
    idTjeter_ = std::max(idTjeter_, libri.id + 1);
}

const Libri* Katalogu::gjej(int id) const {
    for (const Libri& libri : librat_) {
        if (libri.id == id) return &libri;
    }
    return nullptr;
}

Libri& Katalogu::gjejOseGabim(int id) {
    for (Libri& libri : librat_) {
        if (libri.id == id) return libri;
    }
    throw std::invalid_argument("Libri nuk u gjet.");
}

std::vector<Libri> Katalogu::kerko(const std::string& teksti) const {
    const std::string kerkesa = neTeVogla(shkurto(teksti));
    std::vector<Libri> rezultati;
    for (const Libri& libri : librat_) {
        if (neTeVogla(libri.titulli).find(kerkesa) != std::string::npos ||
            neTeVogla(libri.autori).find(kerkesa) != std::string::npos) {
            rezultati.push_back(libri);
        }
    }
    return rezultati;
}

void Katalogu::fshi(int id) {
    const Libri& libri = gjejOseGabim(id);
    if (libri.teLira != libri.kopje)
        throw std::logic_error("Libri ka kopje të huazuara dhe nuk mund të fshihet.");
    librat_.erase(std::remove_if(librat_.begin(), librat_.end(),
                                 [id](const Libri& l) { return l.id == id; }),
                  librat_.end());
}

void Katalogu::merrKopje(int id) {
    Libri& libri = gjejOseGabim(id);
    if (libri.teLira == 0) throw std::logic_error("Nuk ka kopje të lira të këtij libri.");
    --libri.teLira;
}

void Katalogu::ktheKopje(int id) {
    Libri& libri = gjejOseGabim(id);
    if (libri.teLira == libri.kopje)
        throw std::logic_error("Të gjitha kopjet e këtij libri janë tashmë të kthyera.");
    ++libri.teLira;
}
