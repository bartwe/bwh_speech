@echo off
setlocal

cd /d "%~dp0\.."

cl /nologo /TC /W4 /WX /I. tests\smoke.c /Fo"%TEMP%\bwh_speech_smoke_c.obj" /Fe"%TEMP%\bwh_speech_smoke_c.exe"
if errorlevel 1 exit /b 1
"%TEMP%\bwh_speech_smoke_c.exe"
if errorlevel 1 exit /b 1

cl /nologo /TP /W4 /WX /I. tests\smoke_cpp.cpp /Fo"%TEMP%\bwh_speech_smoke_cpp.obj" /Fe"%TEMP%\bwh_speech_smoke_cpp.exe"
if errorlevel 1 exit /b 1
"%TEMP%\bwh_speech_smoke_cpp.exe"
if errorlevel 1 exit /b 1

cl /nologo /TC /W4 /WX /I. /c tests\dll_build.c /Fo"%TEMP%\bwh_speech_dll_build_c.obj"
if errorlevel 1 exit /b 1

cl /nologo /TP /W4 /WX /I. /c tests\dll_build.c /Fo"%TEMP%\bwh_speech_dll_build_cpp.obj"
if errorlevel 1 exit /b 1

if not "%ARPABET_H_DIR%"=="" (
  cl /nologo /TC /W4 /WX /I. /I"%ARPABET_H_DIR%" tests\companion_arpabet.c /Fo"%TEMP%\bwh_speech_companion.obj" /Fe"%TEMP%\bwh_speech_companion.exe"
  if errorlevel 1 exit /b 1
  "%TEMP%\bwh_speech_companion.exe"
  if errorlevel 1 exit /b 1
)

echo MSVC checks passed
