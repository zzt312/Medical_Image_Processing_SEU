#pragma once
#include "afxdialogex.h"


// CWatershedMarkers 对话框

class CWatershedMarkers : public CDialogEx
{
	DECLARE_DYNAMIC(CWatershedMarkers)

public:
	CWatershedMarkers(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CWatershedMarkers();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_WATER_MARKERS };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	void SetImage(const cv::Mat& img);
	cv::Mat m_img;
	virtual BOOL OnInitDialog();
	void OnPaint();
};
