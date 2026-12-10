/**
 * @file unit_tests.cpp
 * @author Anzhelina 
 * @brief Google Test
 * @version 0.1
 * @date 2026-12-10
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include <gtest/gtest.h>
#include <sstream>
#include "../Studentas.h"

static_assert(is_abstract<Zmogus>::value, "Zmogus turi buti abstrakti klase");
static_assert(is_base_of<Zmogus, Studentas>::value, "Studentas turi paveldeti Zmogus");

TEST(StudentasTest, DefaultKonstruktoriusBeReiksmiu) {
    Studentas studentas;
    EXPECT_EQ(studentas.vardas(), "");
    EXPECT_EQ(studentas.pavarde(), "");
}

TEST(StudentasTest, DefaultKonstruktoriusSuReiksmemis) {
    Studentas studentas("Jonas", "Jonaitis");
    EXPECT_EQ(studentas.vardas(), "Jonas");
    EXPECT_EQ(studentas.pavarde(), "Jonaitis");
}

TEST(StudentasTest, SetteriaSuObjektuBeReiksmiu){
    Studentas studentas;

    studentas.setVardas("Jonas");
    EXPECT_EQ(studentas.vardas(), "Jonas");

    studentas.pridetiND(6.5);
    studentas.pridetiND(2);
    EXPECT_EQ(studentas.namuDarbai(), (vector<double>{6.5, 2}));

    studentas.setEgzaminas(7.2);
    EXPECT_EQ(studentas.egzaminas(), 7.2);
}

TEST(StudentasTest, SetteriaiSuObjektuSuReiksmemis) {
    Studentas studentas("Jonas", "Jonaitis", {8, 10, 6}, 9);

    studentas.setVardas("Vardenis");
    EXPECT_EQ(studentas.vardas(), "Vardenis");

    studentas.setEgzaminas(10);
    EXPECT_DOUBLE_EQ(studentas.galutinisVid(), 9.2);

    studentas.setNamuDarbai({10, 10, 10});
    EXPECT_DOUBLE_EQ(studentas.galutinisVid(), 10.0);
    EXPECT_DOUBLE_EQ(studentas.galutinisMed(), 10.0);
}



TEST(StudentasTest, VidurkioFunkcijaKaiDuotaiND){
    Studentas studentas1("Jonas", "Jonaitis", {8, 10, 6}, 9);
    EXPECT_DOUBLE_EQ(Vidurkis(studentas1), 8.6);
}

TEST(StudentasTest, VidurkisKaiTusciasNDSarasas){
    Studentas studentas("Jonas", "Jonaitis", {}, 9);
    EXPECT_DOUBLE_EQ(Mediana(studentas), 5.4);
}



TEST(StudentasTest, MedianaKaiNelyginisNDSkaicius){
    Studentas studentas("Jonas", "Jonaitis", {8, 10, 6}, 9);
    EXPECT_DOUBLE_EQ(Mediana(studentas), 8.6);
}

TEST(StudentasTest, MedianaKaiLyginisNDSkaicius){
    Studentas studentas("Jonas", "Jonaitis", {2, 4, 6, 10}, 10);
    EXPECT_DOUBLE_EQ(Mediana(studentas), 8.0);
}

TEST(StudentasTest, MedianaKaiTusciasNDSarasas){
    Studentas studentas("Jonas", "Jonaitis", {}, 9);
    EXPECT_DOUBLE_EQ(Mediana(studentas), 5.4);
}




TEST(StudentasTest, VidurkioGalutinisBalas) {
    Studentas studentas("Jonas", "Jonaitis", {8, 10, 6}, 9);
    EXPECT_DOUBLE_EQ(studentas.galutinisVid(), 8.6);
}

TEST(StudentasTest, MedianosGalutinisBalas) {
    Studentas studentas("Jonas", "Jonaitis", {8, 10, 6}, 9);
    EXPECT_DOUBLE_EQ(studentas.galutinisMed(), 8.6);
}

TEST(StudentasTest, KopijavimoKonstruktorius) {
    Studentas originalas("Jonas", "Jonaitis", {8, 10, 6}, 9);

    Studentas kopija(originalas);

    EXPECT_EQ(kopija.vardas(), "Jonas");
    EXPECT_EQ(kopija.pavarde(), "Jonaitis");
    EXPECT_EQ(kopija.namuDarbai(), (vector<double>{8, 10, 6}));
    EXPECT_DOUBLE_EQ(kopija.egzaminas(), 9);
    EXPECT_DOUBLE_EQ(kopija.galutinisVid(), 8.6);
    EXPECT_DOUBLE_EQ(kopija.galutinisMed(), 8.6);
}

TEST(StudentasTest, KopijavimoOperatorius) {
    Studentas originalas("Jonas", "Jonaitis", {8, 10, 6}, 9);
    Studentas kopija;
    kopija = originalas;

    EXPECT_EQ(kopija.vardas(), "Jonas");
    EXPECT_EQ(kopija.pavarde(), "Jonaitis");
    EXPECT_EQ(kopija.namuDarbai(), (vector<double>{8, 10, 6}));
    EXPECT_DOUBLE_EQ(kopija.egzaminas(), 9);
    EXPECT_DOUBLE_EQ(kopija.galutinisVid(), 8.6);
    EXPECT_DOUBLE_EQ(kopija.galutinisMed(), 8.6);
}

TEST(StudentasTest, PerkelimoKonstruktoriusPerkeliaINaujaIrIstrinaSenoObjektoDuomenis) {
    Studentas originalas("Jonas", "Jonaitis", {8, 10, 6}, 9);

    Studentas perkeltas(move(originalas));

    EXPECT_EQ(perkeltas.vardas(), "Jonas");
    EXPECT_EQ(perkeltas.pavarde(), "Jonaitis");
    EXPECT_EQ(perkeltas.namuDarbai(), (vector<double>{8, 10, 6}));
    EXPECT_DOUBLE_EQ(perkeltas.egzaminas(), 9);
    EXPECT_DOUBLE_EQ(perkeltas.galutinisVid(), 8.6);
    EXPECT_DOUBLE_EQ(perkeltas.galutinisMed(), 8.6);

    EXPECT_TRUE(originalas.namuDarbai().empty());
    EXPECT_DOUBLE_EQ(originalas.egzaminas(), 0);
    EXPECT_DOUBLE_EQ(originalas.galutinisVid(), 0);
    EXPECT_DOUBLE_EQ(originalas.galutinisMed(), 0);
}

TEST(StudentasTest, PerkelimoOperatorius) {
    Studentas originalas("Jonas", "Jonaitis", {8, 10, 6}, 9);
    Studentas perkeltas;
    perkeltas = move(originalas);

    EXPECT_EQ(perkeltas.vardas(), "Jonas");
    EXPECT_EQ(perkeltas.pavarde(), "Jonaitis");
    EXPECT_EQ(perkeltas.namuDarbai(), (vector<double>{8, 10, 6}));
    EXPECT_DOUBLE_EQ(perkeltas.egzaminas(), 9);
    EXPECT_DOUBLE_EQ(perkeltas.galutinisVid(), 8.6);
    EXPECT_DOUBLE_EQ(perkeltas.galutinisMed(), 8.6);

    EXPECT_TRUE(originalas.namuDarbai().empty());
    EXPECT_DOUBLE_EQ(originalas.egzaminas(), 0);
    EXPECT_DOUBLE_EQ(originalas.galutinisVid(), 0);
    EXPECT_DOUBLE_EQ(originalas.galutinisMed(), 0);
}

TEST(StudentasTest, IvestiesOperatorius) {
    istringstream in("Ona Onaite");
    Studentas studentas;
    in >> studentas;
    EXPECT_EQ(studentas.vardas(), "Ona");
    EXPECT_EQ(studentas.pavarde(), "Onaite");
}

TEST(StudentasTest, IsvestiesOperatorius) {
    Studentas studentas("Jonas", "Jonaitis", {8, 10, 6}, 9);
    ostringstream out;
    out << studentas;
    EXPECT_NE(out.str().find("Jonas"), string::npos);
    EXPECT_NE(out.str().find("Jonaitis"), string::npos);
    EXPECT_NE(out.str().find("8.60"), string::npos);
}