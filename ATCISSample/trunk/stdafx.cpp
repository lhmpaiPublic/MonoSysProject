// stdafx.cpp : source file that includes just the standard includes
//	Baseclass.pch will be the pre-compiled header
//	stdafx.obj will contain the pre-compiled type information

#include "stdafx.h"

#if (_ATL_VER < 0x0700)
#include <atlimpl.cpp>
#endif //(_ATL_VER < 0x0700)

#pragma comment(lib, "Wlanapi.lib")
#pragma comment(lib, "Ws2_32.lib")
//#pragma comment(lib, "AQdeviceDll.lib")
#pragma comment(lib, "Urlmon.lib")
#pragma comment(lib, "Wininet.lib")
#pragma comment(lib, "strmiids.lib")
#pragma comment(lib, "quartz.lib")
#pragma comment(lib, "D3D9.lib")


