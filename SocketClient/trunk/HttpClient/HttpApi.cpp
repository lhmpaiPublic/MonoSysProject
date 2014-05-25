
#include "stdafx.h"
#include "HttpApi.h"

CString CHttpApi::hostname=_T("");
CHttpApi::CHttpApi():
hInternet(NULL)
,hHttp(NULL)
,hHttpData(NULL)
,hURL(NULL)
{
}
CHttpApi::~CHttpApi()
{
	if(hInternet)
	{
		InternetCloseHandle(hInternet); hInternet=NULL;
	}
	if(hHttp)
	{
		InternetCloseHandle(hHttp); hHttp=NULL;
	}
	if(hHttpData)
	{
		InternetCloseHandle(hHttpData); hHttpData=NULL;
	}
}
BOOL CHttpApi::initinternet(LPCTSTR _hostmane)
{
	hostname = _hostmane;
	if(hInternet==NULL)
	{
		hInternet=InternetOpen(_hostmane, INTERNET_OPEN_TYPE_PRECONFIG,	NULL, NULL, 0);
	}
// 	if(hInternet==NULL)
// 	{
// 		hInternet=InternetOpen(_hostmane, INTERNET_OPEN_TYPE_DIRECT,	NULL, NULL, 0);
// 	}
	if(hInternet==NULL)
	{
		return FALSE;
	}
	return TRUE;
}

