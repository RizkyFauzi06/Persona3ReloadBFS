#include <iostream>
#include <vector>
#include <queue>
#include <unordered_set>
#include <string>
#include <chrono>
#include <algorithm>
#include "C:\Coding\Persona3ReloadBFS\src\create_model\model.h"
#include "C:\Coding\Persona3ReloadBFS\src\Persona_code\personaFusion.h"

struct state
{
    std::vector<Persona> inventoryPemain; //list persona yang ada di inventori kita
    std::vector<std::string> pathFusion; // apa saja hasil persona yang sudah di dapat
};
std::unordered_set<std::string> sudahDikunjungi; // untuk mengecek state apakah ada hasilfusion(edge) yang sudah dikunjungi

std::string KeySudahDikunjungi(std::vector<Persona> inventoryPemain){
    std::vector<std::string> namaPersonaHolder; // holder nama persona 
    for(size_t i = 0 ; i < inventoryPemain.size(); i++){
        namaPersonaHolder.push_back(inventoryPemain[i].nama_persona); // dari semua yang ada di inventory masukkan ke holder
    }

    std::sort(namaPersonaHolder.begin(), namaPersonaHolder.end()); //dari semua yang ada di holder urutkan sesuai abjad
    std::string key = "";
    for(size_t i = 0; i < namaPersonaHolder.size(); i++){ // loop dari semau yang ada di holder dan jadikan 
        key += namaPersonaHolder[i]; // satu string
        key += "_"; // dengan tambahan " _", jadi Pixie_Slime...dst..
    }

    return key; // return hasil nya.
}


