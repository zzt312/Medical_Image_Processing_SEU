#pragma once
#include "afxdialogex.h"
class CDib;

// CDlgHistogram 对话框

class CDlgHistogram : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgHistogram)

public:
	CDlgHistogram(CWnd* pParent = nullptr,CDib *pDib = nullptr);   // 标准构造函数
	virtual ~CDlgHistogram();
	long** m_pColorHists; // 彩色直方图数据 [B][G][R]
	BOOL m_bIsColor;      // 是否为彩色图像
// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIG_HISTO };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnPaint();

public:
	long* m_pHist;
	int m_nMax;
};