BOOL CHttpApi::HttpDownloadString(CString URL, CString& _ReqData, BOOL butf8convert)
{
	if (hInternet == NULL) 
	{
		return FALSE;
	}
	if(hURL)
	{
		InternetCloseHandle(hURL); hURL = NULL;
	}
	hURL=InternetOpenUrl(hInternet,URL,NULL, 0, INTERNET_FLAG_RELOAD, 0);
	if (hURL == NULL)
	{
		return FALSE;
	}

	MSG Message;
	DWORD size;
	DWORD dwRead; //, Recv=0;

	char* buf = NULL;
	_ReqData=_T("");
	CString TempData=_T("");
	do 
	{
		InternetQueryDataAvailable( hURL, &size, 0, 0 );
		dwRead=0;
		if(size!=0)
		{
			buf = new char[size+1];
			memset(buf, 0, size+1);
			InternetReadFile( hURL, buf, size, &dwRead );
			TempData+=buf;
			delete buf;
		}
		if(PeekMessage(&Message, NULL, 0, 0, PM_REMOVE))
		{
			TranslateMessage(&Message);
			DispatchMessage(&Message);
		}
	} while (dwRead!=0);
	if(butf8convert)
	{
		_ReqData=CTypeChangHelp::decode_utf8(TempData.GetBuffer(0));
	}
	else
	{
		_ReqData = TempData;
	}
	if(hURL)
	{
		InternetCloseHandle(hURL); hURL = NULL;
	}
	return TRUE;
}
BOOL CHttpApi::HttpDownload(CString URL, CString LocalName)
{
	if (hInternet == NULL) 
	{
		return FALSE;
	}
	if(hURL)
	{
		InternetCloseHandle(hURL); hURL = NULL;
	}
	hURL=InternetOpenUrl(hInternet,URL,NULL, 0, INTERNET_FLAG_RELOAD, 0);
	if (hURL == NULL)
	{
		return FALSE;
	}
	MSG Message;
	HANDLE hFile;
	hFile = CreateFile( LocalName, GENERIC_WRITE, 0, NULL,
		CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );
	DWORD size;
	DWORD dwRead, dwWritten; //, Recv=0;
	char* buf = NULL;
	do 
	{
		InternetQueryDataAvailable( hURL, &size, 0, 0 );
		dwRead=0;
		if(size!=0)
		{
			buf = new char[size];
			InternetReadFile( hURL, buf, size, &dwRead );
			WriteFile( hFile, buf, dwRead, &dwWritten, NULL );
			delete buf;
		}
		if(PeekMessage(&Message, NULL, 0, 0, PM_REMOVE))
		{
			TranslateMessage(&Message);
			DispatchMessage(&Message);
		}
	} while (dwRead!=0);
	CloseHandle( hFile );
	if(hURL)
	{
		InternetCloseHandle(hURL); hURL = NULL;
	}
	return TRUE;
}
BOOL CHttpApi::UseHttpSendReqEx(HINTERNET hRequest, DWORD dwPostSize)
{
	INTERNET_BUFFERS BufferIn;
	DWORD dwBytesWritten;
	int n;
	BYTE pBuffer[1024];
	BOOL bRet;
	BufferIn.dwStructSize = sizeof( INTERNET_BUFFERS ); // Must be set or error will occur
	BufferIn.Next = NULL; 
	BufferIn.lpcszHeader = NULL;
	BufferIn.dwHeadersLength = 0;
	BufferIn.dwHeadersTotal = 0;
	BufferIn.lpvBuffer = NULL;                
	BufferIn.dwBufferLength = 0;
	BufferIn.dwBufferTotal = dwPostSize; // This is the only member used other than dwStructSize
	BufferIn.dwOffsetLow = 0;
	BufferIn.dwOffsetHigh = 0;
	if(!HttpSendRequestEx( hRequest, &BufferIn, NULL, 0, 0))
	{
		return FALSE;
	}
	FillMemory(pBuffer, 1024, 'D'); // Fill buffer with data
	bRet=TRUE;
	for(n=1; n<=(int)dwPostSize/1024 && bRet; n++)
	{
		bRet=InternetWriteFile( hRequest, pBuffer, 1024, &dwBytesWritten);
	}

	if(!bRet)
	{
		return FALSE;
	}
	if(!HttpEndRequest(hRequest, NULL, 0, 0))
	{
		return FALSE;
	}
	return TRUE;
}
BOOL CHttpApi::HttpConnectDownload(CString ObjName, CString LocalName)
{
	if (hInternet == NULL) 
	{
		return FALSE;
	}
	if(hHttp)
	{
		InternetCloseHandle(hHttp); hHttp = NULL;
	}
	if(hHttpData)
	{
		InternetCloseHandle(hHttpData); hHttpData=NULL;
	}
	char szExtraInfo [MAX_PATH];
	char szHostName  [MAX_PATH];
	char szPassword  [MAX_PATH];
	char szScheme  [MAX_PATH];
	char szUrlPath  [MAX_PATH * 4];
	char szUserName  [MAX_PATH];

	URL_COMPONENTS   urlcomponent;
	urlcomponent.dwExtraInfoLength = MAX_PATH;
	urlcomponent.dwHostNameLength = MAX_PATH;
	urlcomponent.dwPasswordLength = MAX_PATH;
	urlcomponent.dwSchemeLength  = MAX_PATH;
	urlcomponent.dwStructSize  = sizeof(URL_COMPONENTS);
	urlcomponent.dwUrlPathLength = MAX_PATH * 4;
	urlcomponent.dwUserNameLength = MAX_PATH;
	urlcomponent.lpszExtraInfo  = szExtraInfo;
	urlcomponent.lpszHostName  = szHostName;
	urlcomponent.lpszPassword  = szPassword;
	urlcomponent.lpszScheme   = szScheme;
	urlcomponent.lpszUrlPath  = szUrlPath;
	urlcomponent.lpszUserName  = szUserName;
	urlcomponent.nPort    = 0;
	//urlcomponent.nScheme = 0;
	::InternetCrackUrl(ObjName, sizeof(URL_COMPONENTS), NULL, &urlcomponent);

	urlcomponent.nScheme;
	hHttp=InternetConnect(hInternet,urlcomponent.lpszHostName,urlcomponent.nPort,
		urlcomponent.lpszUserName,
		urlcomponent.lpszPassword,
		INTERNET_SERVICE_HTTP
		,0,0);
	if (hHttp == NULL)
	{
		return FALSE;
	}
	hHttpData = HttpOpenRequest(hHttp, _T("POST"), ObjName, NULL, NULL, NULL, INTERNET_FLAG_NO_CACHE_WRITE, 0);
	if (hHttpData == NULL)
	{
		return FALSE;
	}
	if(UseHttpSendReqEx(hHttpData, 2048))
	{
		HANDLE hFile;
		hFile = CreateFile( LocalName, GENERIC_WRITE, 0, NULL,
			CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );
		DWORD size;
		DWORD dwRead, dwWritten; //, Recv=0;
		char* buf = NULL;
		do 
		{
			InternetQueryDataAvailable( hHttpData, &size, 0, 0 );
			buf = new char[size];
			InternetReadFile( hHttpData, buf, size, &dwRead );
			WriteFile( hFile, buf, dwRead, &dwWritten, NULL );
			delete buf;

		} while (dwRead!=0);
		CloseHandle( hFile );
	}
	if(hHttp)
	{
		InternetCloseHandle(hHttp); hHttp = NULL;
	}
	if(hHttpData)
	{
		InternetCloseHandle(hHttpData); hHttpData=NULL;
	}
	return TRUE;
}
BOOL CHttpApi::HttpConnectUpload(CString ObjName, CString LocalName)
{
	if (hInternet == NULL) 
	{
		return FALSE;
	}
	if(hHttp)
	{
		InternetCloseHandle(hHttp); hHttp = NULL;
	}
	if(hHttpData)
	{
		InternetCloseHandle(hHttpData); hHttpData=NULL;
	}
	char szExtraInfo [MAX_PATH];
	char szHostName  [MAX_PATH];
	char szPassword  [MAX_PATH];
	char szScheme  [MAX_PATH];
	char szUrlPath  [MAX_PATH * 4];
	char szUserName  [MAX_PATH];

	URL_COMPONENTS   urlcomponent;
	urlcomponent.dwExtraInfoLength = MAX_PATH;
	urlcomponent.dwHostNameLength = MAX_PATH;
	urlcomponent.dwPasswordLength = MAX_PATH;
	urlcomponent.dwSchemeLength  = MAX_PATH;
	urlcomponent.dwStructSize  = sizeof(URL_COMPONENTS);
	urlcomponent.dwUrlPathLength = MAX_PATH * 4;
	urlcomponent.dwUserNameLength = MAX_PATH;
	urlcomponent.lpszExtraInfo  = szExtraInfo;
	urlcomponent.lpszHostName  = szHostName;
	urlcomponent.lpszPassword  = szPassword;
	urlcomponent.lpszScheme   = szScheme;
	urlcomponent.lpszUrlPath  = szUrlPath;
	urlcomponent.lpszUserName  = szUserName;
	urlcomponent.nPort    = 0;
	//urlcomponent.nScheme = 0;
	::InternetCrackUrl(ObjName, sizeof(URL_COMPONENTS), NULL, &urlcomponent);

	urlcomponent.nScheme;
	hHttp=InternetConnect(hInternet,urlcomponent.lpszHostName,urlcomponent.nPort,
		urlcomponent.lpszUserName,
		urlcomponent.lpszPassword,
		INTERNET_SERVICE_HTTP
		,0,0);
	if (hHttp == NULL)
	{
		return FALSE;
	}
	HANDLE hFile = CreateFile( LocalName, GENERIC_READ, FILE_SHARE_READ, NULL,
		OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );
	if(hFile == INVALID_HANDLE_VALUE)
	{
		return FALSE;
	}

	INTERNET_BUFFERS BufferIn = {0};
	BYTE pBuffer[1024];

	hHttpData = HttpOpenRequest(hHttp, _T("POST"), urlcomponent.lpszUrlPath, NULL,
		NULL,NULL, INTERNET_FLAG_KEEP_CONNECTION && INTERNET_FLAG_NO_CACHE_WRITE, 0);
	if (hHttpData == NULL)
	{
		return FALSE;
	}


	DWORD dwBytesRead;
	DWORD dwBytesWritten;
	DWORD sum = 0;
	BufferIn.dwStructSize = sizeof( INTERNET_BUFFERS);
	BufferIn.dwBufferTotal = GetFileSize(hFile, NULL);


	if(HttpSendRequestEx(hHttpData, &BufferIn, NULL, 0, 0))
	{
		do 
		{
			SetFilePointer( hFile, sum, NULL, FILE_BEGIN );
			if(!(ReadFile(hFile, pBuffer, sizeof(pBuffer), &dwBytesRead, NULL)))
			{
				break;
			}
			InternetSetFilePointer( hHttpData, sum, NULL, FILE_BEGIN, 0 );

			if(!(InternetWriteFile(hHttpData, pBuffer, dwBytesRead, &dwBytesWritten)))
			{
				break;
			}
			sum += dwBytesWritten;
		} while (dwBytesRead == sizeof(pBuffer));

		HttpEndRequest(hHttpData, NULL, 0, 0);
	}
	CloseHandle( hFile );
	if(hHttp)
	{
		InternetCloseHandle(hHttp); hHttp = NULL;
	}
	if(hHttpData)
	{
		InternetCloseHandle(hHttpData); hHttpData=NULL;
	}
	return TRUE;
}
BOOL CHttpApi::HttpConnectUpload2(CString ObjName, CString LocalName)
{
	if (hInternet == NULL) 
	{
		return FALSE;
	}
	if(hHttp)
	{
		InternetCloseHandle(hHttp); hHttp = NULL;
	}
	if(hHttpData)
	{
		InternetCloseHandle(hHttpData); hHttpData=NULL;
	}
	char szExtraInfo [MAX_PATH];
	char szHostName  [MAX_PATH];
	char szPassword  [MAX_PATH];
	char szScheme  [MAX_PATH];
	char szUrlPath  [MAX_PATH * 4];
	char szUserName  [MAX_PATH];

	URL_COMPONENTS   urlcomponent;
	urlcomponent.dwExtraInfoLength = MAX_PATH;
	urlcomponent.dwHostNameLength = MAX_PATH;
	urlcomponent.dwPasswordLength = MAX_PATH;
	urlcomponent.dwSchemeLength  = MAX_PATH;
	urlcomponent.dwStructSize  = sizeof(URL_COMPONENTS);
	urlcomponent.dwUrlPathLength = MAX_PATH * 4;
	urlcomponent.dwUserNameLength = MAX_PATH;
	urlcomponent.lpszExtraInfo  = szExtraInfo;
	urlcomponent.lpszHostName  = szHostName;
	urlcomponent.lpszPassword  = szPassword;
	urlcomponent.lpszScheme   = szScheme;
	urlcomponent.lpszUrlPath  = szUrlPath;
	urlcomponent.lpszUserName  = szUserName;
	urlcomponent.nPort    = 0;
	//urlcomponent.nScheme = 0;
	::InternetCrackUrl(ObjName, sizeof(URL_COMPONENTS), NULL, &urlcomponent);

	urlcomponent.nScheme;
	hHttp=InternetConnect(hInternet,urlcomponent.lpszHostName,urlcomponent.nPort,
		urlcomponent.lpszUserName,
		urlcomponent.lpszPassword,
		INTERNET_SERVICE_HTTP
		,0,0);
	if (hHttp == NULL)
	{
		return FALSE;
	}
	HANDLE hFile = CreateFile( LocalName, GENERIC_READ, FILE_SHARE_READ, NULL,
		OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );
	if(hFile == INVALID_HANDLE_VALUE)
	{
		return FALSE;
	}

	INTERNET_BUFFERS BufferIn = {0};
	BYTE pBuffer[1024];

	hHttpData = HttpOpenRequest(hHttp, _T("PUT"), LocalName, NULL,
		NULL,NULL, 0, 0);
	if (hHttpData == NULL)
	{
		return FALSE;
	}

	DWORD dwBytesRead;
	DWORD dwBytesWritten;
	DWORD sum = 0;
	BufferIn.dwStructSize = sizeof( INTERNET_BUFFERS);
	BufferIn.dwBufferTotal = GetFileSize(hFile, NULL);

	if(HttpSendRequestEx(hHttpData, &BufferIn, NULL, HSR_INITIATE, 0))
	{
		do 
		{
			SetFilePointer( hFile, sum, NULL, FILE_BEGIN );
			if(!(ReadFile(hFile, pBuffer, sizeof(pBuffer), &dwBytesRead, NULL)))
			{
				break;
			}
			InternetSetFilePointer( hHttpData, sum, NULL, FILE_BEGIN, 0 );

			if(!(InternetWriteFile(hHttpData, pBuffer, dwBytesRead, &dwBytesWritten)))
			{
				break;
			}
			sum += dwBytesWritten;
		} while (dwBytesRead == sizeof(pBuffer));
		CloseHandle( hFile );
		HttpEndRequest(hHttpData, NULL, 0, 0);
	}
	if(hHttp)
	{
		InternetCloseHandle(hHttp); hHttp = NULL;
	}
	if(hHttpData)
	{
		InternetCloseHandle(hHttpData); hHttpData=NULL;
	}
	return TRUE;
}
void CHttpApi::HttpPutFile(LPCTSTR URL)
{
	HINTERNET hInternet, hURL, hRequest;

	// 연결
	hInternet = InternetOpen( hostname, INTERNET_OPEN_TYPE_PRECONFIG, NULL, NULL, 0);
	if ( hInternet == NULL )
	{
		//MessageBox( NULL, "인터넷이 연결되어 있지 않습니다.", "Warning", MB_OK);
		if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("httpputfile"));
		return; 
	}
	char szExtraInfo [MAX_PATH]={0,};
	char szHostName  [MAX_PATH]={0,};
	char szPassword  [MAX_PATH]={0,};
	char szScheme  [MAX_PATH]={0,};
	char szUrlPath  [MAX_PATH * 4]={0,};
	char szUserName  [MAX_PATH]={0,};

	URL_COMPONENTS   urlcomponent;
	urlcomponent.dwExtraInfoLength = MAX_PATH;
	urlcomponent.dwHostNameLength = MAX_PATH;
	urlcomponent.dwPasswordLength = MAX_PATH;
	urlcomponent.dwSchemeLength  = MAX_PATH;
	urlcomponent.dwStructSize  = sizeof(URL_COMPONENTS);
	urlcomponent.dwUrlPathLength = MAX_PATH * 4;
	urlcomponent.dwUserNameLength = MAX_PATH;
	urlcomponent.lpszExtraInfo  = szExtraInfo;
	urlcomponent.lpszHostName  = szHostName;
	urlcomponent.lpszPassword  = szPassword;
	urlcomponent.lpszScheme   = szScheme;
	urlcomponent.lpszUrlPath  = szUrlPath;
	urlcomponent.lpszUserName  = szUserName;
	urlcomponent.nPort    = 0;
	//urlcomponent.nScheme = 0;
	::InternetCrackUrl(URL, _tcslen(URL), NULL, &urlcomponent);

	urlcomponent.nScheme;
	hURL=InternetConnect(hInternet,urlcomponent.lpszHostName,urlcomponent.nPort,
		urlcomponent.lpszUserName,
		urlcomponent.lpszPassword,
		INTERNET_SERVICE_HTTP
		,0,0);
	if ( hURL==NULL )
	{
		InternetCloseHandle( hInternet );
		//MessageBox( NULL, "서버오류로 연결할 수 없습니다.", "Warning", MB_OK);
		if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("httpServer"));
		return;
	}

	INTERNET_BUFFERS        iBuf = {0};
	iBuf.dwStructSize = sizeof( INTERNET_BUFFERS );

	hRequest = HttpOpenRequest( hURL, _T("POST"), urlcomponent.lpszUrlPath, _T("HTTP/1.1"), NULL, NULL, INTERNET_FLAG_NO_CACHE_WRITE, 0 );
	if ( !hRequest )
	{
		InternetCloseHandle( hURL );
		InternetCloseHandle( hInternet );
		//MessageBox( NULL, "Request open Failed", "Warning", MB_OK);
		if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("httpRequestOpen"));
		return;
	}
	char *szHeader = "Content-Type: application/x-www-form-urlencoded";
	char* postdt = "222222222";

	if(HttpSendRequest(hRequest, szHeader, (DWORD)strlen(szHeader), (LPVOID)postdt, (DWORD)strlen(postdt))!=1)
	{
		//MessageBox( NULL, "SendRequest Failed", "warning", MB_OK);
		if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("httpSendRequest"));
	}
	HANDLE hFile;
	hFile = CreateFile( _T("POSTtxt.html"), GENERIC_WRITE, 0, NULL,
		CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );
	DWORD size;
	DWORD dwRead, dwWritten; //, Recv=0;
	char* buf = NULL;
	do 
	{
		InternetQueryDataAvailable( hRequest, &size, 0, 0 );
		buf = new char[size];
		InternetReadFile( hRequest, buf, size, &dwRead );
		WriteFile( hFile, buf, dwRead, &dwWritten, NULL );
		delete buf;

	} while (dwRead!=0);
	CloseHandle( hFile );
	InternetCloseHandle( hRequest );
	InternetCloseHandle( hInternet );
	InternetCloseHandle( hURL );

}
//---------------------------------------------------------------------------||

