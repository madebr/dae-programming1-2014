#pragma once

#ifdef IMPROVEDDAEENGINEDLL_EXPORTS
#define DAEDLL_API __declspec(dllexport)
#else
#define DAEDLL_API __declspec(dllimport)
#endif
