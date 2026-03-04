#include "Data.h"
#include <string>
#include <iostream>
#include <stdexcept>
using namespace std;

class Angajat{
protected:
    static unsigned int ID_urm; //contor global, pe care il generez eu automat pt urmatorul angajat
    unsigned int ID;
    string nume, prenume, CNP, oras_domiciliu;
    Data data_angajare;
    bool activ=true;//ca sa gestionez demisia unui tehnician cu cereri active
public:
    Angajat() = default;
    Angajat(const string &,const string &, const string &,const string &,const Data &);
    virtual ~Angajat() {};
    void modif_nume(const string&);
    virtual float get_salariu() const=0;
    virtual void afisare(ostream &) const=0;
    void valideazaCNP(const string &) const;
    friend ostream& operator<<(ostream &,const Angajat &);
    void valideaza_sir(const string &) const;
    int bonus_fidelitate(int) const;
    string get_CNP() const;
    unsigned int get_ID() const;
    void dezactiveaza();
    bool este_activ() const;
    string get_nume() const;
    string get_prenume() const;
    Data get_data_angajare() const;
    string get_oras() const;
};