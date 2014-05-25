// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//  are changed infrequently
//

#pragma once

// Change these values to use different versions
#define WINVER		0x0500
#define _WIN32_WINNT	0x0501
#define _WIN32_IE	0x0501
#define _RICHEDIT_VER	0x0200

#define EXCUTESPY //CSpyProcess 생성 여부

//#define CONTENTLOCALSERVER //CSocketServer

//디버그 출력 클래스 생성 여부
#define DEBBUGWRITE //CDebugDlg

#define WM_GESTURE  0x119

//atl 베이스 클래스
#include <atlbase.h>
//CString 클래스 사용
#include <atlstr.h>
//#define _WTL_NO_WTYPES
#include <atltypes.h>

#include <atlapp.h>
extern CAppModule _Module;
//윈도우 기반의 기본 클래스
#include <atlwin.h>
// MSG_WM_ 메시지를 사용하기 위한 클래스
#include <atlcrack.h>

//다이얼로그 기반 기본 클래스
#include <atlframe.h>
#include <atlctrls.h>
#include <atldlgs.h>
#include <atlcoll.h>
//COleDateTime 클래스
#include <ATLComTime.h>

//STL 관련 클래스
#include <vector>
#include <deque>
#include <queue>
#include <algorithm>
//이미지 관련 클래스
#include <atlimage.h> //CImage Class 사용

using namespace std;

#include <UrlMon.h>
//음악재생 
#include <mmsystem.h> 
//ftp 서버
#include <WinInet.h>
//Ms xml 파서
#include <MsXml2.h>

#undef BOOLAPI
#undef SECURITY_FLAG_IGNORE_CERT_DATE_INVALID
#undef SECURITY_FLAG_IGNORE_CERT_CN_INVALID

#define URL_COMPONENTS URL_COMPONENTS_ANOTHER
#define URL_COMPONENTSA URL_COMPONENTSA_ANOTHER
#define URL_COMPONENTSW URL_COMPONENTSW_ANOTHER

#define LPURL_COMPONENTS LPURL_COMPONENTS_ANOTHER
#define LPURL_COMPONENTSA LPURL_COMPONENTS_ANOTHER
#define LPURL_COMPONENTSW LPURL_COMPONENTS_ANOTHER

#define INTERNET_SCHEME INTERNET_SCHEME_ANOTHER
#define LPINTERNET_SCHEME LPINTERNET_SCHEME_ANOTHER

#define HTTP_VERSION_INFO HTTP_VERSION_INFO_ANOTHER
#define LPHTTP_VERSION_INFO LPHTTP_VERSION_INFO_ANOTHER

#include <winhttp.h>

#undef URL_COMPONENTS
#undef URL_COMPONENTSA
#undef URL_COMPONENTSW

#undef LPURL_COMPONENTS
#undef LPURL_COMPONENTSA
#undef LPURL_COMPONENTSW

#undef INTERNET_SCHEME
#undef LPINTERNET_SCHEME

#undef HTTP_VERSION_INFO
#undef LPHTTP_VERSION_INFO


//미이어 플레이어 상위버전을 위한 h 파일
//영상
#include <strmif.h>
//다이렉트 화면
#include <d3d9.h>
//상위 필터 해더파일
#include <vmr9.h>
//미디어 플레이어 임포트
#import <wmp.dll> named_guids raw_interfaces_only
//#include <mpconfig.h>
#include "InfiniteGlobal/InfiniteGlobal.h"
#include "TempletHelper/TempletHelper.h"
#include "ImageLoadApi/ImageLoadApi.h"
//Help Class
#include "HelpClass/MyHelpClass.h"
//전역 API
#include "GlobalApi/GlobalApi.h"
//MultiTimer
#include "MultiMediaTimer/MultiMediaTimer.h"
//리소스 해더파일
#include "resource.h"
//저장소
#include "Storage/Storage.h"
//윈도우 베이스 클래스
#include "BaseClass/BaseClass.h"
//버튼 Sub 베이스 클래스
#include "SubButton/SubButton.h"
//static sub 베이스 클래스
#include "SubStatic/SubStatic.h"
//combo sub 베이스 클래스
#include "SubCombo/SubCombo.h"
//combo sub 베이스 클래스
#include "SubEdit/SubEdit.h"
//인터페이스 선언 클래스
#include "DlgInterface/IDlgInterface.h"
#include "DlgInterface/DlgInterfaceImpl.h"
//사운드 플레이 객체
#include "SoundPlay/SoundPlay.h"
//DShow
#include "DShowPlay/DShowPlay.h"
#include "DShowPlay/DShowPlay1.h"
//xml 파싱 모듈
#include "xml/Markup.h"
#include "xml/MSXmlParser.h"
//htpp
#include "HttpClient/HttpApi.h"
//Url File Download
#include "UrlFileDownload/UrlStatusCallback.h"
#include "UrlFileDownload/UrlFileDownload.h"
//ftp 파일 다운로드
#include "FtpClient/FtpAsyncCallback.h"
#include "FtpClient/FtpFileDownload.h"

//시리얼 통신
#include "Serial/Serial.h"

//Network 클래스
#include "Network/Network.h"

//
#include "HtmlViewDlg/HtmlViewDlg.h"

//#import "c:/windows/system32/macromed/Flash/Flash32_11_7_700_169.ocx"
//using ShockwaveFlashObjects::IShockwaveFlash;
//입력 폼 구성
#include "InputDlg/InputDlg.h"
//디버그 Log 출력
#include "DebugDlg/DebugDlg.h"


#if defined _M_IX86
  #pragma comment(linker, "/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='x86' publicKeyToken='6595b64144ccf1df' language='*'\"")
#elif defined _M_IA64
  #pragma comment(linker, "/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='ia64' publicKeyToken='6595b64144ccf1df' language='*'\"")
#elif defined _M_X64
  #pragma comment(linker, "/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='amd64' publicKeyToken='6595b64144ccf1df' language='*'\"")
#else
  #pragma comment(linker, "/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")
#endif

