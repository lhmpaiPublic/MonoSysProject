
#include "stdafx.h"
#include "SoundPlay.h"
// import winmm.lib
#include <digitalv.h>
#pragma comment(lib, "winmm.lib")
CSoundPlay::CSoundPlay():
dataph(_T(""))
{
}
CSoundPlay::~CSoundPlay()
{
}
void CSoundPlay::Open(LPCTSTR filename)
{
	mciOpenParms.lpstrElementName = filename;                           //화일 설정
	mciOpenParms.lpstrDeviceType = "MPEGVideo";                     //디바이스 를 waveaudio로
	mciSendCommand(NULL,MCI_OPEN,MCI_OPEN_ELEMENT|MCI_OPEN_TYPE,
	(DWORD)(LPVOID)&mciOpenParms);          //MCI_OPEN 명령을 준다.
	wDeviceID = mciOpenParms.wDeviceID;                     //열린 디바이스 아이디를 받느다.
	MCI_STATUS_PARMS mciStatusParms;
	mciStatusParms.dwItem = MCI_STATUS_LENGTH;
	mciSendCommand(wDeviceID, MCI_STATUS, MCI_STATUS_ITEM, (DWORD)(LPVOID)&mciStatusParms);
	m_nTotalTime = (LONG)mciStatusParms.dwReturn;

}

BOOL CSoundPlay::Pause()
{
	mciSendCommand(wDeviceID,MCI_PAUSE,MCI_NOTIFY,
		(DWORD)(LPVOID) &mciPlayParms);
	return TRUE;
}

BOOL CSoundPlay::Play()
{
	mciSendCommand(wDeviceID,MCI_PLAY,MCI_NOTIFY,
		(DWORD)(LPVOID) &mciPlayParms);
	return TRUE;
}

BOOL CSoundPlay::Stop()
{
	mciSendCommand(wDeviceID, MCI_CLOSE, 0, NULL);
	return TRUE;
}



void CSoundPlay::SetPosition(DWORD dwPos)
{
	MCI_SEEK_PARMS mciSeekParms;
	mciSeekParms.dwTo = dwPos;
	mciSendCommand(wDeviceID, MCI_SEEK, MCI_TO, (DWORD)(LPVOID)&mciSeekParms);
	Play();
}



DWORD CSoundPlay::GetMode()
{
	DWORD dwMode;
	MCI_STATUS_PARMS mciStatusParms;
	mciStatusParms.dwItem = MCI_STATUS_MODE;
	mciSendCommand(wDeviceID, MCI_STATUS, MCI_STATUS_ITEM, (DWORD)(LPVOID)&mciStatusParms);
	dwMode = (LONG)mciStatusParms.dwReturn;
	return dwMode;
}

DWORD CSoundPlay::GetPosition()
{
	DWORD nTime;
	MCI_STATUS_PARMS mciStatusParms;
	mciStatusParms.dwItem = MCI_STATUS_POSITION;
	mciSendCommand(wDeviceID, MCI_STATUS, MCI_STATUS_ITEM, (DWORD)(LPVOID)&mciStatusParms);
	nTime = (LONG)mciStatusParms.dwReturn;
	return nTime;
}

DWORD CSoundPlay::GetLength()
{
	DWORD nTime;
	MCI_STATUS_PARMS mciStatusParms;
	mciStatusParms.dwItem = MCI_STATUS_LENGTH;
	mciSendCommand(wDeviceID, MCI_STATUS, MCI_STATUS_ITEM, (DWORD)(LPVOID)&mciStatusParms);
	nTime = (LONG)mciStatusParms.dwReturn;
	return nTime;
}

void CSoundPlay::SetVolume( DWORD volume ) 
{    //Volume: 0 - 1000 
	MCI_DGV_SETAUDIO_PARMS p; 
	if( volume>100 ) volume=100; 
	if( volume<0   ) volume=0; 
	volume *= 10; 
	p.dwCallback = 0; 
	p.dwItem     = MCI_DGV_SETAUDIO_VOLUME; 
	p.dwValue    = volume; 
	p.dwOver     = 0; 
	p.lpstrAlgorithm = NULL; 
	p.lpstrQuality   = NULL; 
	mciSendCommand( wDeviceID, MCI_SETAUDIO, 
		MCI_DGV_SETAUDIO_VALUE | MCI_DGV_SETAUDIO_ITEM, (DWORD)(LPVOID)&p ); 
} 

int CSoundPlay::GetVolume() 
{ 
	MCI_STATUS_PARMS p; 
	p.dwCallback = 0; 
	p.dwItem     = MCI_DGV_STATUS_VOLUME; 
	mciSendCommand( wDeviceID, MCI_STATUS, MCI_STATUS_ITEM, (DWORD)(LPVOID)&p ); 
	return (int)(p.dwReturn/10);  // Volume: 0 - 1000  
} 
BOOL CSoundPlay::isPlay() 
{ 
	return MCI_MODE_PLAY == GetMode();
} 
BOOL CSoundPlay::isPause() 
{ 
	return MCI_MODE_PAUSE == GetMode();
} 
BOOL CSoundPlay::isOpen() 
{ 
	return MCI_MODE_OPEN == GetMode();
} 
void CSoundPlay::SetSoundPlay(LPCTSTR filename)
{
	if(dataph.GetLength() && dataph.Compare(filename)==0)
	{
		SetPosition(0);
	}
	else
	{
		if(dataph.GetLength())
		{
			Stop(); dataph=_T("");
		}
		dataph = filename;
		Open(filename);
		Play();
	}
}