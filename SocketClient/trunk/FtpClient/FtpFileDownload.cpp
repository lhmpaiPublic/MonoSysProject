
#include "stdafx.h"
#include "FtpFileDownload.h"
CFtpFileDownload::CFtpFileDownload()
{
}
CFtpFileDownload::~CFtpFileDownload()
{
}
void CFtpFileDownload::init()
{
	BOOL b = ftp.initinternet(Ftpcallback);
	b = ftp.OpenFtpConnect(_T("192.168.10.177"),_T("Administrator"),_T("1234"));
}
void CFtpFileDownload::DownloadFtpFile()
{
	BOOL b = ftp.DownloadFtpFile(_T("K-Lite_Codec_Pack_700_Full.exe"),_T("C:\\FTPTest"));
}
void CFtpFileDownload::Ftpcallback(HINTERNET h, DWORD con, DWORD stat, LPVOID info, DWORD len)
{
	CString tsbuf = (LPTSTR)con;
	if(tsbuf.Compare(_T("XXX")))
	{	
	}
	CString str;
	switch (stat) 
	{
	case INTERNET_STATUS_HANDLE_CREATED:
		/*bDownLoading=TRUE;
		SetWindowText(hWndMain,"다운로드 시작");*/
		break;
	case INTERNET_STATUS_REQUEST_COMPLETE:
		/*bDownLoading=FALSE;
		SetWindowText(hWndMain,"다운로드 완료");*/
		str.Format(_T("complete:%d"),stat);
		//MessageBox(NULL, _T("complete"), _T("complete"), MB_OK);
		break;
	case INTERNET_STATUS_RESPONSE_RECEIVED:
		/*Bytes=Bytes+((INTERNET_ASYNC_RESULT *)info)->dwResult;
		wsprintf(szTmp, "%d바이트 받았습니다",Bytes);
		SetWindowText(hWndMain,szTmp);*/
		break;
	}
}