//-- Post_Query

//---------------------------------------------------------------------------||

BOOL CHttpApi::Post_Query (LPCTSTR pszURL, LPCTSTR pszInBuffer)
{
	HINTERNET hSession, hConnect, hRequest;

	hSession=InternetOpen(hostname, INTERNET_OPEN_TYPE_PRECONFIG,NULL, NULL, 0);
	if(hSession == NULL)
	{
		return FALSE;
	}
	char szExtraInfo [MAX_PATH]={0,};
	char szHostName  [MAX_PATH]={0,};
	char szPassword  [MAX_PATH]={0,};
	char szScheme  [MAX_PATH]={0,};
	char szUrlPath  [MAX_PATH * 4]={0,};
	char szUserName  [MAX_PATH]={0,};

	URL_COMPONENTS   urlcomponent;
	urlcomponent.dwExtraInfoLength = MAX_PATH;
	urlcomponent.dwHostNameLength = MAX_PATH;
	urlcomponent.dwPasswordLength = MAX_PATH;
	urlcomponent.dwSchemeLength  = MAX_PATH;
	urlcomponent.dwStructSize  = sizeof(URL_COMPONENTS);
	urlcomponent.dwUrlPathLength = MAX_PATH * 4;
	urlcomponent.dwUserNameLength = MAX_PATH;
	urlcomponent.lpszExtraInfo  = szExtraInfo;
	urlcomponent.lpszHostName  = szHostName;
	urlcomponent.lpszPassword  = szPassword;
	urlcomponent.lpszScheme   = szScheme;
	urlcomponent.lpszUrlPath  = szUrlPath;
	urlcomponent.lpszUserName  = szUserName;
	urlcomponent.nPort    = 0;
	//urlcomponent.nScheme = 0;
	::InternetCrackUrl(pszURL, _tcslen(pszURL), NULL, &urlcomponent);

	hConnect = InternetConnectA(hSession, urlcomponent.lpszHostName, urlcomponent.nPort, NULL, NULL, INTERNET_SERVICE_HTTP, 0,0);
	if(hConnect == NULL)
	{
		return FALSE;
	}

	hRequest = HttpOpenRequest(hConnect, _T("POST"), urlcomponent.lpszUrlPath,  HTTP_VERSION, NULL, 0, INTERNET_FLAG_RELOAD | INTERNET_FLAG_DONT_CACHE | INTERNET_FLAG_NO_COOKIES, 0);
	if(hRequest == NULL)
	{
		return FALSE;
	}

	LPCTSTR szContentType=TEXT("Content-Type: application/x-www-form-urlencoded\r\n");

	if(HttpSendRequest(hRequest, szContentType, _tcslen(szContentType), (LPVOID)pszInBuffer, _tcslen(pszInBuffer)) == FALSE)
	{
		DWORD dr = GetLastError();
		return FALSE;
	} 

// 	HANDLE hFile;
// 	hFile = CreateFile( _T("POSTtxt.html"), GENERIC_WRITE, 0, NULL,
// 		CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );
// 	DWORD size;
// 	DWORD dwRead, dwWritten; //, Recv=0;
// 	char* buf = NULL;
// 	do 
// 	{
// 		InternetQueryDataAvailable( hRequest, &size, 0, 0 );
// 		buf = new char[size];
// 		InternetReadFile( hRequest, buf, size, &dwRead );
// 		WriteFile( hFile, buf, dwRead, &dwWritten, NULL );
// 		delete buf;
// 
// 	} while (dwRead!=0);
// 	CloseHandle( hFile );

	InternetCloseHandle(hRequest);
	InternetCloseHandle(hConnect);
	InternetCloseHandle(hSession);
	return TRUE;
}
//---------------------------------------------------------------------------||

