// Serial.h

#ifndef __SOUNDPLAY_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __SOUNDPLAY_B7A15A9D01DC403996FC45F7F92F52D3_H__

class CSoundPlay
{
	MCI_OPEN_PARMS mciOpenParms;
	MCI_PLAY_PARMS mciPlayParms;
	MCI_RECORD_PARMS mciRecordParms;
	MCI_SAVE_PARMS mciSaveParms;
	DWORD wDeviceID;
	DWORD m_nTotalTime;

	CString dataph;
	void Open(LPCTSTR filename);
	BOOL Pause();
	BOOL Play();
	BOOL Stop();
	void SetPosition(DWORD dwPos);
	DWORD GetMode();
	DWORD GetPosition();
	DWORD GetLength();
	BOOL isPlay();
	BOOL isPause();
	BOOL isOpen();
public:
	CSoundPlay();
	~CSoundPlay();
	void SetVolume( DWORD volume ) ;
	int GetVolume(); 
	void SetSoundPlay(LPCTSTR filename);	
};

#endif//__SOUNDPLAY_B7A15A9D01DC403996FC45F7F92F52D3_H__
