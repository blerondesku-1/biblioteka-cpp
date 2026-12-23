#pragma once

#include <string>
#include <vector>

struct Anetari {
    int id = 0;
    std::string emri;
    std::string email;
};

class RegjistriAnetareve {
public:
    // Regjistron një anëtar dhe kthen ID-në e tij. Email-i duhet të jetë unik.
    int shto(const std::string& emri, const std::string& email);

    // Kthen nullptr kur anëtari nuk ekziston.
    const Anetari* gjej(int id) const;

    // Kërkon në emër dhe email, pa dalluar shkronjat e mëdha.
    std::vector<Anetari> kerko(const std::string& teksti) const;

    void fshi(int id);

    // Rikthen një anëtar të ruajtur më parë, me ID-në e vet.
    void rikthe(const Anetari& anetari);

    const std::vector<Anetari>& lista() const { return anetaret_; }

private:
    std::vector<Anetari> anetaret_;
    int idTjeter_ = 1;
};

// Kontroll i thjeshtë i formës emri@domeni.xx
bool emailValid(const std::string& email);