//-- Get_Query

//---------------------------------------------------------------------------||

BOOL CHttpApi::Get_Query (LPCTSTR pszURL, LPCTSTR pszInBuffer)
{
	HINTERNET hSession, hConnect, hRequest;

	hSession=InternetOpen(hostname, INTERNET_OPEN_TYPE_PRECONFIG,NULL, NULL, 0);
	if(hSession == NULL)
	{
		return FALSE;
	}
	char szExtraInfo [MAX_PATH]={0,};
	char szHostName  [MAX_PATH]={0,};
	char szPassword  [MAX_PATH]={0,};
	char szScheme  [MAX_PATH]={0,};
	char szUrlPath  [MAX_PATH * 4]={0,};
	char szUserName  [MAX_PATH]={0,};

	URL_COMPONENTS   urlcomponent;
	urlcomponent.dwExtraInfoLength = MAX_PATH;
	urlcomponent.dwHostNameLength = MAX_PATH;
	urlcomponent.dwPasswordLength = MAX_PATH;
	urlcomponent.dwSchemeLength  = MAX_PATH;
	urlcomponent.dwStructSize  = sizeof(URL_COMPONENTS);
	urlcomponent.dwUrlPathLength = MAX_PATH * 4;
	urlcomponent.dwUserNameLength = MAX_PATH;
	urlcomponent.lpszExtraInfo  = szExtraInfo;
	urlcomponent.lpszHostName  = szHostName;
	urlcomponent.lpszPassword  = szPassword;
	urlcomponent.lpszScheme   = szScheme;
	urlcomponent.lpszUrlPath  = szUrlPath;
	urlcomponent.lpszUserName  = szUserName;
	urlcomponent.nPort    = 0;
	//urlcomponent.nScheme = 0;
	::InternetCrackUrl(pszURL, _tcslen(pszURL), NULL, &urlcomponent);

	hConnect = InternetConnectA(hSession, urlcomponent.lpszHostName, urlcomponent.nPort, NULL, NULL, INTERNET_SERVICE_HTTP, 0,0);
	if(hConnect == NULL)
	{
		return FALSE;
	}
	CString getUri = urlcomponent.lpszUrlPath;
	getUri+="?";
	getUri += pszInBuffer;
	hRequest = HttpOpenRequest(hConnect, _T("GET"), getUri,  HTTP_VERSION, NULL, 0, 0, 0);
	if(hRequest == NULL)
	{
		return FALSE;
	}

	//LPCTSTR szContentType=TEXT("Content-Type: application/x-www-form-urlencoded\r\n");

	if(HttpSendRequest(hRequest,/* szContentType*/NULL, /*_tcslen(szContentType)*/0, /*(LPVOID)pszInBuffer*/NULL,/* _tcslen(pszInBuffer)*/0) == FALSE)
	{
		DWORD dr = GetLastError();
		return FALSE;
	} 

// 	HANDLE hFile;
// 	hFile = CreateFile( _T("POSTtxt.html"), GENERIC_WRITE, 0, NULL,
// 		CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );
// 	DWORD size;
// 	DWORD dwRead, dwWritten; //, Recv=0;
// 	char* buf = NULL;
// 	do 
// 	{
// 		InternetQueryDataAvailable( hRequest, &size, 0, 0 );
// 		buf = new char[size];
// 		InternetReadFile( hRequest, buf, size, &dwRead );
// 		WriteFile( hFile, buf, dwRead, &dwWritten, NULL );
// 		delete buf;
// 
// 	} while (dwRead!=0);
// 	CloseHandle( hFile );

	InternetCloseHandle(hRequest);
	InternetCloseHandle(hConnect);
	InternetCloseHandle(hSession);
	return TRUE;
}

