
#ifndef __INFINITEGLOBAL_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __INFINITEGLOBAL_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//AQ Device에서 보내는 메시지를 메인 UI에서 받아 처리할 수 있도록 정의된 상수
#define AQDCMSG_COMPLET 0x1001
#define AQDCMSG_VIDEOCHANGE 0x1002
#define AQDCMSG_NFCOPENFAILE 0x1003
#define AQDCMSG_CLOSE 0x1004
//서버 메시지 전달
#define AQDCMSG_SERVER 0x1005

#define  MAINCLOSE_DELAYTIME  11
#define WM_DEVICECMDCALLMESSAGE WM_USER + 21
#define WM_NFCAQDEVICEMESSAGE WM_USER + 22
//디버그 메시지 출력 에디터 호출
#define WM_COMMANDDEBUGSTRING WM_USER+23
//ServeManuDlg 이벤트 메시지
#define WM_SERVEDLGMANUMESSAGE WM_USER + 25
//MediaDlg 이벤트 메시지
#define WM_MEDIAMESSAGE WM_USER + 26
//MULTI SELECT ITEM
#define WM_MULTITAGSELECT WM_USER + 27

#define WM_MEDIATIMER WM_USER + 31
//SpyProcess 이벤트 메시지
#define WM_ACTIVEEXEMSG WM_USER + 33

//html Tag write 이벤트 메시지
#define WM_HTMLTAGWRITEMESSAGE WM_USER + 41
//html Tag 초기화 이벤트 메시지
#define WM_HTMLTAGRESETMESSAGE WM_USER + 42
//html P2P Server Mode 이벤트 메시지
#define WM_P2PCOMPLETMESSAGE WM_USER + 43

//
#define WM_IPCATOM WM_APP + 11

//buffer size 크기
#define BUFFSIZE_1024 1024
#define BUFFSIZE_2048 2048
#define BUFFSIZE_4096 4096

//자신의 파일 이름(중복 실행을 방지하기 위해 윈도우 이름 저장)
extern CString MyName;


#endif //__INFINITEGLOBAL_B7A15A9D01DC403996FC45F7F92F52D3_H__