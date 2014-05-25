// HtttApi.h

#ifndef __HTTPAPI_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __HTTPAPI_B7A15A9D01DC403996FC45F7F92F52D3_H__

class CHttpApi
{
	HINTERNET hInternet;
	HINTERNET hHttp;
	HINTERNET hHttpData;
	HINTERNET hURL;

	CString m_strBoundary;

	//호스트 네임
	static CString hostname;
public:

	CHttpApi();
	~CHttpApi();
	//초기화
	BOOL initinternet(LPCTSTR _hostmane);
	//URL 접속과 파일 데이터 읽기
	BOOL HttpDownloadString(CString URL, CString& _ReqData, BOOL butf8convert=TRUE);
	//URL 접속과 파일 데이터 읽기
	BOOL HttpDownload(CString URL, CString LocalName);

	BOOL UseHttpSendReqEx(HINTERNET hRequest, DWORD dwPostSize);

	BOOL HttpConnectDownload(CString ObjName, CString LocalName);

	BOOL HttpConnectUpload(CString ObjName, CString LocalName);

	BOOL HttpConnectUpload2(CString ObjName, CString LocalName);

	static void HttpPutFile(LPCTSTR URL);

	static BOOL Post_Query (LPCTSTR pszURL, LPCTSTR pszInBuffer);

	static BOOL Get_Query (LPCTSTR pszURL, LPCTSTR pszInBuffer);

	BOOL WriteFile2(HINTERNET hInternet, LPCTSTR lpszFilePath);
	DWORD GetFileSize2(LPCTSTR lpszFilePath);
	BOOL UploadFile(LPCTSTR lpszFilePath, LPCTSTR lpszFileName, LPCTSTR lpResponseName);

	//
	static BOOL Request_Server(char * pszURL, char * pszInBuffer, char ** pszOutBuffer);

	//
	static BOOL PostUploadFile(char * pszURL, LPCTSTR lpszFilePath, LPCTSTR lpszFileName, LPCTSTR lpResponseName);
};
#endif//__HTTPAPI_B7A15A9D01DC403996FC45F7F92F52D3_H__