BOOL CHttpApi::UploadFile(LPCTSTR lpszFilePath, LPCTSTR lpszFileName, LPCTSTR lpResponseName)
{
	m_strBoundary = _T("kljsladfjlkasjdfljasdkfj");

	BOOL bResult = FALSE;
	INTERNET_BUFFERS BufferIn;

	HINTERNET hInternet = ::InternetOpen(hostname, INTERNET_OPEN_TYPE_PRECONFIG, 0, 0, 0);

	if(hInternet == NULL)
		return FALSE;

	HINTERNET hConnection = InternetConnect(hInternet, "192.168.10.177", 8080, NULL, NULL, INTERNET_SERVICE_HTTP, 0, 0);
	if(hConnection == NULL)
	{
		::InternetCloseHandle(hInternet);
		return FALSE;
	}

	HINTERNET hRequest = ::HttpOpenRequest(hConnection, _T("POST"), "file_upload.jsp", NULL, NULL, NULL, INTERNET_FLAG_NO_CACHE_WRITE, 0);
	if(hRequest == NULL)
	{
		::InternetCloseHandle(hConnection);
		::InternetCloseHandle(hInternet);
		return FALSE;
	}


	// HTTP Header
	_bstr_t strHeader;
	strHeader  = _T("Content-Type: multipart/form-data; boundary=");
	strHeader += (LPCTSTR)m_strBoundary;

	::HttpAddRequestHeaders(hRequest, (LPCTSTR)strHeader, -1, 0);



	// Part Header
	_bstr_t  strFilePartHead("--");
	strFilePartHead += (LPCTSTR)m_strBoundary;
	strFilePartHead += "\r\nContent-Disposition: form-data; name=\"attfile\"; filename=\"";
	strFilePartHead += lpszFileName;
	strFilePartHead += "\"\r\nContent-Type: application/octet-stream\r\n\r\n";



	// Part Tail
	_bstr_t  strFilePartTail("\r\n");
	strFilePartTail += "--";
	strFilePartTail += (LPCTSTR)m_strBoundary;
	strFilePartTail += "--\r\n";



	BufferIn.dwStructSize = sizeof(INTERNET_BUFFERS);
	BufferIn.dwHeadersLength = lstrlen((LPCTSTR)strHeader);
	BufferIn.dwHeadersTotal  = lstrlen((LPCTSTR)strHeader);
	BufferIn.lpcszHeader     = (LPCTSTR)strHeader;
	BufferIn.lpvBuffer       = NULL;
	BufferIn.Next            = NULL;
	BufferIn.dwBufferLength  = 0;
	BufferIn.dwBufferTotal   = GetFileSize2(lpszFilePath) + strlen((LPCSTR)strFilePartHead) + strlen((LPCSTR)strFilePartTail);
	BufferIn.dwOffsetHigh    = 0;
	BufferIn.dwOffsetLow     = 0;



	if(!::HttpSendRequestEx(hRequest, &BufferIn, NULL, 0, NULL))
	{
		DWORD dwError = GetLastError();

		::InternetCloseHandle(hRequest);
		::InternetCloseHandle(hConnection);
		::InternetCloseHandle(hInternet);
		return FALSE;
	}



	// Send Header(반드시 LPCSTR 타입으로 LPCTSTR 타입이면 UNICODE 시 오류)
	DWORD dwWritten = 0;
	InternetWriteFile(hRequest, (LPCVOID)(LPCSTR)strFilePartHead, strlen((LPCSTR)strFilePartHead), &dwWritten);



	// Send File content
	WriteFile2(hRequest, lpszFilePath);



	// Send Tailer(반드시 LPCSTR 타입으로 LPCTSTR 타입이면 UNICODE 시 오류)
	InternetWriteFile(hRequest, (LPCVOID)(LPCSTR)strFilePartTail, strlen((LPCSTR)strFilePartTail), &dwWritten);





	// 이 문장을 빼먹으면 아래 InternetQueryDataAvailable 실행 시 12019 오류 발생
	// 몇 시간 동안 삽질했음.
	::HttpEndRequest(hRequest, NULL, 0, NULL);


	HANDLE hFile;
	hFile = CreateFile( lpResponseName, GENERIC_WRITE, 0, NULL,
		CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );
	DWORD size;
	DWORD dwRead2, dwWritten2; //, Recv=0;
	char* buf = NULL;
	do 
	{
		InternetQueryDataAvailable( hRequest, &size, 0, 0 );
		buf = new char[size];
		InternetReadFile( hRequest, buf, size, &dwRead2 );
		WriteFile( hFile, buf, dwRead2, &dwWritten2, NULL );
		delete buf;

	} while (dwRead2!=0);
	CloseHandle( hFile );

	HttpEndRequest(hRequest, NULL, 0, 0);

	InternetCloseHandle(hRequest);
	InternetCloseHandle(hConnection);
	InternetCloseHandle(hInternet);

	return bResult;
}