int main(){
    //Load persona database
    loadPersonaDatabase();
    // bangun state object
    state startState;
    //Meminta input persona awal
    std::string namaPersonaAwal;
    int banyakPersonaAwal; 
    while (true) { 
        std::cout << "Berapa banyak Persona awal yang kamu miliki: ";
        if (std::cin >> banyakPersonaAwal && banyakPersonaAwal > 0) {
            std::cin.ignore(10000,'\n');
            break; // Input valid, keluar dari loop
        }
        std::cout << "[ERROR] Input tidak valid! Masukkan angka bulat positif.\n";
        std::cin.clear(); // Bersihkan status error cin
        std::cin.ignore(10000, '\n'); // Buang input yang salah
    }

    std::cout << "\nSebutkan Nama Persona awalmu (Perhatikan Huruf Besar/Kecil):\n";
    for(int  i= 0; i < banyakPersonaAwal; i++){ // looping banyak persona
        
        while(true){ // cek input nama setiap persona 
            std::cout << "Persona ke " << i + 1 << " : ";
            std::getline(std::cin, namaPersonaAwal); // dapatkan persona bahkanjika namanya di longkap
            if(PersonaDB.find(namaPersonaAwal) == PersonaDB.end()){ // jika nama persona ngak ada di database
                std::cout << "[ERROR] Persona '" << namaPersonaAwal << "' tidak ditemukan di database! Coba lagi.\n";
                continue; // lanjutkan loop while nya
            }
            bool sudahAdaNamaPersona = false; 
            for(size_t i = 0; i < startState.inventoryPemain.size(); i++){
                if(namaPersonaAwal == startState.inventoryPemain[i].nama_persona){ // jika nama persona tadi udah ada di set inventory
                    sudahAdaNamaPersona = true;
                    break; // break loop saat ini
                }
            }if(sudahAdaNamaPersona){
                std::cout << "[ERROR] Persona '" << namaPersonaAwal << "' sudah ada di inventori! Masukkan nama yang berbeda.\n";
                continue; // kirimkan error dan mulai lagi loop while nya
            } 
            startState.inventoryPemain.push_back(PersonaDB[namaPersonaAwal]);
            break; // jika aman kita lanjut ke loop persona selanjutnya
        }
    }
    std::string TargetPersona;

    while (true)
    {
        std::cout << "Sebutkan Nama persona Targetmu: "; 
        std::getline(std::cin,TargetPersona);
        if(PersonaDB.find(TargetPersona) == PersonaDB.end()){
            std::cout << "[ERROR] Persona Target '" << TargetPersona << "' tidak ditemukan!\n";
            continue;
        }
        if(isSpecialFusion(TargetPersona)){
            std::cout <<"[ERROR] Persona Target '" << TargetPersona << "' Adalah Fusion Special, Tolong ganti!\n";
            std::cout <<"[ERROR] Tolong ganti!, Karena Ini hanya di desain untuk Fusion Normal\n";
            continue;
        }
        break;
    }
    
    std::cout << "\n=========================================\n";
    std::cout << "Memulai pencarian BFS, mohon tunggu...\n";

    // mulai timer
    auto start_time = std::chrono::high_resolution_clock::now();
    long long nodes_explored = 0; // Penghitung node
    bool target_found = false;
   
    std::queue<state> q; // buat queue kita
    q.push(startState); // push start state kita
    sudahDikunjungi.insert(KeySudahDikunjungi(startState.inventoryPemain)); // dan masukkan persona inventoryPemain ke visited set.

    while(!q.empty()){
        state currentState = q.front(); // state saat ini adalah state paling depan dari queue
        q.pop(); // BIar state nya bergerak / berpindah pop yang lama
        nodes_explored++;

        const int MAX_NODES_LIMIT = 200000; // Batas aman 200 ribu node
        if (nodes_explored > MAX_NODES_LIMIT) {
            std::cout << "\n=========================================\n";
            std::cout << "PENCARIAN DIHENTIKAN PAKSA!\n";
            std::cout << "Batas maksimum " << MAX_NODES_LIMIT << " node terlampaui.\n";
            std::cout << "Kemungkinan besar target terlalu jauh atau tidak mungkin dicapai dari bahan tersebut.\n";
            std::cout << "=========================================\n";
            break;
        }

        if (nodes_explored % 10000 == 0) {
            std::cout << "\rNode dieksplorasi: " << nodes_explored << "..." << std::flush;
        }

        bool found = false; 
        //cek apakah target sudah ketmeu atau belum
        for(size_t i =0 ; i < currentState.inventoryPemain.size(); i++){
            if(currentState.inventoryPemain[i].nama_persona == TargetPersona){
                found = true;
            }
        }

        if(found){ // jika ketemu 
            target_found = true;
            auto end_time = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);

            // Bersihkan baris loading
            std::cout << "\r                                              \r"; 
            std::cout << "TARGET DITEMUKAN!\n";
            std::cout << "=========================================\n";
            std::cout << "Statistik Komputasi:\n";
            std::cout << "- Total Node Dievaluasi : " << nodes_explored << " state\n";
            std::cout << "- Waktu Eksekusi BFS    : " << duration.count() << " milidetik\n";
            std::cout << "=========================================\n";
            
            std::cout << "Jalur Fusi Terpendek:\n";
            for (size_t i = 0; i < currentState.pathFusion.size(); i++) {
                std::cout << "- " << currentState.pathFusion[i] << "\n";
            }
            break;
        }


        // jika tidak
        int n = currentState.inventoryPemain.size();
        for(int i = 0; i < n; i++){
            for(int j  = i + 1; j < n; j++){
                Persona P1 = currentState.inventoryPemain[i]; // bikin object persona 1 dan 2
                Persona P2 = currentState.inventoryPemain[j];
                Persona hasil = runFusion(P1,P2); // cari hasil fusion dari persona nya
                // cek apakah hasil fusi sudah ada di inventori (anggota himpunan harus unik)
                bool hasilSudahAda = false;
                for(size_t k = 0; k < currentState.inventoryPemain.size(); k++){
                    if(currentState.inventoryPemain[k].nama_persona == hasil.nama_persona){
                        hasilSudahAda = true;
                        break;
                    }
                }
                if(hasil.nama_persona != "" && !hasilSudahAda){  // jika ngak kosong dan belum ada di inventori
                    state nextState = currentState; // state selanjutnya (child)
                    nextState.inventoryPemain.push_back(hasil); // push semua persona yang dari si parent ke child
                    std::string stepStr = P1.nama_persona + " + " + P2.nama_persona + " -> " + hasil.nama_persona;
                    nextState.pathFusion.push_back(stepStr);
                    std::string sig = KeySudahDikunjungi(nextState.inventoryPemain);
                    if (sudahDikunjungi.find(sig) == sudahDikunjungi.end()) {
                        sudahDikunjungi.insert(sig); // Tandai sudah dikunjungi
                        q.push(nextState);   // Masukkan ke antrean BFS
                    }
                }
            }

        }

    }

    if (!target_found) {
        auto end_time = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
        
        std::cout << "\r                                              \r";
        std::cout << "Pencarian Selesai.\n";
        std::cout << "Target TIDAK BISA didapatkan dari kombinasi Persona tersebut.\n";
        std::cout << "Total Node Dievaluasi : " << nodes_explored << "\n";
        std::cout << "Waktu Eksekusi BFS    : " << duration.count() << " milidetik\n";
    }
    return 0;
}