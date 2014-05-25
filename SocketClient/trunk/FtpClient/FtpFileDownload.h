// Serial.h

#ifndef __FTPFILEDOWNLOAD_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __FTPFILEDOWNLOAD_B7A15A9D01DC403996FC45F7F92F52D3_H__
class CFtpFileDownload
{
	CFtpAsyncCallback ftp;
public:
	CFtpFileDownload();
	~CFtpFileDownload();
	void init();
	void DownloadFtpFile();
	//UI 조정 이벤트 받기 위한 함수
	static void WINAPI Ftpcallback(HINTERNET h, DWORD con, DWORD stat, LPVOID info, DWORD len);
};

#endif//__FTPFILEDOWNLOAD_B7A15A9D01DC403996FC45F7F92F52D3_H__
