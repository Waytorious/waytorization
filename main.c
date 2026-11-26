#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#define LIB1 "lib1.dll"
#define LIB2 "lib2.dll"

void LoadRun(const char *s) {
    void *lib = LoadLibrary(s);
    if (!lib) {
        printf("cannot open library '%s'\n", s);
        return;
    }
    void (*fun)(void) = (void (*)(void))GetProcAddress((HINSTANCE)lib, "func");
    if (fun == NULL) {
        printf("cannot load function func\n");
    } else {
        fun();
    }
    FreeLibrary((HINSTANCE)lib);
}
#else
#include <dlfcn.h>
#ifdef __APPLE__
#define LIB1 "./lib1.dylib"
#define LIB2 "./lib2.dylib"
#else
#define LIB1 "./lib1.so"
#define LIB2 "./lib2.so"
#endif

void LoadRun(const char *s) {
    void *lib = dlopen(s, RTLD_LAZY);
    if (!lib) {
        printf("cannot open library '%s'\n", s);
        return;
    }
    void (*fun)(void) = (void (*)(void))dlsym(lib, "func");
    if (fun == NULL) {
        printf("cannot load function func\n");
    } else {
        fun();
    }
    dlclose(lib);
}
#endif

int main() {
    srand(time(NULL));
    int a;

    while (1) {
        printf("1 - массив\n2 - матрица\n3 - выход\n");
        printf("Выбор: ");
        if (scanf("%d", &a) != 1 || a == 3) {
            break;
        }

        if (a == 1) LoadRun(LIB1);
        if (a == 2) LoadRun(LIB2);
    }

    return 0;
}
