#include "Data.h"
using namespace std;

Data::Data(int z,int l,int a):zi(z),luna(l),an(a){}
int Data::get_zi() const{
    return zi;
}
int Data::get_luna() const{
    return luna;
}
int Data::get_an() const{
    return an;
}

ostream& operator<<(ostream &dev,const Data &d){
    dev<<d.zi<<" "<<d.luna<<" "<<d.an;
    return dev;
}