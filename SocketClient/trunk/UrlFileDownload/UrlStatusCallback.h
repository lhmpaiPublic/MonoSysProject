// Serial.h

#ifndef __URLSTATUSCALLBACK_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __URLSTATUSCALLBACK_B7A15A9D01DC403996FC45F7F92F52D3_H__

interface IBindCallback
{
	//UI 조정 이벤트 받기 위한 함수
	virtual BOOL Prograsscallback(
		/* [in] */ ULONG ulProgress,
		/* [in] */ ULONG ulProgressMax,
		/* [in] */ ULONG ulStatusCode,
		/* [in] */ LPCWSTR wszStatusText)=0;
};
class CUrlStatusCallback : public IBindStatusCallback
{
	DWORD m_cRef;
	CString mUrl; //다운로드 받을 파일의 URL
	DWORD dwTimeOut; //타임아웃
	IBindCallback* callback;
public:
	CUrlStatusCallback();
	~CUrlStatusCallback();
	HRESULT SetStatusCallback(IBindCallback* _callback, const CString url, DWORD timeout = INFINITE);
public:
	STDMETHOD(OnStartBinding)(
		/* [in] */ DWORD dwReserved,
		/* [in] */ IBinding __RPC_FAR *pib)
	{ return E_NOTIMPL; }

	STDMETHOD(GetPriority)(
		/* [out] */ LONG __RPC_FAR *pnPriority)
	{ return E_NOTIMPL; }

	STDMETHOD(OnLowResource)(
		/* [in] */ DWORD reserved)
	{ return E_NOTIMPL; }

	STDMETHOD(OnProgress)(
		/* [in] */ ULONG ulProgress,
		/* [in] */ ULONG ulProgressMax,
		/* [in] */ ULONG ulStatusCode,
		/* [in] */ LPCWSTR wszStatusText);

	STDMETHOD(OnStopBinding)(
		/* [in] */ HRESULT hresult,
		/* [unique][in] */ LPCWSTR szError)
	{ return E_NOTIMPL; }

	STDMETHOD(GetBindInfo)(
		/* [out] */ DWORD __RPC_FAR *grfBINDF,
		/* [unique][out][in] */ BINDINFO __RPC_FAR *pbindinfo)
	{ return E_NOTIMPL; }

	STDMETHOD(OnDataAvailable)(
		/* [in] */ DWORD grfBSCF,
		/* [in] */ DWORD dwSize,
		/* [in] */ FORMATETC __RPC_FAR *pformatetc,
		/* [in] */ STGMEDIUM __RPC_FAR *pstgmed)
	{ return E_NOTIMPL; }

	STDMETHOD(OnObjectAvailable)(
		/* [in] */ REFIID riid,
		/* [iid_is][in] */ IUnknown __RPC_FAR *punk)
	{ return E_NOTIMPL; }

	STDMETHOD_(ULONG, AddRef)();
	STDMETHOD_(ULONG, Release)();

	STDMETHOD(QueryInterface)(
		/* [in] */ REFIID riid,
		/* [iid_is][out] */ void __RPC_FAR *__RPC_FAR *ppvObject);
};
#pragma warning(default:4100)
#endif//__URLSTATUSCALLBACK_B7A15A9D01DC403996FC45F7F92F52D3_H__
