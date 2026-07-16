#pragma once

#ifdef VARIABLES_EXPORT
#define VARIABLESDLL_API __declspec(dllexport)
#else
#define VARIABLESDLL_API __declspec(dllimport)
#endif
