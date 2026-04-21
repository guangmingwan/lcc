#if defined(__GNUC__)
  #define LAVA_NATIVE_COMPILED 1
  #define LAVA_WIDTH 128
  #define LAVA_HEIGHT 128
  #define LAVA_COLOR 4
  #define LAVA_ENCODING_UTF8 1
  #include "../../common/lava_rt_native.h"
  #include "../../common/lavax_native_begin.h"
#else

#width 128
#height 128
#color 4
#bigram
#encoding utf8

#endif
#include "main.c" //纯lavax的游戏逻辑
#if defined(__GNUC__)
  #include "../../common/lavax_native_end.h"
#endif

/* On Linux, we need a regular main function that calls SDL_main */
#if defined(__GNUC__) && defined(__linux__)
  #undef main /* Don't rename this main function! */
  extern int SDL_main(int argc, char *argv[]);
  int main(int argc, char *argv[]) {
      return SDL_main(argc, argv);
  }
#endif
