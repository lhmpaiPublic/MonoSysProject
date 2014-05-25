
#ifndef __ATLLISTTAGSELECT_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __ATLLISTTAGSELECT_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
//버튼 이미지 개수

class CAtlListTagSelect
{
	struct mItem
	{
		UINT id;
		BOOL bShow;
		CPoint pos;
		CString strImag;
		CString strImagmask;
	};
	class MyTraits : public CElementTraits<mItem>
	{
	public:
		static bool CompareElements(const mItem& element1, const mItem& element2)
		{
			if(element1.id==element2.id)
				return true;
			else
				return false;
		}
	};
	// CAtlMap
	typedef CAtlList<mItem,MyTraits> TAGSELECT;
	TAGSELECT StorageItem;
public:
	//생성자
	CAtlListTagSelect();
	//소멸자
	~CAtlListTagSelect();
public:
	void initTagSelect();
	//추가
	BOOL AddData(UINT _id, CPoint _pos, CString _strImage, CString _strImagmask);
	//삭제
	BOOL DeleteData(UINT _id);
	//아이템 모두 삭제
	BOOL DeleteDataAll();
	//
	BOOL GetId(UINT _id, CPoint& _pos, CString& _strImage, CString& _strImagmask);
	//
	BOOL SetShowHide(UINT _id);
	//
	BOOL GetShowFind(BOOL bfind);
	//
	void SetShowClear();
	//
	BOOL IsEmpty();
	//
	void DrawTagSelectItem(HDC hBmpDC);
};
#endif// __ATLLISTTAGSELECT_B7A15A9D01DC403996FC45F7F92F52D3_H__
