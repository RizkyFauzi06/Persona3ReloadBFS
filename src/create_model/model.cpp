#include <iostream>
#include "C:\Coding\Persona3ReloadBFS\src\create_model\model.h"
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include "C:\Coding\Persona3ReloadBFS\PersonaDataset\arcana.h"
#include "C:\Coding\Persona3ReloadBFS\include\json.hpp"

using json = nlohmann::json;
std::unordered_map<std::string, Persona> PersonaDB;
std::unordered_map<std::string, std::vector<Persona>> PersonaByArcana;

// Hash Map untuk memudahkan memanggil persona apa nanti di BFS.
std::unordered_map<std::string, int>arcanaIndex = {
    {"Fool", 0},{"Magician", 1},{"Priestess", 2},{"Empress",3},{"Emperor",4},
    {"Hierophant", 5},{"Lovers", 6},{"Chariot",7},{"Justice", 8},{"Hermit",9},
    {"Fortune", 10}, {"Strength",11},{"Hanged",12},{"Death", 13},{"Temperance",14},
    {"Devil",15},{"Tower",16},{"Star",17},{"Moon",18},{"Sun",19},{"Judgement",20},
    {"Aeon", 21}
}; 

// Ukuran matriks konstan 22x22
const int ARCANA_COUNT = 22;

// Matriks Fusi 2D Resmi Persona 3 Reload (Transkrip Akurat)
std::string fusionChart[ARCANA_COUNT][ARCANA_COUNT] = {
    /* 0: Fool */       {"Fool", "Hierophant", "Magician", "Star", "Temperance", "Hanged", "Justice", "Emperor", "Lovers", "Priestess", "Strength", "Death", "Devil", "Fortune", "Chariot", "Hermit", "Moon", "Devil", "Empress", "Judgement", "Aeon", "Death"},
    /* 1: Magician */   {"Hierophant", "Magician", "Justice", "Hanged", "Lovers", "Hermit", "Chariot", "Devil", "Hierophant", "Moon", "Lovers", "Emperor", "Fool", "Priestess", "Justice", "Temperance", "Chariot", "Strength", "Strength", "Empress", "Star", "Sun"},
    /* 2: Priestess */  {"Magician", "Justice", "Priestess", "Temperance", "Justice", "Lovers", "Magician", "Fool", "Lovers", "Strength", "Hanged", "Moon", "Hierophant", "Justice", "Fortune", "Emperor", "Empress", "Emperor", "Star", "Hierophant", "Hanged", "Empress"},
    /* 3: Empress */    {"Star", "Hanged", "Temperance", "Empress", "Chariot", "Tower", "Moon", "Hermit", "Emperor", "Sun", "Strength", "Fool", "Star", "Lovers", "Hierophant", "Tower", "Devil", "Priestess", "Aeon", "Emperor", "Lovers", "Priestess"},
    /* 4: Emperor */    {"Temperance", "Lovers", "Justice", "Chariot", "Emperor", "Strength", "Chariot", "Devil", "Hanged", "Hierophant", "Star", "Magician", "Death", "Hermit", "Star", "Moon", "Strength", "Hierophant", "Lovers", "Temperance", "Sun", "Fortune"},
    /* 5: Hierophant */ {"Hanged", "Hermit", "Lovers", "Tower", "Strength", "Hierophant", "Magician", "Justice", "Fool", "Chariot", "Moon", "Fortune", "Strength", "Fortune", "Hermit", "Priestess", "Temperance", "Moon", "Magician", "Tower", "Emperor", "Sun"},
    /* 6: Lovers */     {"Justice", "Chariot", "Magician", "Moon", "Chariot", "Magician", "Lovers", "Priestess", "Emperor", "Fool", "Temperance", "Hermit", "Justice", "Hanged", "Death", "Star", "Sun", "Death", "Empress", "Devil", "Moon", "Tower"},
    /* 7: Chariot */    {"Emperor", "Devil", "Fool", "Hermit", "Devil", "Justice", "Priestess", "Chariot", "Magician", "Lovers", "Priestess", "Temperance", "Strength", "Hierophant", "Hermit", "Hanged", "Star", "Fortune", "Temperance", "Strength", "Empress", "Hermit"},
    /* 8: Justice */    {"Lovers", "Hierophant", "Lovers", "Emperor", "Hanged", "Fool", "Emperor", "Magician", "Justice", "Magician", "Hanged", "Star", "Priestess", "Hermit", "Moon", "Temperance", "Sun", "Hermit", "Temperance", "Magician", "Fool", "Judgement"},
    /* 9: Hermit */     {"Priestess", "Moon", "Strength", "Sun", "Hierophant", "Chariot", "Fool", "Lovers", "Magician", "Hermit", "Justice", "Emperor", "Temperance", "Chariot", "Magician", "Strength", "Emperor", "Fool", "Hierophant", "Star", "Temperance", "Devil"},
    /* 10: Fortune */   {"Strength", "Lovers", "Hanged", "Strength", "Star", "Moon", "Temperance", "Priestess", "Hanged", "Justice", "Fortune", "Sun", "Magician", "Star", "Tower", "Empress", "Aeon", "Magician", "Death", "Judgement", "Sun", "Moon"},
    /* 11: Strength */  {"Death", "Emperor", "Moon", "Fool", "Magician", "Fortune", "Hermit", "Temperance", "Star", "Emperor", "Sun", "Strength", "Chariot", "Empress", "Moon", "Lovers", "Hanged", "Priestess", "Devil", "Lovers", "Devil", "Fool"},
    /* 12: Hanged */    {"Devil", "Fool", "Hierophant", "Star", "Death", "Strength", "Justice", "Strength", "Priestess", "Temperance", "Magician", "Chariot", "Hanged", "Strength", "Hierophant", "Priestess", "Death", "Empress", "Chariot", "Aeon", "Tower", "Death"},
    /* 13: Death */     {"Fortune", "Priestess", "Justice", "Lovers", "Hermit", "Fortune", "Hanged", "Hierophant", "Hermit", "Chariot", "Star", "Empress", "Strength", "Death", "Devil", "Tower", "Aeon", "Sun", "Hanged", "Justice", "Devil", ""},
    /* 14: Temperance */{"Chariot", "Justice", "Fortune", "Hierophant", "Star", "Hermit", "Death", "Hermit", "Moon", "Magician", "Tower", "Moon", "Hierophant", "Devil", "Temperance", "Fool", "Devil", "Fortune", "Priestess", "Chariot", "Empress", "Justice"},
    /* 15: Devil */     {"Hermit", "Temperance", "Emperor", "Tower", "Moon", "Priestess", "Star", "Hanged", "Temperance", "Strength", "Empress", "Lovers", "Priestess", "Tower", "Fool", "Devil", "Judgement", "Justice", "Fool", "Death", "Death", "Star"},
    /* 16: Tower */     {"Moon", "Chariot", "Empress", "Devil", "Strength", "Temperance", "Sun", "Star", "Sun", "Emperor", "Aeon", "Hanged", "Death", "Aeon", "Devil", "Judgement", "Tower", "Judgement", "Fortune", "Hierophant", "Aeon", "Sun"},
    /* 17: Star */      {"Devil", "Strength", "Emperor", "Priestess", "Hierophant", "Moon", "Death", "Fortune", "Hermit", "Fool", "Magician", "Priestess", "Empress", "Sun", "Fortune", "Justice", "Judgement", "Star", "Sun", "Justice", "Tower", "Judgement"},
    /* 18: Moon */      {"Empress", "Strength", "Star", "Aeon", "Lovers", "Magician", "Empress", "Temperance", "Temperance", "Hierophant", "Death", "Devil", "Chariot", "Hanged", "Priestess", "Fool", "Fortune", "Sun", "Moon", "Tower", "Fortune", "Judgement"},
    /* 19: Sun */       {"Judgement", "Empress", "Hierophant", "Emperor", "Temperance", "Tower", "Devil", "Strength", "Magician", "Star", "Judgement", "Lovers", "Aeon", "Justice", "Chariot", "Death", "Hierophant", "Justice", "Tower", "Sun", "Aeon", "Empress"},
    /* 20: Judgement */ {"Aeon", "Star", "Hanged", "Lovers", "Sun", "Emperor", "Moon", "Empress", "Fool", "Temperance", "Sun", "Devil", "Tower", "Devil", "Empress", "Death", "Aeon", "Tower", "Fortune", "Aeon", "Judgement", "Fool"},
    /* 21: Aeon */      {"Death", "Sun", "Empress", "Priestess", "Fortune", "Sun", "Tower", "Hermit", "Judgement", "Devil", "Moon", "Fool", "Death", "", "Justice", "Star", "Sun", "Judgement", "Judgement", "Empress", "Fool", "Aeon"}
};

