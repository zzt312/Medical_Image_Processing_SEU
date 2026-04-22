
// 11123270xxxView.h: CMy11123270xxxView 类的接口
//

#pragma once


class CMy11123270xxxView : public CView
{
protected: // 仅从序列化创建
	CMy11123270xxxView() noexcept;
	DECLARE_DYNCREATE(CMy11123270xxxView)

// 特性
public:
	CMy11123270xxxDoc* GetDocument() const;

	afx_msg void OnMouseMove(UINT nFlags, CPoint point);  // 鼠标移动事件
	CPoint ConvertToImagePoint(CPoint screenPoint) const; // 坐标转换

// 操作
public:

// 重写
public:
	virtual void OnDraw(CDC* pDC);  // 重写以绘制该视图
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

// 实现
public:
	virtual ~CMy11123270xxxView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// 生成的消息映射函数
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnImageCentre();
	afx_msg void OnImageReset();
	afx_msg void OnPseudocolor();
};

#ifndef _DEBUG  // 11123270xxxView.cpp 中的调试版本
inline CMy11123270xxxDoc* CMy11123270xxxView::GetDocument() const
   { return reinterpret_cast<CMy11123270xxxDoc*>(m_pDocument); }
#endif

