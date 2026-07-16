#pragma once

#ifdef OBJECTS_EXPORT
#define OBJECTSDLL_API __declspec(dllexport)
#else
#define OBJECTSDLL_API __declspec(dllimport)
#endif
