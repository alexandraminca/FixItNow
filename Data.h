#include <iostream>
using namespace std;

class Data{
private: 
    int zi = 1;
    int luna = 1;
    int an = 1980;
public:
    Data() = default;
    Data(int,int,int);
    int get_zi() const;
    int get_luna() const;
    int get_an() const;
    friend ostream& operator<<(ostream &,const Data &);
};