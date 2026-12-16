@echo off
g++ -std=c++17 -Wall -Wextra dungeon_crawler_sprites.cpp -Iraylib/include -Lraylib/lib -lraylib -lopengl32 -lgdi32 -lwinmm -o dungeon_crawler_sprites.exe
if %ERRORLEVEL% NEQ 0 pause
