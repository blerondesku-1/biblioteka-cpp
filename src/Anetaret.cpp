#include "Anetaret.h"

#include <algorithm>
#include <stdexcept>

#include "Teksti.h"

bool emailValid(const std::string& email) {
    if (email.find_first_of(" \t") != std::string::npos) return false;
    const auto at = email.find('@');
    if (at == std::string::npos || at == 0) return false;
    if (email.find('@', at + 1) != std::string::npos) return false;
    const auto pika = email.rfind('.');
    return pika != std::string::npos && pika > at + 1 && pika + 1 < email.size();
}

int RegjistriAnetareve::shto(const std::string& emri, const std::string& email) {
    Anetari anetari{idTjeter_, shkurto(emri), neTeVogla(shkurto(email))};
    rikthe(anetari);
    return anetari.id;
}

void RegjistriAnetareve::rikthe(const Anetari& anetari) {
    if (anetari.emri.empty()) throw std::invalid_argument("Emri është i detyrueshëm.");
    if (!emailValid(anetari.email)) throw std::invalid_argument("Email-i nuk është i vlefshëm.");
    if (anetari.id < 1 || gjej(anetari.id))
        throw std::invalid_argument("ID e anëtarit nuk është e vlefshme.");
    for (const Anetari& tjetri : anetaret_) {
        if (tjetri.email == anetari.email)
            throw std::invalid_argument("Ekziston një anëtar me këtë email.");
    }

    anetaret_.push_back(anetari);
    idTjeter_ = std::max(idTjeter_, anetari.id + 1);
}

const Anetari* RegjistriAnetareve::gjej(int id) const {
    for (const Anetari& anetari : anetaret_) {
        if (anetari.id == id) return &anetari;
    }
    return nullptr;
}

std::vector<Anetari> RegjistriAnetareve::kerko(const std::string& teksti) const {
    const std::string kerkesa = neTeVogla(shkurto(teksti));
    std::vector<Anetari> rezultati;
    for (const Anetari& anetari : anetaret_) {
        if (neTeVogla(anetari.emri).find(kerkesa) != std::string::npos ||
            anetari.email.find(kerkesa) != std::string::npos) {
            rezultati.push_back(anetari);
        }
    }
    return rezultati;
}

void RegjistriAnetareve::fshi(int id) {
    if (!gjej(id)) throw std::invalid_argument("Anëtari nuk u gjet.");
    anetaret_.erase(std::remove_if(anetaret_.begin(), anetaret_.end(),
                                   [id](const Anetari& a) { return a.id == id; }),
                    anetaret_.end());
}