BOOL CHttpApi::WriteFile2(HINTERNET hInternet, LPCTSTR lpszFilePath)
{
	BYTE chBuff[4096];
	DWORD dwRead = 0;
	DWORD dwWrite = 0;
	DWORD dwErrorCode = 0;
	BOOL  bResult = TRUE;

	HANDLE hFile = CreateFile(lpszFilePath, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);

	if(hFile == INVALID_HANDLE_VALUE)
	{
		dwErrorCode = GetLastError();
		return FALSE;
	}

	while(ReadFile(hFile, (LPVOID)chBuff, 4096, &dwRead, NULL))
	{
		if(dwRead == 0)
			break;

		if(InternetWriteFile(hInternet, (LPCVOID)chBuff, dwRead, &dwWrite) == FALSE)
		{
			bResult = FALSE;
			break;
		}
	}

	CloseHandle(hFile);

	return bResult;
}

DWORD CHttpApi::GetFileSize2(LPCTSTR lpszFilePath)
{
	DWORD dwLength = 0;
	HANDLE hFile = CreateFile(lpszFilePath, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);

	if(hFile != INVALID_HANDLE_VALUE)
	{
		BY_HANDLE_FILE_INFORMATION  FileInfo;
		GetFileInformationByHandle(hFile, &FileInfo);
		dwLength = FileInfo.nFileSizeLow;
	}

	CloseHandle(hFile);

	return dwLength;
}

