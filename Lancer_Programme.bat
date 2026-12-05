@echo off
title GestionStock Pro S3 - Compilation et Execution
echo ============================================================
echo   Compilation de GestionStock (FS Tetouan - S3)
echo   Abarghache Mohamed Reda ^& Zekhnini Mohamed Amine
echo ============================================================
echo.

where gcc >nul 2>nul
if %errorlevel% neq 0 (
    if exist "C:\Program Files\CodeBlocks\MinGW\bin\gcc.exe" (
        set "PATH=%PATH%;C:\Program Files\CodeBlocks\MinGW\bin"
    ) else if exist "C:\Program Files (x86)\CodeBlocks\MinGW\bin\gcc.exe" (
        set "PATH=%PATH%;C:\Program Files (x86)\CodeBlocks\MinGW\bin"
    ) else if exist "C:\MinGW\bin\gcc.exe" (
        set "PATH=%PATH%;C:\MinGW\bin"
    ) else (
        echo [ERREUR] Compilateur GCC introuvable.
        echo Ouvrez directement GestionStock.cbp dans Code::Blocks et appuyez sur F9.
        pause
        exit /b 1
    )
)

gcc -Wall -Wextra main.c interface.c produits.c ventes_fichier.c -o gestion_stock.exe
if %errorlevel% neq 0 (
    echo.
    echo [ERREUR] La compilation a echoue.
    pause
    exit /b 1
)

echo [OK] Compilation reussie ! Lancement du programme...
timeout /t 1 >nul
gestion_stock.exe
pause
