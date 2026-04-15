@echo off
setlocal
cd /d "%~dp0"
g++ main.cpp scene.cpp objects.cpp weather.cpp lighting.cpp camera.cpp input.cpp utils.cpp -o windmill_sim.exe -lfreeglut -lopengl32 -lglu32 -lwinmm -lgdi32
if errorlevel 1 (
  echo Build failed.
  exit /b 1
)
echo Built windmill_sim.exe
