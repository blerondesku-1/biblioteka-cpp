# Si të kontribuosh

1. Merr versionin e fundit: `git switch main` dhe `git pull`.
2. Krijo një branch: `git switch -c feature/emri-i-funksionit`.
3. Bëj commits të vogla. Mesazhi tregon çfarë ndryshon, p.sh. `Shto kërkimin e librave sipas autorit`.
4. Ndërto projektin dhe nis testet para se të bësh push.
5. Bëj `git push -u origin feature/emri-i-funksionit` dhe hap një pull request drejt `main`.
6. Kërko rishikim nga një anëtar tjetër. Autori nuk e miraton vetë PR-në e tij.
7. Bëj merge kur ka së paku një miratim dhe testet në GitHub Actions kalojnë.

Mos bëj push direkt në `main`, përveç commit-it fillestar.

## Rregullat e kodit

- C++17, pa librari të jashtme.
- Klasat fillojnë me shkronjë të madhe, funksionet me të vogël, anëtarët privatë mbarojnë me `_`.
- Çdo modul ka testin e vet `tests/test_<moduli>.cpp`.
