
#include "stdafx.h"
#include "FtpAsyncCallback.h"
CFtpAsyncCallback::CFtpAsyncCallback():
hInternet(NULL),
hFtp(NULL)
{
}
CFtpAsyncCallback::~CFtpAsyncCallback()
{
	if(hInternet)
	{
		InternetCloseHandle(hInternet);
	}
	if(hFtp)
	{
		InternetCloseHandle(hFtp);
	}
}
BOOL CFtpAsyncCallback::initinternet(INTERNET_STATUS_CALLBACK _callback)
{
	if(hInternet==NULL)
	{
		// 비동기 방식으로 연결한다.
		hInternet=InternetOpen("FTP", INTERNET_OPEN_TYPE_PRECONFIG,	NULL, NULL, INTERNET_FLAG_ASYNC);
	}
	if(hInternet==NULL)
	{
		return FALSE;
	}
	// 콜백함수 지정
	InternetSetStatusCallback(hInternet, _callback);
	return TRUE;
}
BOOL CFtpAsyncCallback::OpenFtpConnect(CString FtpServer, CString FtpUser, CString FtpPssworld)
{
	if (hInternet == NULL) 
	{
		return FALSE;
	}
	hFtp=InternetConnect(hInternet,FtpServer,INTERNET_DEFAULT_FTP_PORT,	FtpUser,FtpPssworld,INTERNET_SERVICE_FTP,0,0);
	if (hFtp == NULL)
	{
		if(hInternet)
		{
			InternetCloseHandle(hInternet);
		}
		return FALSE;
	}
	return TRUE;
}
CString tebuf = _T("XXX");
BOOL CFtpAsyncCallback::DownloadFtpFile(LPCTSTR lpszRemoteFile, LPCTSTR lpszFilePath)
{
	if (hInternet == NULL||hFtp == NULL) 
	{
		return FALSE;
	}
	TCHAR szCap[MAX_PATH];
	memset(szCap, 0,MAX_PATH);
	lstrcpy(szCap,lpszFilePath);
	lstrcat(szCap,_T("\\"));
	lstrcat(szCap,lpszRemoteFile);
	if (FtpGetFile(hFtp,lpszRemoteFile,szCap,FALSE,FILE_ATTRIBUTE_NORMAL, FTP_TRANSFER_TYPE_BINARY | INTERNET_FLAG_RELOAD,(DWORD_PTR)tebuf.GetBuffer(0))==FALSE)
	{
		return FALSE;
	}
	return TRUE;
}
BOOL CFtpAsyncCallback::UpLoadFile(LPCTSTR spath)
{
	if (hInternet == NULL||hFtp == NULL) 
	{
		return FALSE;
	}
	BOOL bExist = ::PathFileExists(spath);
	if(bExist==FALSE)
	{
		return FALSE;
	}
	TCHAR sFileName[MAX_PATH];
	TCHAR sExt[_MAX_EXT];
	_tsplitpath_s(spath,
		NULL, 0,
		NULL, 0,
		sFileName, MAX_PATH,
		sExt, _MAX_EXT);
	_tcscat_s(sFileName, MAX_PATH, sExt);
	if(FtpPutFile(hFtp,spath,sFileName,FTP_TRANSFER_TYPE_BINARY | INTERNET_FLAG_RELOAD,2)==FALSE)
	{
		return FALSE;
	}
	return TRUE;
}
