#pragma once

#include <string>

// Datat ruhen si numër ditësh nga 01.01.1970, që afatet dhe vonesat
// të llogariten me mbledhje dhe zbritje të thjeshtë.
int neDite(int viti, int muaji, int dita);
int ditaSot();

// Formati: DD.MM.VVVV
std::string dataNeTekst(int dite);
