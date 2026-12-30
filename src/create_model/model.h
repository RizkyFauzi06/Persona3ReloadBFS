#ifndef MODEL_H
#define MODEL_H

#include <string>
#include <vector>
#include <unordered_map>

// Struct didefinisikan di sini agar semua file yang meng-include model.h mengenali tipe data ini
struct Persona {
    std::string nama_persona;
    std::string type_arcana;
    int base_level;
};

// Kata kunci 'extern' memberitahu compiler: "Variabel ini ada, tapi isinya dideklarasikan di file .cpp"
extern std::unordered_map<std::string, Persona> PersonaDB;
extern std::unordered_map<std::string, std::vector<Persona>> PersonaByArcana;

// Deklarasi fungsi
void loadPersonaDatabase();

#endif