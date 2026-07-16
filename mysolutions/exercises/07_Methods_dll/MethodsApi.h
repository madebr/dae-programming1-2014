#pragma once

#ifdef METHODS_EXPORT
#define METHODSDLL_API __declspec(dllexport)
#else
#define METHODSDLL_API __declspec(dllimport)
#endif
