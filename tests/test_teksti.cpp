#include "Teksti.h"
#include "testim.h"

int main() {
    KONTROLLO(shkurto("  abc \t") == "abc");
    KONTROLLO(shkurto("   ").empty());
    KONTROLLO(neTeVogla("Gjergj FISHTA") == "gjergj fishta");
    return perfundo();
}
