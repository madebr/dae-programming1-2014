#pragma once

#ifdef STRINGS_EXPORT
#define STRINGSSDLL_API __declspec(dllexport)
#else
#define STRINGSSDLL_API __declspec(dllimport)
#endif
