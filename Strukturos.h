/**
 * @file Strukturos.h
 * @brief Pagalbinės klasės: NeteisingiDuomenys ir Laikmatis.
 */

#ifndef STRUKTUROS_H
#define STRUKTUROS_H

#include <string>
#include <vector>
#include <chrono>
#include <iostream>
#include "Studentas.h"
using namespace std;



/// @brief Saugo studento, kurio duomenys faile buvo neteisingi, vardą ir pavardę.
class NeteisingiDuomenys {
private:
    string vardas_;
    string pavarde_;

public:
    NeteisingiDuomenys(string v = "", string p = ""): vardas_(v), pavarde_(p) {}

    const string& vardas() const { return vardas_; }
    const string& pavarde() const { return pavarde_; }

    ~NeteisingiDuomenys() {
        vardas_.clear();
        pavarde_.clear();
    };

    void setVardas(const string& v) { vardas_ = v; }
    void setPavarde(const string& p) { pavarde_ = p; }
};

/// @brief Paprastas laiko matavimo įrankis (std::chrono).
struct Laikmatis {
    chrono::high_resolution_clock::time_point pradzia = chrono::high_resolution_clock::now();
    /// @return Nuo sukūrimo praėjęs laikas sekundėmis.
    double PraejesLaikas() const {
        return chrono::duration<double>(chrono::high_resolution_clock::now() - pradzia).count();
    }
};

#endif