BOOL CHttpApi::Request_Server(char * pszURL, char * pszInBuffer, char ** pszOutBuffer)
{
	HINTERNET hSession, hConnect, hRequest;
//	char * pszTmp;

	hSession=InternetOpen(hostname, INTERNET_OPEN_TYPE_PRECONFIG,NULL, NULL, 0);
	if(hSession == NULL)
	{
		return FALSE;
	}
	char szExtraInfo [MAX_PATH]={0,};
	char szHostName  [MAX_PATH]={0,};
	char szPassword  [MAX_PATH]={0,};
	char szScheme  [MAX_PATH]={0,};
	char szUrlPath  [MAX_PATH * 4]={0,};
	char szUserName  [MAX_PATH]={0,};

	URL_COMPONENTS   urlcomponent;
	urlcomponent.dwExtraInfoLength = MAX_PATH;
	urlcomponent.dwHostNameLength = MAX_PATH;
	urlcomponent.dwPasswordLength = MAX_PATH;
	urlcomponent.dwSchemeLength  = MAX_PATH;
	urlcomponent.dwStructSize  = sizeof(URL_COMPONENTS);
	urlcomponent.dwUrlPathLength = MAX_PATH * 4;
	urlcomponent.dwUserNameLength = MAX_PATH;
	urlcomponent.lpszExtraInfo  = szExtraInfo;
	urlcomponent.lpszHostName  = szHostName;
	urlcomponent.lpszPassword  = szPassword;
	urlcomponent.lpszScheme   = szScheme;
	urlcomponent.lpszUrlPath  = szUrlPath;
	urlcomponent.lpszUserName  = szUserName;
	urlcomponent.nPort    = 0;
	//urlcomponent.nScheme = 0;
	::InternetCrackUrl(pszURL, _tcslen(pszURL), NULL, &urlcomponent);

	hConnect = InternetConnectA(hSession, urlcomponent.lpszHostName, urlcomponent.nPort, NULL, NULL, INTERNET_SERVICE_HTTP, 0,0);
	if(hConnect == NULL)
	{
		return FALSE;
	}

	hRequest = HttpOpenRequest(hConnect, _T("POST"), urlcomponent.lpszUrlPath,  HTTP_VERSION, NULL, 0, INTERNET_FLAG_RELOAD | INTERNET_FLAG_DONT_CACHE | INTERNET_FLAG_NO_COOKIES, 0);
	if(hRequest == NULL)
	{
		return FALSE;
	}
	// 	DWORD dwFlags = 0;
	// 	dwFlags = SECURITY_FLAG_IGNORE_UNKNOWN_CA | SECURITY_FLAG_IGNORE_REVOCATION | SECURITY_FLAG_IGNORE_REDIRECT_TO_HTTP | SECURITY_FLAG_IGNORE_REDIRECT_TO_HTTPS | SECURITY_FLAG_IGNORE_CERT_DATE_INVALID | SECURITY_FLAG_IGNORE_CERT_CN_INVALID;
	// 	BOOL check = InternetSetOption(hRequest, INTERNET_OPTION_SECURITY_FLAGS, &dwFlags, sizeof(dwFlags));
	// 
	// 	if(check == FALSE)
	// 		return FALSE;
	char * pszPostData = pszInBuffer; 
	char szLen[260] = {0};
	char szHeader[2048] = {0};
	//TCHAR * hdr = _T("Content-Type: application/x-www-form-urlencoded");
	WCHAR _szLen[260] = {0};

	// 	wsprintfW(_szLen, L"%d", strlen(pszPostData));
	// 	wcstombs(szLen, _szLen, 260);
	// 
	// 	strcat(szHeader, "Accept: text/*\r\n");
	// 	strcat(szHeader, "User-Agent: Mozilla/4.0 (compatible; MSIE 5.0;* Windows NT)\r\n");
	// 	strcat(szHeader, "Content-type: application/x-www-form-urlencoded\r\n");
	// 	strcat(szHeader, "Content-length: ");
	// 	strcat(szHeader, szLen);
	// 	strcat(szHeader, "\r\n\n");
	// 
	// 	if(HttpAddRequestHeadersA(hRequest, szHeader, -1L, HTTP_ADDREQ_FLAG_ADD) == FALSE)
	// 		return FALSE;

//	INTERNET_BUFFERS bufferIn;
	LPCTSTR szContentType=TEXT("Content-Type: application/x-www-form-urlencoded\r\n");

	if(HttpSendRequest(hRequest, szContentType, _tcslen(szContentType), (LPVOID)pszPostData, strlen(pszPostData)) == FALSE)
	{
		DWORD dr = GetLastError();
		return FALSE;
	} 
	// 	pszPostData = NULL;
	// 	char *pszBuf = NULL;
	// 	DWORD dwSize = 0;
	// 
	// 	DWORD bufSize;
	// 	DWORD dwLengthBufQuery = sizeof(bufSize);
	// 	if(HttpQueryInfo(hRequest, HTTP_QUERY_CONTENT_LENGTH, (LPVOID)&bufSize, &dwLengthBufQuery, NULL) == FALSE)
	// 		return FALSE;
	// 	pszBuf = (char *)malloc(sizeof(char) * bufSize + 1);
	// 	memset(pszBuf, '\0', bufSize + 1);
	// 	BOOL bRead = InternetReadFile(hRequest, pszBuf, bufSize, &dwSize);
	// 
	// 	pszTmp = (char *)malloc(sizeof(char ) * strlen(pszBuf) +1);
	// 	memset(pszTmp, '\0', strlen(pszBuf) +1);
	// 	memcpy(pszTmp, pszBuf, strlen(pszBuf));
	// 	free(pszBuf);
	// 	pszBuf = NULL;
	// 	*pszOutBuffer = pszTmp;
	// 	if(bRead == FALSE)
	// 		return FALSE;

	HANDLE hFile;
	hFile = CreateFile( _T("POSTtxt.html"), GENERIC_WRITE, 0, NULL,
		CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );
	DWORD size;
	DWORD dwRead, dwWritten; //, Recv=0;
	char* buf = NULL;
	do 
	{
		InternetQueryDataAvailable( hRequest, &size, 0, 0 );
		buf = new char[size];
		InternetReadFile( hRequest, buf, size, &dwRead );
		WriteFile( hFile, buf, dwRead, &dwWritten, NULL );
		delete buf;

	} while (dwRead!=0);
	CloseHandle( hFile );

	InternetCloseHandle(hRequest);
	InternetCloseHandle(hConnect);
	InternetCloseHandle(hSession);
	return TRUE;
}
BOOL CHttpApi::PostUploadFile(char * pszURL, LPCTSTR lpszFilePath, LPCTSTR lpszFileName, LPCTSTR lpResponseName)
{
	HANDLE m_hFileHandle;
	HINTERNET hInternet, hConnection, m_hRequest;
	DWORD result;
	//파일을 연다.
	if( ( m_hFileHandle = CreateFile( lpszFilePath, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL ) ) == NULL )
	{
		result = GetLastError();
		goto finish;
	}

	//연결시작
	hInternet = ::InternetOpen(hostname, INTERNET_OPEN_TYPE_DIRECT, 0, 0, 0 );

	if(hInternet == NULL)
	{
		result = GetLastError();
		goto finish;
	}
	char szExtraInfo [MAX_PATH]={0,};
	char szHostName  [MAX_PATH]={0,};
	char szPassword  [MAX_PATH]={0,};
	char szScheme  [MAX_PATH]={0,};
	char szUrlPath  [MAX_PATH * 4]={0,};
	char szUserName  [MAX_PATH]={0,};

	URL_COMPONENTS   urlcomponent;
	urlcomponent.dwExtraInfoLength = MAX_PATH;
	urlcomponent.dwHostNameLength = MAX_PATH;
	urlcomponent.dwPasswordLength = MAX_PATH;
	urlcomponent.dwSchemeLength  = MAX_PATH;
	urlcomponent.dwStructSize  = sizeof(URL_COMPONENTS);
	urlcomponent.dwUrlPathLength = MAX_PATH * 4;
	urlcomponent.dwUserNameLength = MAX_PATH;
	urlcomponent.lpszExtraInfo  = szExtraInfo;
	urlcomponent.lpszHostName  = szHostName;
	urlcomponent.lpszPassword  = szPassword;
	urlcomponent.lpszScheme   = szScheme;
	urlcomponent.lpszUrlPath  = szUrlPath;
	urlcomponent.lpszUserName  = szUserName;
	urlcomponent.nPort    = 0;
	//urlcomponent.nScheme = 0;
	::InternetCrackUrl(pszURL, _tcslen(pszURL), NULL, &urlcomponent);

	hConnection = InternetConnect( hInternet, urlcomponent.lpszHostName, urlcomponent.nPort, NULL, NULL, INTERNET_SERVICE_HTTP, 0, 0 );
	if( hConnection == NULL )
	{
		result = GetLastError();
		goto finish;
	}

	//쿠키를 HttpAddRequestHeaders로 추가할 경우, INTERNET_FLAG_NO_COOKIES 옵션 필수. INTERNET_FLAG_NO_COOKIES 옵션은 HttpOpenRequest에서 사용.
	m_hRequest = ::HttpOpenRequest( hConnection, _T("POST"), urlcomponent.lpszUrlPath, NULL, NULL, NULL, INTERNET_FLAG_NO_CACHE_WRITE | INTERNET_FLAG_NO_COOKIES, 0 );
	if( m_hRequest == NULL )
	{
		result = GetLastError();
		goto finish;
	}

	if( !HttpAddRequestHeaders( m_hRequest, _T("Content-Type: application/x-www-form-urlencoded"), -1, HTTP_ADDREQ_FLAG_REPLACE | HTTP_ADDREQ_FLAG_ADD ) )
	{
		result = GetLastError();
		goto finish;
	}
	TCHAR szTemp[1024];
	//길이 설정
	memset( szTemp, 0, sizeof( TCHAR ) * BUFFSIZE_1024 );
	_stprintf_s(szTemp, _T("Content-length:%u"), ::GetFileSize( m_hFileHandle, NULL ) );
	if( !HttpAddRequestHeaders( m_hRequest, szTemp, -1, HTTP_ADDREQ_FLAG_REPLACE | HTTP_ADDREQ_FLAG_ADD ) )
	{
		result = GetLastError();
		goto finish;
	}

	//쿠키 설정
	memset( szTemp, 0, sizeof( TCHAR ) * BUFFSIZE_1024 );
	_stprintf_s( szTemp, _T("Cookie: filename=%s"),  lpszFileName );
	if( !HttpAddRequestHeaders( m_hRequest, szTemp, -1, HTTP_ADDREQ_FLAG_REPLACE | HTTP_ADDREQ_FLAG_ADD ) )
	{
		result = GetLastError();
		goto finish;
	}

	//Send
	if( !::HttpSendRequestEx( m_hRequest, NULL, NULL, 0, NULL ) )
	{
		result = GetLastError();
		goto finish;
	}

	BYTE buff[ MAX_PATH ];
	DWORD dwRead = 0;
	DWORD dwWrite = 0, dwTotalWrite = 0;
	MSG msg;

	while( ReadFile( m_hFileHandle, (LPVOID)buff, MAX_PATH, &dwRead, NULL ) )
	{
		if (dwRead == 0 )
			break;

		if( InternetWriteFile( m_hRequest, ( LPCVOID )buff, dwRead, &dwWrite ) == FALSE )
		{
			goto finish;
		}

		_stprintf_s( szTemp, _T("current : %u, total : %u"), dwWrite, dwTotalWrite );
		//m_listBox.AddString( szTemp );
		//m_listBox.SetSel( m_listBox.GetCount() - 1 );

		while( PeekMessage( &msg, NULL, NULL, NULL, TRUE ) ) //만약 화면을 갱신해야 하면, Message를 처리해준다.
		{
			TranslateMessage( &msg );
			DispatchMessage( &msg );
		}
	}

	// 이 문장을 빼먹으면 아래 InternetQueryDataAvailable 실행 시 12019 오류 발생
	// 몇 시간 동안 삽질했음.
	::HttpEndRequest(m_hRequest, NULL, 0, NULL);


	HANDLE hFile;
	hFile = CreateFile( lpResponseName, GENERIC_WRITE, 0, NULL,
		CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );
	DWORD size;
	DWORD dwRead2, dwWritten2; //, Recv=0;
	char* buf = NULL;
	do 
	{
		InternetQueryDataAvailable( m_hRequest, &size, 0, 0 );
		buf = new char[size];
		InternetReadFile( m_hRequest, buf, size, &dwRead2 );
		WriteFile( hFile, buf, dwRead2, &dwWritten2, NULL );
		delete buf;

	} while (dwRead2!=0);
	CloseHandle( hFile );

	HttpEndRequest(m_hRequest, NULL, 0, 0);

finish :
	if( m_hRequest != NULL )
	{
		::HttpEndRequest( m_hRequest, NULL, 0, NULL );
		::InternetCloseHandle( m_hRequest );
		m_hRequest = NULL;
	}

	if( hInternet != NULL )
		::InternetCloseHandle (hInternet );

	if( hConnection != NULL )
		::InternetCloseHandle( hConnection );

	if( m_hFileHandle != NULL )
	{
		CloseHandle(m_hFileHandle);
		m_hFileHandle = NULL;
	}

	return TRUE;
}
