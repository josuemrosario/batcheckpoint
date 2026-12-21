
@echo off

echo ==================================
echo ETAPA 2 - PREPARANDO REINICIO
echo ==================================

REM Registrar retomada automatica no Windows

reg add "HKCU\Software\Microsoft\Windows\CurrentVersion\RunOnce" ^
 /v BatCheckpoint ^
 /t REG_SZ ^
 /d "\"%~dp0retomar.bat\"" ^
 /f

if errorlevel 1 (
    echo ERRO AO CONFIGURAR RETOMADA
    exit /b 1
)

REM Marcar checkpoint antes do reinicio

"%~dp0batcheckpoint.exe" concluir "%~dp0teste_reboot.json" reiniciar

if errorlevel 1 (
    echo ERRO AO REGISTRAR CHECKPOINT
    exit /b 1
)

echo.
echo Reiniciando computador em 30 segundos...

shutdown /r /t 30 /c "Teste de retomada do BATCHECKPOINT"

timeout /t 99999 /nobreak >nul

exit /b 0
