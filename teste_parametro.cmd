@echo off
echo Parametro recebido: %~1

if "%~1"=="teste123" (
    echo TESTE OK
    exit /b 0
)

echo TESTE FALHOU
exit /b 1