// untuk mendapatkan Special fusion dengan cepat
// make key "ahan1+Bahan2", Value = "Hasil" dengan sesuai abjad agar tidak perliu menulis ulang setiap komposisi nya
std::unordered_map<std::string, std::string> specialFusion = {
    {"Barong+Rangda", "Shiva"},        // B lebih dulu dari R
    {"Orpheus+Thanatos", "Messiah"}    // O lebih dulu dari T
}; 




bool compareArcanaLevel(Persona a, Persona b){
        return a.base_level < b.base_level;
    }

void loadPersonaDatabase(){
    std::ifstream file("C:/Coding/Persona3ReloadBFS/PersonaDataset/persona.json"); // Buka file JSON menggunakan ifstream (Input File Stream)
    if(!file.is_open()){
        std::cerr << "Dataset Tidak Dapat Dibuka" << std::endl; // jika ngak kebuka lempar error.
    }
    // parsing isi file PersonaDataset/persona.json ke file json data
    json data;
    file >> data;
    //iterasi semua json yang ada di PersonaDataset/persona.json
    for(auto& [key,value] : data.items()){
        Persona P;
        P.nama_persona = key; // mengambil key (nama si persona di dataset nya)
        P.type_arcana = value["race"]; // mengambil arcana nya, dia dalam dataset di sebut Race
        P.base_level = value["lvl"]; // mengambil level dari si persona 

        PersonaDB[key] = P; //memasukkan dataset ke hash map agar cepat saat dicari.
        PersonaByArcana[P.type_arcana].push_back(P);
    }

    
    for(auto& [arcanaName, PersonaList] : PersonaByArcana){
        std::sort(PersonaList.begin(), PersonaList.end(), compareArcanaLevel);
    }   

    std::cout << "Berhasil memuat " << PersonaDB.size() << " Persona ke dalam memori." << std::endl;
}


