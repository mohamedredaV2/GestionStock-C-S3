@echo off
title Push vers GitHub - Projet GestionStock S3
echo ============================================================
echo   ENVOI AUTOMATIQUE DU PROJET SUR GITHUB
echo   Abarghache Mohamed Reda ^& Zekhnini Mohamed Amine
echo ============================================================
echo.

where git >nul 2>nul
if %errorlevel% neq 0 (
    echo [ERREUR] Git n'est pas installe sur ce PC.
    echo Telechargez Git sur : https://git-scm.com/downloads
    pause
    exit /b 1
)

if not exist ".git" (
    echo [1/5] Initialisation du depot Git...
    git init
    set /p USER_NAME="Entrez votre nom GitHub (ex: Abarghache Mohamed Reda) : "
    set /p USER_EMAIL="Entrez votre email GitHub : "
    git config user.name "%USER_NAME%"
    git config user.email "%USER_EMAIL%"
    echo.
    set /p REPO_URL="Collez le lien HTTPS de votre depot GitHub (ex: https://github.com/pseudo/GestionStock-C-S3.git) : "
    git branch -M main
    git remote add origin "%REPO_URL%"
    echo.
    echo [2/5] Ajout de tous les fichiers...
    git add .
    echo [3/5] Creation du commit initial...
    git commit -m "Projet Gestion de Stock C S3 - Version initiale"
    echo [4/5] Envoi vers GitHub (connectez-vous dans le navigateur si demande)...
    git push -u origin main
) else (
    echo Depot Git deja initialise. Mise a jour vers GitHub...
    set /p COMMIT_MSG="Message de mise a jour (ex: Correction affichage) : "
    git add .
    git commit -m "%COMMIT_MSG%"
    git push
)

echo.
echo [5/5] Termine ! Verifiez votre depot sur github.com.
pause
