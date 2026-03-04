#include "Receptioner.h"
#include <string>
#include <set>
#include <utility>
using namespace std;

class Tehnician: public Angajat{
protected:
    set<pair<string,string>> specializari;//pereche de tip si marca, elemente unice
    float suma_reparatii=0;
    int cereri_active=0;
    int durata_totala_cereri=0;
public:
    Tehnician() = default;
    Tehnician(const string &,const string &, const string &,const string &,const Data &,const set<pair<string,string>>&);
    float get_salariu() const override;
    void afisare(ostream &) const override;
    void adauga_specializare(const string &,const string &);
    void sterge_specializare(const string &,const string &);
    bool poate_repara(const string &,const string &) const;
    void adauga_reparatie(float valoare);
    bool poate_prelua_cerere() const;//daca cereri_active<3
    void preia_cerere(int);//cresc nr cereri active si durata
    void finalizeaza_cerere(int);
    int get_nr_cereri_active() const;
    int get_durata_totala_cereri() const;
};