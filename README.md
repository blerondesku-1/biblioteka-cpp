# Biblioteka

Aplikacion në C++17 për menaxhimin e një biblioteke nga terminali. Projekti u punua në lëndën *Veglat bazë softuerike* (FIEK, Universiteti i Prishtinës), me fokus te bashkëpunimi përmes Git dhe GitHub.

## Funksionet

- Shtimi, kërkimi, listimi dhe fshirja e librave
- Regjistrimi dhe fshirja e anëtarëve, me email unik
- Huazimi për 14 ditë, deri në 3 libra njëkohësisht për anëtar
- Kthimi i librave, me gjobë 0.20 EUR për çdo ditë vonesë
- Lista e huazimeve aktive dhe e atyre me vonesë
- Ruajtja automatike e të dhënave në skedarë CSV, në dosjen `te_dhenat/`

## Nisja lokale

Nevojiten Git, CMake 3.14 ose më i ri dhe një kompajler me C++17 (GCC 9+, Clang 9+ ose Visual Studio 2019+).

```bash
git clone https://github.com/blerondesku-1/biblioteka-cpp.git
cd biblioteka-cpp
cmake -S . -B build
cmake --build build
```

Nisja e programit:

- Linux, macOS ose MinGW: `./build/biblioteka`
- Visual Studio: `.\build\Debug\biblioteka.exe`

Testet:

```bash
ctest --test-dir build -C Debug --output-on-failure
```

Opsioni `--test-dir` kërkon CMake 3.20. Në versionet më të vjetra, hyni në dosjen `build` dhe nisni `ctest -C Debug`.

## Struktura

| Moduli | Skedarët | Përgjegjësia |
|---|---|---|
| Baza | `Teksti`, `CMakeLists.txt`, CI | Ndërtimi dhe funksionet ndihmëse |
| Katalogu | `Katalogu` | Librat dhe kopjet |
| Anëtarët | `Anetaret` | Regjistri i anëtarëve |
| Huazimet | `Huazimet`, `Data` | Afatet, kufijtë dhe gjobat |
| Ndërfaqja | `Menu`, `Ruajtja`, `main` | Menuja dhe skedarët CSV |

Deklarimet janë në `include/`, implementimi në `src/` dhe testet në `tests/`.

## Ekipi

| Anëtari | GitHub | Moduli |
|---|---|---|
| Bleron Desku | @blerondesku-1 | Baza dhe katalogu |
| Euron Millaku | @euronmillaku | Anëtarët |
| Emanuel Nocaj | @emanuelnocaj | Huazimet dhe datat |
| Altin Kastrati | @altinkastrati | Menuja dhe ruajtja |

## Si të kontribuosh

Shiko [CONTRIBUTING.md](CONTRIBUTING.md).
