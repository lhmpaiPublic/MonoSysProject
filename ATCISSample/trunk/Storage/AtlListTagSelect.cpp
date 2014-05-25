
#include "stdAfx.h"

//--------------------------------------------------------------
//|
//|버튼 멤버 함수
//|
//---------------------------------------------------------------

//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CAtlListTagSelect::CAtlListTagSelect(void)
{
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CAtlListTagSelect::~CAtlListTagSelect(void)
{
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CAtlListTagSelect::initTagSelect()
{
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CAtlListTagSelect::AddData(UINT _id, CPoint _pos, CString _strImage, CString _strImagmask)
{
	BOOL b=FALSE;
	mItem add_teim;
	add_teim.id=_id;
	add_teim.bShow=FALSE;
	add_teim.pos=_pos;
	add_teim.strImag=_strImage;
	add_teim.strImagmask=_strImagmask;
	StorageItem.AddHead(add_teim);
	b = TRUE;
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CAtlListTagSelect::DeleteData(UINT _id)
{
	BOOL b=FALSE;
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CAtlListTagSelect::DeleteDataAll()
{
	StorageItem.RemoveAll();
	return TRUE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CAtlListTagSelect::GetId(UINT _id, CPoint& _pos, CString& _strImage, CString& _strImagmask)
{
	BOOL b=FALSE;

	mItem search_item;
	search_item.id=_id;
	search_item.pos=_pos;
	search_item.strImag=_strImage;
	search_item.strImagmask=_strImagmask;
	POSITION pos =  StorageItem.Find(search_item);
	if(pos!=NULL)
	{
		mItem get_item;
		get_item = StorageItem.GetAt(pos);
		_pos = get_item.pos;
		_strImage = get_item.strImag;
		_strImagmask = get_item.strImagmask;
		b=get_item.bShow;
	}		
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CAtlListTagSelect::SetShowHide(UINT _id)
{
	BOOL b=FALSE;
	mItem search_item;
	search_item.id=_id;
	POSITION pos =  StorageItem.Find(search_item);
	if(pos!=NULL)
	{
		mItem get_item;
		get_item = StorageItem.GetAt(pos);
		get_item.bShow^=1;
		StorageItem.SetAt(pos, get_item);
		b = TRUE;
	}		
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CAtlListTagSelect::SetShowClear()
{
	POSITION pos =  StorageItem.GetHeadPosition();
	while(pos!=NULL)
	{
		mItem get_item;
		get_item = StorageItem.GetAt(pos);
		get_item.bShow=FALSE;
		StorageItem.SetAt(pos, get_item);
		StorageItem.GetNext(pos);
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CAtlListTagSelect::GetShowFind(BOOL bfind)
{
	if(bfind==TRUE)
	{
		POSITION pos =  StorageItem.GetHeadPosition();
		while(pos!=NULL)
		{
			mItem get_item;
			get_item = StorageItem.GetAt(pos);
			if(get_item.bShow)
				return FALSE;
			StorageItem.GetNext(pos);
		}
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CAtlListTagSelect::IsEmpty()
{
	return StorageItem.IsEmpty();
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CAtlListTagSelect::DrawTagSelectItem(HDC hBmpDC)
{
	POSITION pos =  StorageItem.GetHeadPosition();
	while(pos!=NULL)
	{
		mItem get_item;
		get_item = StorageItem.GetAt(pos);
		if(get_item.bShow==TRUE)
		{
			HDC hdcSrc = ::CreateCompatibleDC(hBmpDC);
			CGdiPlusBitmapResource pBitmapSrc;
			pBitmapSrc.FileLoad(get_item.strImag);
			CBitmap hbitsrc = pBitmapSrc.GetWinBitmap();
			SIZE bmSize1;
			hbitsrc.GetSize(bmSize1);
			CBitmapHandle hOldBmp3 = (HBITMAP)::SelectObject(hdcSrc, hbitsrc);

			HDC hdcMask = ::CreateCompatibleDC(hBmpDC);
			CGdiPlusBitmapResource pBitmapmask;
			pBitmapmask.FileLoad(get_item.strImagmask);
			CBitmap hbitmask = pBitmapmask.GetWinBitmap();
			SIZE bmSize2;
			hbitmask.GetSize(bmSize2);
			CBitmapHandle hOldBmp4 = (HBITMAP)::SelectObject(hdcMask, hbitmask);

			BitBlt(hBmpDC, get_item.pos.x, get_item.pos.y, bmSize1.cx, bmSize1.cy, hdcSrc, 0, 0, SRCINVERT);
			BitBlt(hBmpDC, get_item.pos.x, get_item.pos.y, bmSize2.cx, bmSize2.cy, hdcMask, 0, 0, SRCAND);
			BitBlt(hBmpDC, get_item.pos.x, get_item.pos.y, bmSize1.cx, bmSize1.cy, hdcSrc, 0, 0, SRCINVERT);

			::SelectObject(hdcSrc, hOldBmp3);
			::SelectObject(hdcMask, hOldBmp4);
			::DeleteDC(hdcSrc);
			::DeleteDC(hdcMask);
		}
		StorageItem.GetNext(pos);
	}
}