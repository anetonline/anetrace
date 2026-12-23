#ifndef OPENDOORS_HPP
#define OPENDOORS_HPP

// The native header includes the Windows SDK. Keep its min/max macros
// away from the standard library, even if OpenDoor.h was included first.
#ifdef _WIN32
#pragma push_macro("NOMINMAX")
#pragma push_macro("min")
#pragma push_macro("max")
#ifndef NOMINMAX
#define NOMINMAX
#endif
#undef min
#undef max
#endif

#include <OpenDoor.h>
#include "opendoors/types.hpp"
#include "opendoors/text.hpp"
#include "opendoors/door.hpp"

#ifdef _WIN32
#pragma pop_macro("max")
#pragma pop_macro("min")
#pragma pop_macro("NOMINMAX")
#endif
#endif
