#pragma once

#include <iostream>

// Mjet i vogël testimi, pa librari të jashtme.
inline int deshtimet = 0;

#define KONTROLLO(kushti)                                              \
    do {                                                               \
        if (!(kushti)) {                                               \
            std::cerr << __FILE__ << ":" << __LINE__                   \
                      << " DESHTOI: " #kushti "\n";                    \
            ++deshtimet;                                               \
        }                                                              \
    } while (false)

#define KONTROLLO_GABIM(shprehja, LlojiGabimit)                        \
    do {                                                               \
        bool uKap = false;                                             \
        try {                                                          \
            shprehja;                                                  \
        } catch (const LlojiGabimit&) {                                \
            uKap = true;                                               \
        }                                                              \
        if (!uKap) {                                                   \
            std::cerr << __FILE__ << ":" << __LINE__                   \
                      << " nuk dha gabim: " #shprehja "\n";            \
            ++deshtimet;                                               \
        }                                                              \
    } while (false)

inline int perfundo() {
    if (deshtimet == 0) std::cout << "Te gjitha testet kaluan.\n";
    return deshtimet == 0 ? 0 : 1;
}
