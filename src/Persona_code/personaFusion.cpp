#include <iostream>
#include <unordered_set>
#include "C:\Coding\Persona3ReloadBFS\PersonaDataset\arcana.h"
#include "C:\Coding\Persona3ReloadBFS\src\create_model\model.h"
#include <string>

//special fusion ngak boleh di ambil sebagai path yang valid
std::unordered_set<std::string> specialFusionsList = {
    "Pale Rider", "Alice", "Black Frost", "Flauros", "Daisoujou", 
    "Trumpeter", "Kohryu", "Norn", "Susano-o", "Baal Zebul", 
    "Sandalphon", "Metatron", "Beelzebub", "Shiva", "Vishnu", 
    "Masakado", "Thanatos", "Orpheus Telos", "Messiah", "Lucifer", "Helel",
    "Neko Shogun", "Cross Demon",
    // tambahan agar sama dengan PersonaDataset/specialRecipes.json
    "Fortuna", "Arsene", "Parvati", "Mada", "Mara", "Asura", "Satanael"
};

bool isSpecialFusion(const std::string& nama) {
    return specialFusionsList.find(nama) != specialFusionsList.end();
}

std::string ArcanaResult(std::string Persona1, std::string Persona2){
    return fusionChart[arcanaIndex[Persona1]][arcanaIndex[Persona2]];
}

int getTargetLevel(int level1, int Level2){
    return ((level1 + Level2 ) / 2) + 1;
}

Persona runFusion(Persona p1, Persona p2){
    std::string ArcanaFusionresult= ArcanaResult(p1.type_arcana,p2.type_arcana); // ambil result Arcana nya
    if (ArcanaFusionresult == "" || ArcanaFusionresult == "None") {
        return {"", "", 0};
    }

    int levelTarget = getTargetLevel(p1.base_level, p2.base_level); // Cari Target levelnya
    const std::vector<Persona>& candidateList = PersonaByArcana[ArcanaFusionresult]; // Ambil kandidat list persona yang arcananya sama

    if(p1.type_arcana == p2.type_arcana){ // jika arcana nya sama antara 2 fusion 
        for(int i = candidateList.size() - 1; i >= 0; i--){
            if(candidateList[i].base_level < levelTarget){
                if(candidateList[i].nama_persona != p1.nama_persona 
                    && candidateList[i].nama_persona != p2.nama_persona 
                    && !isSpecialFusion(candidateList[i].nama_persona)){
                    return candidateList[i];
                }
            }
        }
    }else{
        for(int i = 0; i < candidateList.size(); i++){
            if(candidateList[i].base_level >= levelTarget){ // karena bisa saja di level yang sama
                if(candidateList[i].nama_persona != p1.nama_persona 
                    && candidateList[i].nama_persona != p2.nama_persona 
                    && !isSpecialFusion(candidateList[i].nama_persona)){ // logic yang sama dnegan diaatas
                    return candidateList[i];
                }
            }
        }
    }

    return {"", "", 0};

}