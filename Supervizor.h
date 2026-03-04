#include "Angajat.h"
using namespace std;

class Supervizor : public Angajat {
public:
Supervizor()=default;
Supervizor(const string &,const string &,const string &,const string &,const Data &);
float get_salariu() const override;
void afisare(ostream &dev) const override;
};