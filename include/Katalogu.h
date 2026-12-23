#pragma once

#include <string>
#include <vector>

struct Libri {
    int id = 0;
    std::string titulli;
    std::string autori;
    int viti = 0;
    int kopje = 0;   // numri i përgjithshëm i kopjeve
    int teLira = 0;  // kopjet që mund të huazohen tani
};

class Katalogu {
public:
    // Shton një libër dhe kthen ID-në e tij.
    int shto(const std::string& titulli, const std::string& autori, int viti, int kopje);

    // Kthen nullptr kur libri nuk ekziston.
    const Libri* gjej(int id) const;

    // Kërkon në titull dhe autor, pa dalluar shkronjat e mëdha.
    std::vector<Libri> kerko(const std::string& teksti) const;

    // Një libër me kopje të huazuara nuk mund të fshihet.
    void fshi(int id);

    void merrKopje(int id);
    void ktheKopje(int id);

    // Rikthen një libër të ruajtur më parë, me ID-në e vet.
    void rikthe(const Libri& libri);

    const std::vector<Libri>& lista() const { return librat_; }

private:
    Libri& gjejOseGabim(int id);

    std::vector<Libri> librat_;
    int idTjeter_ = 1;
};
