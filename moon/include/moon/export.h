#ifndef MOON_INCLUDE_MOON_EXPORT_H
#define MOON_INCLUDE_MOON_EXPORT_H

#if defined (_WIN32) && defined(MOON_SHARED_LIBRARY)
#if defined (MOON_BUILDING_LIBRARY)
#define MOON_API __declspec(dllimport)
#else
#define MOON_API __declspec(dllimport)
#endif

#elif defined (__GNUC__) && defined (MOON_SHARED_LIBRARY)
#define MOON_API __attribute__((visibility("default")))

#else
#define MOON_API
#endif

#endif