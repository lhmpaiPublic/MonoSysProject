// Serial.h

#ifndef __DSHOWPLAY_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __DSHOWPLAY_B7A15A9D01DC403996FC45F7F92F52D3_H__

interface IGraphBuilder;
interface IMediaEventEx;
interface IMediaControl;
interface IVMRWindowlessControl9;
class CDShowPlay
{
	UINT DShowId;
	//Tag Id
	UINT DShowTagId;
	HWND hWnd;
	BOOL bFirstMediaRun;
	BOOL static bDestory;
	//======================================================//
	//			메디아 플레이 객체
	//======================================================//
	vecFileStreamString mediafile;

	//스트링 저장 CAtlMap
	typedef CAtlMap<CString,UINT,CStringElementTraits<CString> > DShowTagAtlMap;
	typedef CAtlMap<CString,UINT,CStringElementTraits<CString> >::CPair* DShowTagAtlMapPair;
	DShowTagAtlMap Tag;
	
	//
	int mediafilenum;
	UINT locationX;
	UINT locationY;
	UINT locationWidth;
	UINT locationHeight;
	// 
	IGraphBuilder *pGraph;
	IMediaControl* m_mediaCtrl;
	IMediaEventEx* m_mediaEvent;
	IVMRWindowlessControl9* m_windowlessCtrl;
public:
	CDShowPlay();
	~CDShowPlay();
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	void ThreadLoopFunction(CDShowPlay* play);
	BOOL initDShow(CString MediaDirectory, HWND _hWnd=NULL);
	void ReleaseDShow();
	void MediaPlayLoop(UINT nIDEvent, UINT _DShowId=0);
	void RePaintVideo();
	UINT GetMediaId();
	void MediaStop();
	void MediaRun();
};

#endif//__DSHOWPLAY_B7A15A9D01DC403996FC45F7F92F52D3_H__
