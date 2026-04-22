#pragma once
#include "afxdialogex.h"


// CWatershedEdge 对话框

class CWatershedEdge : public CDialogEx
{
	DECLARE_DYNAMIC(CWatershedEdge)

public:
	CWatershedEdge(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CWatershedEdge();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_WATERSHED_EDGE };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	void SetImage(const cv::Mat& img);
	BOOL OnInitDialog();
	cv::Mat m_img;
	afx_msg void OnPaint();
};
