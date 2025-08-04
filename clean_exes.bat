@echo off
echo Removendo executaveis antigos...

set CURRENT_EXE=RetangulosManipulator.exe
for %%f in (*.exe) do (
    if not "%%f"=="%CURRENT_EXE%" (
        echo Removendo: %%f
        del "%%f"
    )
)

echo Limpeza concluida!
pause