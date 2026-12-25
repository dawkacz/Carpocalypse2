#ifndef C2_STRING_H
#define C2_STRING_H

#include <string.h>

#ifdef _MSC_VER
#define strcasecmp _stricmp
#define strncasecmp _strnicmp
#endif

#ifdef _WIN32
#define c2_memicmp _memicmp
#else
#include <strings.h>
/* The game only compares text with it, without a '\0' inside, where the two do the same. */
#define c2_memicmp strncasecmp
#endif

#endif /* C2_STRING_H */
