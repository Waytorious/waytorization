@echo off
gcc -shared -o lib1.dll first.c
gcc -shared -o lib2.dll second.c
gcc main.c -o main.exe
main.exe
pause
