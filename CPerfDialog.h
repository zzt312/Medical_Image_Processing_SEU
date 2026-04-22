#pragma once
#include "afxdialogex.h"


// CPerfDialog 对话框

class CPerfDialog : public CDialogEx
{
	DECLARE_DYNAMIC(CPerfDialog)

public:
	CPerfDialog(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CPerfDialog();

public:
	double m_dSingleTime;
	double m_dMultiTime;
	BOOL OnInitDialog();
// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_TIME };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
};
