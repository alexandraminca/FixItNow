#include "Cerere_reparatie.h"
#include "Tehnician.h"
#include <memory>
#include <iostream>
#include <map>
#include <thread>
#include <unordered_map>
#include <queue>
#include <vector>
#include <tuple>
#include <string>
#include <algorithm>
#include <iomanip>
#include <cctype> //isspace
#include <sstream>
#include <fstream>
using namespace std;

class Service_Manager{
private:
    unordered_map<string, unique_ptr<Angajat>> angajati;//cheia=cnp,cheia nu are relatie de ordine, pt cautare/adaugare rapida
    map<tuple<string,string,string>,shared_ptr<Electrocasnic>> catalog;//obiecte ordonate dupa tip,marca,model
    queue<shared_ptr<Cerere_reparatie>> cereri_in_asteptare;//il asigneaza pe cel care asteapta de cel mai mult timp
    vector<shared_ptr<Cerere_reparatie>> cereri_active;//sunt shared pt ca ele isi schimba statusul in timp
    vector<shared_ptr<Cerere_reparatie>> cereri_finalizate;
    vector<shared_ptr<Cerere_reparatie>> cereri_invalide;
    vector<shared_ptr<Cerere_reparatie>> toate_cererile;//pt afisari
    int Timp{0};//pt afisare la simulare
    int an_curent=2026;
    string sectiune_curenta="";//ANGAJATI CATALOG CERERI
public:
    Service_Manager()=default;

    bool poate_functiona() const;//verific daca are minim 3 tehnicieni, un receptioner si un supervizor , altfel nu functioneaza

    //pt angajati
    void adauga_angajat(unique_ptr<Angajat>);
    void demisie_angajat(const string &);
    void sterge_angajat_definitiv(const string&);
    void modif_nume_angajat(const string &,const string &);
    Angajat* cauta_angajat(const string &) const;
    void afiseaza_angajat(const string &) const;
    void afiseaza_toti_angajatii() const;

    //pt electrocasnice
    void adauga_electrocasnic(shared_ptr<Electrocasnic>);
    void sterge_electrocasnic(const string &,const string &,const string &);
    shared_ptr<Electrocasnic> cauta_electrocasnic(const string&,const string&,const string&) const;
    void afiseaza_catalog() const;
    void afiseaza_aparate_reparate() const;
    void afiseaza_aparate_nereparabile() const;

    //pentru cereri si simulare
    void proceseaza_cerere_noua(shared_ptr<Cerere_reparatie>);
    bool incearca_alocare();//pt cererile din asteptare
    Tehnician* alege_tehnician_optim(const string&,const string&) const;
    void asigneaza_cerere(shared_ptr<Cerere_reparatie>,Tehnician*);
    bool secunda();
    void simulare();
    void afiseaza_coada_asteptare(queue<shared_ptr<Cerere_reparatie>>);
    Receptioner* alege_receptioner_optim() const;
    void afiseaza_toate_cererile() const;


    //pt raportari
    void top3_salarii(ofstream &) const;
    void tehnician_reparatie_max(ofstream &) const;
    void cereri_asteptare_grupate(ofstream &) const;

    //pt meniu+incarcare din fisier
    void incarca_din_fisier(const string &);
    void proceseaza_linie(const string &linie);
    string curata(const string&);
    vector<string> desparte_cuv(const string&);
    void afiseaza_rezumat_import() const;
};