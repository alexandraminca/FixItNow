#include <iostream>
#include <string>
#include <memory>
#include "TS.h"
#include "Masina_de_spalat.h"
using namespace std;

class Cerere_reparatie{
private:
    static unsigned int ID_urm;
    unsigned int ID=0;
    TS timestamp;
    string tip,marca,model;
    shared_ptr<Electrocasnic> aparat=nullptr;
    int complexitate=-1, durata_estimata=0, durata_ramasa=0;
    float pret_reparatie=0;
    unsigned int ID_tehnician=0;
    enum Status { IN_ASTEPTARE, ASIGNATA, IN_LUCRU, FINALIZATA, INVALIDA };
    Status status=IN_ASTEPTARE;
public:
    Cerere_reparatie()=default;
    Cerere_reparatie(const string&,const string&,const string&,int);
    void scade_durata();
    void seteaza_tehnician(unsigned int);
    void afisare(ostream &) const;
    friend ostream& operator<<(ostream &,const Cerere_reparatie &);
    void calculeaza_detalii(shared_ptr<Electrocasnic>,int);
    bool este_valida() const;
    bool este_in_asteptare() const;
    bool este_finalizata() const;
    bool este_asignata() const;
    const TS& get_timestamp() const;
    unsigned int get_id() const;
    void porneste();
    int get_durata_ramasa() const;
    string get_tip() const;
    string get_marca() const;
    string get_model() const;
    unsigned int get_id_tehnician() const;
    float get_pret_reparatie() const;
    int get_durata_estimata() const;
};