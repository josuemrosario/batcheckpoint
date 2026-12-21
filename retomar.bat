
@echo off

cd /d "%~dp0"

echo ==================================
echo BATCHECKPOINT - RETOMANDO
echo ==================================

batcheckpoint.exe executar-todos teste_reboot.json

exit /b %errorlevel%
