#include "TS.h"
using namespace std;

chrono::system_clock::time_point TS::last_timestamp=chrono::system_clock::time_point::min();

TS::TS(){
    auto now=chrono::system_clock::now();
   
    if(now<=last_timestamp)//daca timestampul curent<=ultimul timestamp
        moment=last_timestamp+MIN_INCREMENT;//adun o microsecunda la ultimul timestamp generat
    else
        moment=now;
    last_timestamp=moment;
}

bool TS::operator<(const TS &timestamp) const{
    return moment<timestamp.moment;
}

bool TS::operator==(const TS &timestamp) const{
    return moment==timestamp.moment;
}

ostream& operator<<(ostream &dev, const TS &timestamp){
    //pentru secunde
    auto sec=chrono::time_point_cast<chrono::seconds>(timestamp.moment);
    time_t t=chrono::system_clock::to_time_t(sec);
    tm* tm_ptr=localtime(&t);
    
    //afisez data si ora
    dev<<put_time(tm_ptr, "%Y-%m-%d %H:%M:%S");
    
    //afisez microsecunde pt a demonstra ts diferite
    auto us=chrono::duration_cast<chrono::microseconds>(timestamp.moment.time_since_epoch())%1000000;//microsecunde intr-o secunda
    
    //afisez doar daca exista microsecunde
    if (us.count()>0)
        dev<<"."<<setfill('0')<<setw(6)<<us.count();
    dev<<"\n";
    return dev;
}