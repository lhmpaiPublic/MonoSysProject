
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
CAtlListRectId::CAtlListRectId(void):
ItemSize(0)
{
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CAtlListRectId::~CAtlListRectId(void)
{
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CAtlListRectId::initRectId(int setsize)
{
	ItemSize = setsize;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CAtlListRectId::AddData(int storagekey, UINT _id, CRect _rect)
{
	BOOL b=FALSE;
	if(ItemSize>storagekey)
	{
		mItem add_teim;
		add_teim.id=_id;
		add_teim.rect=_rect;
		StorageItem[storagekey].AddHead(add_teim);
		b = TRUE;
	}
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CAtlListRectId::DeleteData(int storagekey, CRect _rect)
{
	BOOL b=FALSE;
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CAtlListRectId::DeleteDataAll()
{
	for(int i = 0; i < ItemSize; i++)
		StorageItem[i].RemoveAll();
	return TRUE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CAtlListRectId::GetId(int storagekey, CRect _rect, UINT& id)
{
	BOOL b=FALSE;
	if(ItemSize>storagekey)
	{
		mItem search_item;
		search_item.id=id;
		search_item.rect=_rect;
		POSITION pos =  StorageItem[storagekey].Find(search_item);
		if(pos!=NULL)
		{
			id = StorageItem[storagekey].GetAt(pos).id;
			b=TRUE;
		}		
	}
	return b;
}


