@echo off
cls
echo Mengkompilasi program...
g++ src\main.cpp src\create_model\model.cpp src\Persona_code\personaFusion.cpp -o program_fusi.exe

if %ERRORLEVEL% EQU 0 (
    echo Kompilasi Sukses! Menjalankan program...
    echo ----------------------------------------
    program_fusi.exe
) else (
    echo.
    echo Kompilasi Gagal! Periksa pesan error di atas.
)