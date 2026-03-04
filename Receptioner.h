#include "Supervizor.h"
#include <set>
using namespace std;

class Receptioner: public Angajat{
protected:
    set<unsigned int> ID_cerere_reparatie;//id uri unice, ordonate 
public:
    Receptioner() = default;
    Receptioner(const string &,const string &, const string &,const string &,const Data &);
    float get_salariu() const override;
    void afisare(ostream &) const override;
    void adauga_cerere(unsigned int);
    int get_nr_cereri_inregistrate() const;
};