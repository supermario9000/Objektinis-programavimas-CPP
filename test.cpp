#define CATCH_CONFIG_MAIN
#include "programaVektoriai.cpp"
#include "catch.hpp"

vector<stud> s, nuskriaustieji, rimtuoliai;

TEST_CASE("Main testing loop") {
    REQUIRE(skaityk(s));
    REQUIRE(padalinti(s, nuskriaustieji, rimtuoliai)); //duomenu nerikiuosiu testuodamas kitas realizacijas. Rikiavimas greitas procesas tai nera esmes
    REQUIRE(spausfail(nuskriaustieji, rimtuoliai)); // isves i failus nuskriaustu ir rimtuoliu studentus
}

TEST_CASE("Unit case tests") {
    REQUIRE(testClass()); //5 metodu taisykles tikrinimas is programaVektoriai.cpp
}