#include "Service_Manager.h"
#include <limits>
using namespace std;

bool meniu_start(Service_Manager &);
void meniu_principal(Service_Manager&);

void meniu_angajati(Service_Manager&);
void meniu_electrocasnice(Service_Manager&);
void meniu_simulare(Service_Manager&);
void simulare_pas_cu_pas(Service_Manager&);
void submeniu_simulare(Service_Manager&);
void meniu_raportari(Service_Manager&);

int citeste_optiune(const string&,int,int);
string citeste_linie(const string&);

