
#ifndef HEXHEX_EXPORT_H
#define HEXHEX_EXPORT_H

#ifdef HEXHEX_STATIC_DEFINE
#  define HEXHEX_EXPORT
#  define HEXHEX_NO_EXPORT
#else
#  ifndef HEXHEX_EXPORT
#    ifdef HexHex_EXPORTS
        /* We are building this library */
#      define HEXHEX_EXPORT 
#    else
        /* We are using this library */
#      define HEXHEX_EXPORT 
#    endif
#  endif

#  ifndef HEXHEX_NO_EXPORT
#    define HEXHEX_NO_EXPORT 
#  endif
#endif

#ifndef CMAKE_HEXHEX_DEPRECATED
#  define CMAKE_HEXHEX_DEPRECATED __declspec(deprecated)
#endif

#ifndef CMAKE_HEXHEX_DEPRECATED_EXPORT
#  define CMAKE_HEXHEX_DEPRECATED_EXPORT HEXHEX_EXPORT CMAKE_HEXHEX_DEPRECATED
#endif

#ifndef CMAKE_HEXHEX_DEPRECATED_NO_EXPORT
#  define CMAKE_HEXHEX_DEPRECATED_NO_EXPORT HEXHEX_NO_EXPORT CMAKE_HEXHEX_DEPRECATED
#endif

/* NOLINTNEXTLINE(readability-avoid-unconditional-preprocessor-if) */
#if 0 /* DEFINE_NO_DEPRECATED */
#  ifndef CMAKE_HEXHEX_NO_DEPRECATED
#    define CMAKE_HEXHEX_NO_DEPRECATED
#  endif
#endif

#endif /* HEXHEX_EXPORT_H */
