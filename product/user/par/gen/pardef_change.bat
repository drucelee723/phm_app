
@echo off
setlocal enabledelayedexpansion
set file=src\project\par\par_def.c
set file_tmp=src\project\par\par_def_1.c
set source1=T_PAR tPar

set replaced1=T_PAR tPar __attribute__ ((section (".DMA_SECTION")))

for /f "delims=" %%i in (%file%) do (
    set str=%%i
        set "str=!str:%source1%=%replaced1%!"
        echo !str!>>%file_tmp%
)
move "%file_tmp%" "%file%"
