
#include "stdafx.h"
#include <dshow.h>
#include <strmif.h>
#define MEDIADLGTHREAD_LOOPTIME 1000

BOOL CDShowPlay1::bDestory = FALSE;
CDShowPlay1::CDShowPlay1():
bFirstMediaRun(FALSE),
mediafilenum(0)
,m_mediaCtrl(NULL)
,pGraph(NULL)
,m_mediaEvent(NULL)
,m_windowlessCtrl(NULL)
,DShowId(0)
,DShowTagId(0)
{
}
CDShowPlay1::~CDShowPlay1()
{
	ReleaseDShow();
}
//Dlg 생성 초기화(이미지파일 직접로딩)
BOOL CDShowPlay1::initDShow(CString MediaDirectory, HWND _hWnd)
{
	hWnd = _hWnd;
	CString mediafileinfo =MediaDirectory + _T(".txt");
	vecFileStreamString MediaInfo;
	if(GAFileStream::CreateLineReadFile(mediafileinfo, MediaInfo)==FALSE) return FALSE;

	vector<CString> posToken;
	CTypeChangHelp::Tokenize(MediaInfo[0].GetBuffer(0), posToken);
	CTypeChangHelp::stringtoUINT(posToken[0], locationX);
	CTypeChangHelp::stringtoUINT(posToken[1], locationY);
	CTypeChangHelp::stringtoUINT(posToken[2], locationWidth);
	CTypeChangHelp::stringtoUINT(posToken[3], locationHeight);
	if(posToken.size()>=5)
	{
		CTypeChangHelp::stringtoUINT(posToken[4], DShowId);
	}

	for (int i = 1; i < (int)MediaInfo.size(); i++)
	{
		vector<CString> TagToken;
		UINT TagValue=0;
		CTypeChangHelp::Tokenize(MediaInfo[i].GetBuffer(0), TagToken);
		CTypeChangHelp::stringtoUINT(TagToken[1], TagValue);
		Tag[TagToken[0]]=TagValue;
	}

	/******************************동영상 플레이**********************************************************/
	GAFileStream::DirectoryFileFind(MediaDirectory, mediafile);
	if(mediafile.size()==0)
	{
		//MessageBox(NULL, _T("Media File empty error"),_T("ok"),MB_OK);
		if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("MediaFileEmpty"));
		return FALSE;
	}
	if(bFirstMediaRun==FALSE)
	{
		DShowTagId = DShowId;
		PostMessage(hWnd, WM_MEDIATIMER, 0, DShowId);
	}
	return TRUE;
}

