#include "Huazimet.h"

#include <algorithm>
#include <stdexcept>

int SherbimiHuazimeve::huazo(int idLibri, int idAnetari, int dita) {
    if (!anetaret_.gjej(idAnetari)) throw std::invalid_argument("Anëtari nuk u gjet.");
    if (numriAktive(idAnetari) >= MAKS_HUAZIME)
        throw std::logic_error("Anëtari ka arritur numrin maksimal të huazimeve.");

    katalogu_.merrKopje(idLibri);
    huazimet_.push_back({idTjeter_, idLibri, idAnetari, dita, dita + DITET_E_HUAZIMIT, false});
    return idTjeter_++;
}

int SherbimiHuazimeve::kthe(int idHuazimi, int dita) {
    for (Huazimi& huazimi : huazimet_) {
        if (huazimi.id != idHuazimi) continue;
        if (huazimi.kthyer) throw std::logic_error("Ky libër është kthyer tashmë.");
        katalogu_.ktheKopje(huazimi.idLibri);
        huazimi.kthyer = true;
        return std::max(0, dita - huazimi.afati) * GJOBA_CENT_PER_DITE;
    }
    throw std::invalid_argument("Huazimi nuk u gjet.");
}

std::vector<Huazimi> SherbimiHuazimeve::aktive() const {
    std::vector<Huazimi> rezultati;
    for (const Huazimi& huazimi : huazimet_) {
        if (!huazimi.kthyer) rezultati.push_back(huazimi);
    }
    return rezultati;
}

std::vector<Huazimi> SherbimiHuazimeve::meVonese(int dita) const {
    std::vector<Huazimi> rezultati;
    for (const Huazimi& huazimi : aktive()) {
        if (dita > huazimi.afati) rezultati.push_back(huazimi);
    }
    return rezultati;
}

void SherbimiHuazimeve::fshiAnetarin(int idAnetari) {
    if (numriAktive(idAnetari) > 0)
        throw std::logic_error("Anëtari ka libra pa kthyer dhe nuk mund të fshihet.");
    anetaret_.fshi(idAnetari);
}

void SherbimiHuazimeve::rikthe(const Huazimi& huazimi) {
    for (const Huazimi& tjetri : huazimet_) {
        if (tjetri.id == huazimi.id) throw std::invalid_argument("ID e huazimit përsëritet.");
    }
    if (huazimi.id < 1) throw std::invalid_argument("ID e huazimit nuk është e vlefshme.");
    if (!huazimi.kthyer &&
        (!katalogu_.gjej(huazimi.idLibri) || !anetaret_.gjej(huazimi.idAnetari)))
        throw std::invalid_argument("Huazimi lidhet me libër ose anëtar që nuk ekziston.");

    huazimet_.push_back(huazimi);
    idTjeter_ = std::max(idTjeter_, huazimi.id + 1);
}

int SherbimiHuazimeve::numriAktive(int idAnetari) const {
    return static_cast<int>(
        std::count_if(huazimet_.begin(), huazimet_.end(), [idAnetari](const Huazimi& h) {
            return !h.kthyer && h.idAnetari == idAnetari;
        }));
}
