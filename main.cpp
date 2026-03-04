#include "Meniu.h"
#include <iostream>
using namespace std;

int main(){
    Service_Manager service;

    if(!meniu_start(service))
        return 0; //de aici aleg si importez fisierul principal
    meniu_principal(service);//aici incepe meniul interactiv

}