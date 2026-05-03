#if defined(__GNUC__)
  #define LAVA_NATIVE_COMPILED 1
  #define LAVA_WIDTH 160
  #define LAVA_HEIGHT 128
  #define LAVA_COLOR 4
  #define LAVA_ENCODING_UTF8 1
  #include "../../../common/lava_rt_native.h"
  #include "../../../common/lavax_native_begin.h"
#endif

#include "main.c"

#if defined(__GNUC__)
  #include "../../../common/lavax_native_end.h"
#endif

#if defined(__GNUC__) && defined(__linux__)
  #undef main
  extern int SDL_main(int argc, char *argv[]);

  int main(int argc, char *argv[])
  {
      return SDL_main(argc, argv);
  }
#endif
