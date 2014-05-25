// Serial.h

#ifndef __FTPASYNCCALLBACK_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __FTPASYNCCALLBACK_B7A15A9D01DC403996FC45F7F92F52D3_H__

typedef VOID (CALLBACK * INTERNET_STATUS_CALLBACK)(HINTERNET hInternet,DWORD_PTR dwContext, DWORD dwInternetStatus,
												   LPVOID lpvStatusInformation, DWORD dwStatusInformationLength);
class CFtpAsyncCallback
{
	HINTERNET hInternet;
	HINTERNET hFtp;
public:
	CFtpAsyncCallback();
	~CFtpAsyncCallback();
	BOOL initinternet(INTERNET_STATUS_CALLBACK _callback);
	BOOL OpenFtpConnect(CString FtpServer, CString FtpUser, CString FtpPssworld);
	BOOL DownloadFtpFile(LPCTSTR lpszRemoteFile, LPCTSTR lpszFilePath);	
	BOOL UpLoadFile(LPCTSTR spath);
};
#endif//__FTPASYNCCALLBACK_B7A15A9D01DC403996FC45F7F92F52D3_H__
