#ifndef PERSONA_FUSION
#define PERSONA_FUSION
#include "C:\Coding\Persona3ReloadBFS\src\create_model\model.h"
#include <string>


extern std::unordered_set<std::string> specialFusionsList;
extern bool isSpecialFusion(const std::string& nama);
extern std::string ArcanaResult(std::string Persona1,  std::string Persona2);
extern int getTargetLevel(int level1, int level2);
extern Persona runFusion(Persona p1, Persona p2);

#endif