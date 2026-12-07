// Host executable: loads the test libraries (given as leading args), then runs every registered
// test through tauMain. Tau itself is linked as a shared library.
#include <stdio.h>
#include <string.h>
#ifdef _WIN32
    #include <windows.h>
    #define LOAD(p) ((void*)LoadLibraryA(p))
#else
    #include <dlfcn.h>
    #define LOAD(p) dlopen(p, RTLD_NOW | RTLD_GLOBAL)
#endif
#include <tau/tau.h>

int main(int argc, char** argv) {
    // Leading arguments ending in a library suffix are test libraries, the rest go to Tau.
    const char* tauArgs[64];
    int tauArgc = 0;
    tauArgs[tauArgc++] = argv[0];
    for(int i = 1; i < argc && tauArgc < 63; i++) {
        const size_t n = strlen(argv[i]);
        const int isLib = (n > 3 && (!strcmp(argv[i] + n - 3, ".so") || !strcmp(argv[i] + n - 4, ".dll")
                                     || !strcmp(argv[i] + n - 6, ".dylib")));
        if(isLib) {
            if(!LOAD(argv[i])) {
                fprintf(stderr, "Failed to load %s\n", argv[i]);
                return 255;
            }
        } else {
            tauArgs[tauArgc++] = argv[i];
        }
    }
    return tauMain(tauArgc, tauArgs);
}
