#pragma once

#ifdef METHODSADV_EXPORT
#define METHODSADVDLL_API __declspec(dllexport)
#else
#define METHODSADVDLL_API __declspec(dllimport)
#endif
