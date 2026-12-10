/**
 * @file Studentas.h
 * @author Anzhelina
 * @brief Abstrakčios bazinės klasės Zmogus ir išvestinės klasės Studentas aprašai.
 * @version 2.0
 * @date 2026-12-10
 */

#ifndef STUDENTAS_H
#define STUDENTAS_H

#include <string>
#include <vector>
#include <iostream>
#include <utility>
using namespace std;


/**
 * @class Zmogus
 * @brief Abstrakti bazinė klasė, sauganti bendrus žmogaus duomenis (vardą ir pavardę).
 *
 * Klasė turi gryną virtualią funkciją spausdinti(), todėl Zmogus tipo objekto
 * sukurti negalima – galima kurti tik išvestinių klasių (pvz. Studentas) objektus.
 */
class Zmogus{
protected:
    string vardas_;
    string pavarde_;
public:
    /**
     * @brief Konstruktorius.
     * @param v Vardas (numatytasis – tuščias).
     * @param p Pavardė (numatytoji – tuščia).
     */
    Zmogus(string v = "", string p = "");
    /// @brief Kopijavimo konstruktorius.
    Zmogus(const Zmogus& o);
    /// @brief Perkėlimo konstruktorius.
    Zmogus(Zmogus&& o) noexcept;
    /// @brief Kopijavimo priskyrimo operatorius.
    Zmogus& operator=(const Zmogus& o);
    /// @brief Perkėlimo priskyrimo operatorius.
    Zmogus& operator=(Zmogus&& o) noexcept;

    /// @brief Virtualus destruktorius – užtikrina teisingą išvestinių objektų sunaikinimą.
    virtual ~Zmogus();

    const string& vardas() const;
    const string& pavarde() const;
    void setVardas(const string& v);
    void setPavarde(const string& p);

    virtual void spausdinti() const = 0;
};

/**
 * @class Studentas
 * @brief Studentas su namų darbų ir egzamino pažymiais bei galutiniais balais.
 *
 * Galutiniai balai skaičiuojami automatiškai konstruktoriuje ir kaskart pakeitus
 * namų darbus ar egzaminą:
 * - galutinis (vid.) = 0.4 * ND vidurkis + 0.6 * egzaminas
 * - galutinis (med.) = 0.4 * ND mediana + 0.6 * egzaminas
 *
 * Klasė realizuoja penkių metodų taisyklę (Rule of Five).
 */
class Studentas: public Zmogus{
private:
    vector<double> namuDarbai_;
    double egzaminas_;
    double galutinisVid_; ///< Galutinis balas pagal ND vidurkį.
    double galutinisMed_; ///< Galutinis balas pagal ND medianą.

    /// @brief Perskaičiuoja abu galutinius balus.
    void perskaiciuoti(); 
    
public:
    /**
     * @brief Konstruktorius.
     * @param v Vardas.
     * @param p Pavardė.
     * @param nd Namų darbų pažymiai.
     * @param egz Egzamino pažymys.
     */
    Studentas(string v = "", string p = "", vector<double> nd ={}, double egz = 0);
    /// @brief Kopijavimo konstruktorius.
    Studentas(const Studentas& o);
    /// @brief Perkėlimo konstruktorius. Po perkėlimo šaltinio pažymiai išvalomi.
    Studentas(Studentas&& o) noexcept;
    /// @brief Kopijavimo priskyrimo operatorius.
    Studentas& operator=(const Studentas& o);
    /// @brief Perkėlimo priskyrimo operatorius. Po perkėlimo šaltinio pažymiai išvalomi.
    Studentas& operator=(Studentas&& o) noexcept;
    
    /// @brief Destruktorius.
    ~Studentas() override;

    const vector<double>& namuDarbai() const;
    double egzaminas() const;
    /// @return Galutinis balas pagal vidurkį.
    double galutinisVid() const; 
    /// @return Galutinis balas pagal medianą.
    double galutinisMed() const;

    void setNamuDarbai(vector<double> nd);
    void pridetiND(double nd);
    void setEgzaminas(double e);
    /// @brief Tiesiogiai nustato galutinį balą (vid.).
    void setGalutinisVid(double g);
    /// @brief Tiesiogiai nustato galutinį balą (med.).
    void setGalutinisMed(double g);

    
    /// @brief Nuskaito studento vardą ir pavardę iš srauto.
    friend istream& operator>>(istream& in, Studentas& a);
    /// @brief Išveda studento vardą, pavardę ir abu galutinius balus.
    friend ostream& operator<<(ostream& out, const Studentas& a);
    /**
     * @brief Apskaičiuoja galutinį balą pagal namų darbų vidurkį.
     * @return Balas, suapvalintas iki 2 skaitmenų po kablelio (be ND – 0.6 * egzaminas).
     */
    friend double Vidurkis(const Studentas& a);
    /**
     * @brief Apskaičiuoja galutinį balą pagal namų darbų medianą.
     * @return Balas, suapvalintas iki 2 skaitmenų po kablelio (be ND – 0.6 * egzaminas).
     */
    friend double Mediana(const Studentas& a);

    /// @brief Išveda studentą į std::cout (naudoja operator<<).
    void spausdinti() const override;
};
#endif