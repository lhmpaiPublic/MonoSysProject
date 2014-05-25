// Serial.h

#ifndef __URLFILEDOWNLOAD_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __URLFILEDOWNLOAD_B7A15A9D01DC403996FC45F7F92F52D3_H__
class CUrlFileDownload : public IBindCallback
{
	CUrlStatusCallback callback;
public:
	CUrlFileDownload();
	~CUrlFileDownload();
	BOOL DownloadToFile(LPCTSTR url, LPCTSTR filename, DWORD timeout);
	//UI 조정 이벤트 받기 위한 함수
	virtual BOOL Prograsscallback(ULONG ulProgress, ULONG ulProgressMax, ULONG ulStatusCode, LPCWSTR wszStatusText);
};

#endif//__URLFILEDOWNLOAD_B7A15A9D01DC403996FC45F7F92F52D3_H__