void CDShowPlay1::ReleaseDShow()
{
	if (m_mediaCtrl)
	{
		m_mediaCtrl->Stop(); m_mediaCtrl->Release(); m_mediaCtrl = NULL;
	}
	if (m_mediaEvent)
	{
		m_mediaEvent->Release(); m_mediaEvent = NULL;
	}
	if (m_windowlessCtrl)
	{
		m_windowlessCtrl->Release(); m_windowlessCtrl = NULL;
	}
	if (pGraph)
	{
		pGraph->Release(); pGraph = NULL;
	}
	bDestory=TRUE;
	DShowId=0;

	if(Tag.IsEmpty()==FALSE)
	{
		//리스트에서 모두 삭제
		Tag.RemoveAll();
	}
}
void CDShowPlay1::MediaPlayLoop(UINT nIDEvent, UINT _DShowId)
{
	// IMediaEvent의 GetEvent 함수를 호출할 때 파라메터로 사용할 변수들
	try{
		switch(nIDEvent) 
		{ 
		case 0:
			{
				HRESULT hr;
				hr = CoCreateInstance(CLSID_FilgraphManager, NULL, CLSCTX_INPROC_SERVER, IID_IGraphBuilder, (void**)&pGraph);
				if(SUCCEEDED(hr))
				{
					pGraph->QueryInterface(IID_IMediaControl, (void**)&m_mediaCtrl);
					pGraph->QueryInterface(IID_IMediaEventEx, (void**)&m_mediaEvent);


					CComPtr<IBaseFilter> wmr;
					hr = CoCreateInstance(CLSID_VideoMixingRenderer, NULL, CLSCTX_INPROC, IID_IBaseFilter, (void**)&wmr);
					pGraph->AddFilter(wmr, L"Video Mixing Renderer");
					if(SUCCEEDED(hr))
					{
						CComPtr<IVMRFilterConfig> vmr9Config;
						wmr->QueryInterface(IID_IVMRFilterConfig, (void**)&vmr9Config);
						hr = vmr9Config->SetRenderingMode(VMRMode_Windowless);

						hr = wmr->QueryInterface(IID_IVMRWindowlessControl, (void**)&m_windowlessCtrl);
						//hr = m_windowlessCtrl->SetAspectRatioMode(AM_ARMODE_LETTER_BOX);
						CRect rt(locationX,locationY,locationWidth, locationHeight);
						hr = m_windowlessCtrl->SetVideoPosition(0, rt);
						hr = m_windowlessCtrl->SetVideoClippingWindow(hWnd);
					}

					CString avfile = mediafile[mediafilenum];
					LPWSTR szUniStr;
					// 유니코드로 변환 전 return 되는 길이얻기
					int nLen = MultiByteToWideChar(CP_ACP, 0, avfile, -1, NULL, NULL);
					nLen = nLen * sizeof(WCHAR);
					szUniStr = (LPWSTR)malloc(nLen+2);// 메모리를 할당한다.
					memset(szUniStr,0,nLen+2);
					// 이제 변환을 수행한다.
					MultiByteToWideChar(CP_ACP, 0, avfile, -1, szUniStr, nLen);	
					hr = pGraph->RenderFile(szUniStr, 0);
					delete szUniStr;
					if(DShowId!=0)
					{
						IBasicAudio* pBasicAudio=NULL;
						pGraph->QueryInterface(IID_IBasicAudio, (void**)& pBasicAudio);
						if(pBasicAudio)
						{
							pBasicAudio->put_Volume(-5000);
							pBasicAudio->Release();
						}
					}

					hr = m_mediaCtrl->Run();
					bFirstMediaRun=TRUE;
/*****************************************************************************************/
					DShowTagId = 0;
					int index = avfile.ReverseFind('\\');
					CString find = avfile.Mid(index+1);
					if(Tag.Lookup(find)!=NULL)
					{
						//Tag Id
						DShowTagId = Tag[find];
					}
/****************************** Main 영상***********************************************************/
					if(DShowId==0)
					{
						if(DShowTagId)
						{
							PostMessage(::GetParent(hWnd), WM_MEDIAMESSAGE, DShowTagId , 0);
						}
						else
						{
							PostMessage(::GetParent(hWnd), WM_MEDIAMESSAGE,  0, 0);
						}
					}
				}
			}
			break;
		case EC_COMPLETE:
			{
				if (m_mediaCtrl)
				{
					m_mediaCtrl->Stop(); m_mediaCtrl->Release(); m_mediaCtrl = NULL;
				}
				if (m_windowlessCtrl)
				{
					m_windowlessCtrl->Release(); m_windowlessCtrl = NULL;
				}
				if (m_mediaEvent)
				{
					m_mediaEvent->Release(); m_mediaEvent = NULL;
				}
				if (pGraph)
				{
					pGraph->Release(); pGraph = NULL;
				}
				HRESULT hr;
				hr = CoCreateInstance(CLSID_FilgraphManager, NULL, CLSCTX_INPROC_SERVER, IID_IGraphBuilder, (void**)&pGraph);
				if(SUCCEEDED(hr))
				{
					pGraph->QueryInterface(IID_IMediaControl, (void**)&m_mediaCtrl);
					pGraph->QueryInterface(IID_IMediaEventEx, (void**)&m_mediaEvent);


					CComPtr<IBaseFilter> wmr;
					hr = CoCreateInstance(CLSID_VideoMixingRenderer, NULL, CLSCTX_INPROC, IID_IBaseFilter, (void**)&wmr);
					pGraph->AddFilter(wmr, L"VMR9");
					if(SUCCEEDED(hr))
					{
						CComPtr<IVMRFilterConfig> vmr9Config;
						wmr->QueryInterface(IID_IVMRFilterConfig, (void**)&vmr9Config);
						hr = vmr9Config->SetRenderingMode(VMRMode_Windowless);

						hr = wmr->QueryInterface(IID_IVMRWindowlessControl, (void**)&m_windowlessCtrl);
						//hr = m_windowlessCtrl->SetAspectRatioMode(AM_ARMODE_LETTER_BOX);
						CRect rt(locationX,locationY,locationWidth, locationHeight);
						hr = m_windowlessCtrl->SetVideoPosition(0, rt);
						hr = m_windowlessCtrl->SetVideoClippingWindow(hWnd);
					}

					//다음 영상 플레이
					++mediafilenum%=mediafile.size();
					CString avfile = mediafile[mediafilenum];
					LPWSTR szUniStr;
					// 유니코드로 변환 전 return 되는 길이얻기
					int nLen = MultiByteToWideChar(CP_ACP, 0, avfile, -1, NULL, NULL);
					nLen = nLen * sizeof(WCHAR);
					szUniStr = (LPWSTR)malloc(nLen+2);// 메모리를 할당한다.
					memset(szUniStr,0,nLen+2);
					// 이제 변환을 수행한다.
					MultiByteToWideChar(CP_ACP, 0, avfile, -1, szUniStr, nLen);	
					hr = pGraph->RenderFile(szUniStr, 0);
					delete szUniStr;

					if(DShowId!=0)
					{
						IBasicAudio* pBasicAudio=NULL;
						pGraph->QueryInterface(IID_IBasicAudio, (void**)& pBasicAudio);
						if(pBasicAudio)
						{
							pBasicAudio->put_Volume(-5000);
							pBasicAudio->Release();
						}
					}
					hr = m_mediaCtrl->Run();
					if(FAILED(hr))
					{
						PostMessage(hWnd, WM_MEDIATIMER, EC_COMPLETE, DShowId);
					}
/*****************************************************************************************/
					DShowTagId = 0;
					int index = avfile.ReverseFind('\\');
					CString find = avfile.Mid(index+1);
					if(Tag.Lookup(find)!=NULL)
					{
						//Tag Id
						DShowTagId = Tag[find];
					}
/****************************** Main 영상***********************************************************/
					if(DShowId==0)
					{
						if(DShowTagId)
						{
							PostMessage(::GetParent(hWnd), WM_MEDIAMESSAGE, DShowTagId , 0);
						}
						else
						{
							PostMessage(::GetParent(hWnd), WM_MEDIAMESSAGE,  0, 0);
						}
					}
				}
			}
			break;
		default:
			{
				//PostMessage(hWnd, WM_MEDIATIMER, EC_COMPLETE, 0);
			}break;
		} 
	}catch(...)
	{
		GAFileStream::CreateWriteFile(_T("DShowError.txt"),(BYTE*)_T("EC_COMPLETE error"), 17, FILE_END);
	}
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CDShowPlay1::ThreadLoopFunction(CDShowPlay1* play)
{
	// IMediaEvent의 GetEvent 함수를 호출할 때 파라메터로 사용할 변수들
	// IMediaEvent의 GetEvent 함수를 호출할 때 파라메터로 사용할 변수들
	try{
		long evCode;
		long param1, param2;
		if (bDestory!=TRUE && m_mediaEvent)
		{
			HRESULT hr = m_mediaEvent->GetEvent(&evCode, &param1, &param2, 0);
			if(SUCCEEDED(hr))
			{
				switch(evCode) 
				{ 
				case EC_COMPLETE:
					{
						PostMessage(hWnd, WM_MEDIATIMER, EC_COMPLETE, DShowId);
					}
					break;
				case EC_USERABORT:
				case EC_ERRORABORT:
					{
						//if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("DShow USERABORT"));
					}
					break;
				case EC_NOTIFY_WINDOW:
					{
						//if(CDebugDlg::Obj) CDebugDlg::Obj->Write(_T("DShow EC_NOTIFY_WINDOW"));
					}break;
				} 
				if(m_mediaEvent)
				{
					m_mediaEvent->FreeEventParams(evCode, param1, param2);
				}
			}
		}
	}catch(...)
	{
		GAFileStream::CreateWriteFile(_T("DShowError.txt"),(BYTE*)_T("Event error"), 11, FILE_END);
	}
}

//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
void CDShowPlay1::RePaintVideo() 
{
	CPaintDC dc(hWnd);
	if (m_windowlessCtrl)
	{
		m_windowlessCtrl->RepaintVideo(hWnd, dc.m_hDC);
	}
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
UINT CDShowPlay1::GetMediaId()
{
	return DShowId;
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
void CDShowPlay1::MediaStop()
{
	if (m_mediaCtrl)
	{
		m_mediaCtrl->Stop();
	}
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
void CDShowPlay1::MediaRun()
{
	PostMessage(hWnd, WM_MEDIATIMER, EC_COMPLETE, DShowId);
}