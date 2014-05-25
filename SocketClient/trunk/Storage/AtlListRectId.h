
#ifndef __ATLLISTRECTID_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __ATLLISTRECTID_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
//버튼 이미지 개수

#define ATLLISTRECTID_MAXLEN 10
class CAtlListRectId
{
	int ItemSize;
	struct mItem
	{
		UINT id;
		CRect rect;
	};
	class MyTraits : public CElementTraits<mItem>
	{
	public:
		static bool CompareElements(const mItem& element1, const mItem& element2)
		{
			CRect rc = element1.rect;
			UINT id = element1.id;
			CRect comparerc = element2.rect;
			if((comparerc.left > rc.left && comparerc.left < rc.right) && (comparerc.top > rc.top && comparerc.top < rc.bottom))
				return true;
			else
				return false;
		}
		virtual ~MyTraits(){}
	};
	// CAtlMap
	typedef CAtlList<mItem,MyTraits> RECTID;
	RECTID StorageItem[ATLLISTRECTID_MAXLEN];
public:
	//생성자
	CAtlListRectId();
	//소멸자
	~CAtlListRectId();
public:
	void initRectId(int setsize);
	//추가
	BOOL AddData(int storagekey, UINT _id, CRect _rect);
	//삭제
	BOOL DeleteData(int storagekey, CRect _rect);
	//아이템 모두 삭제
	BOOL DeleteDataAll();
	//
	BOOL GetId(int storagekey, CRect _rect, UINT& id);
};
#endif// __ATLLISTRECTID_B7A15A9D01DC403996FC45F7F92F52D3_H__
