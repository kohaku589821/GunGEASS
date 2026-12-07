#pragma once
#include"CImage.h"
#include "Global.h"

class CSelect
{
public:
	CSelect();
	~CSelect();

	//更新と描画の関数
	void Update();
	void Draw();


	//CImageのポインタを受け取る関数
	void SetImage(CImage* m_pSelect) { m_pTItle = m_pSelect; }
	void SetImage2(CImage* m_pSelect) { m_pmojiImg = m_pSelect; }

	void SetSelectCnt(int* pSelectCnt) { m_pSelectCnt = pSelectCnt;}


private:
	CImage* m_pTItle;
	CImage* m_pmojiImg;

	int* m_pSelectCnt;

};

