#include <iostream>
#include <chrono>
#include <cstdint>
#include <ctime>
#include <iomanip>
using namespace std;

class TS{
private:
    chrono::system_clock::time_point moment;

    static chrono::system_clock::time_point last_timestamp;//pastreaza ult timestamp generat, contor comun
    static constexpr chrono::microseconds MIN_INCREMENT{1};
    //e o valoare partajata intre toate instantele clasei egala cu o microsecunda 0.000001s
public:
    TS();
    bool operator<(const TS&) const;
    bool operator==(const TS&) const;
    friend ostream& operator<<(ostream&, const TS&);
};