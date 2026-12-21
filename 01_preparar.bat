@echo off

echo ==================================
echo ETAPA 1 - PREPARACAO
echo ==================================

mkdir "%~dp0instalacao" 2>nul

echo Programa instalado (simulacao) > "%~dp0instalacao\programa1.txt"

echo Preparacao concluida!

exit /b 0