#include <gtest/gtest.h>
#include "../Studentas.h"

TEST(StudentasTest, DefaultConstructor) {
    Studentas studentas1;
    EXPECT_EQ(studentas1.vardas(), "");
    EXPECT_EQ(studentas1.pavarde(), "");

    Studentas studentas2("Jonas", "Jonaitis");
    EXPECT_EQ(studentas2.vardas(), "Jonas");
    EXPECT_EQ(studentas2.pavarde(), "Jonaitis");
}

TEST(StudentasTest, Setteriai){
    Studentas studentas;

    studentas.setVardas("Jonas");
    EXPECT_EQ(studentas.vardas(), "Jonas");

    studentas.pridetiND(6.5);
    studentas.pridetiND(2);
    EXPECT_EQ(studentas.namuDarbai(), (vector<double>{6.5, 2}));

    studentas.setEgzaminas(7.2);
    EXPECT_EQ(studentas.egzaminas(), 7.2);
}

TEST(StudentasTest, VidurkioFunkcija){
    Studentas studentas1("Jonas", "Jonaitis", {8, 10, 6}, 9);
    EXPECT_DOUBLE_EQ(Vidurkis(studentas1), 8.6);

    Studentas studentas2("Jonas", "Jonaitis", {}, 9);
    EXPECT_DOUBLE_EQ(Vidurkis(studentas2), 5.4);
}

TEST(StudentasTest, MedianosFunkcija){
    Studentas studentas1("Jonas", "Jonaitis", {8, 10, 6}, 9);
    EXPECT_DOUBLE_EQ(Mediana(studentas1), 8.6);

    Studentas studentas2("Jonas", "Jonaitis", {}, 9);
    EXPECT_DOUBLE_EQ(Mediana(studentas2), 5.4);
}

TEST(StudentasTest, GalutinisBalas) {
    Studentas studentas("Jonas", "Jonaitis", {8, 10, 6}, 9);

    EXPECT_DOUBLE_EQ(studentas.galutinisVid(), 8.6);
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

TEST(StudentasTest, PerkelimoKonstruktorius) {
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
    perkeltas = originalas;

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