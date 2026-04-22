#pragma once
#include "afxdialogex.h"
#include "Dib.h"


// CNotchFilterDialog 对话框

class CNotchFilterDialog : public CDialogEx
{
	DECLARE_DYNAMIC(CNotchFilterDialog)

public:
	CNotchFilterDialog(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CNotchFilterDialog();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_NOTCH_FILTER };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	CStatic m_picSpectrum;
public:
    CNotchFilterDialog(CWnd* pParent, CDib* pDib); // 构造函数传入Dib指针

    CDib* m_pDib; // 图像数据指针
    std::vector<CPoint> m_noisePoints; // 存储噪声点坐标
    int m_radius = 5; // 陷波半径

protected:
    virtual BOOL OnInitDialog();
    afx_msg void OnPaint();
    afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);
    void OnOK();
    void OnSizing(UINT nSide, LPRECT lpRect);
    void OnSize(UINT nType, int cx, int cy);
};
