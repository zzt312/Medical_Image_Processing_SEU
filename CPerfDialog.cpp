// CPerfDialog.cpp: 实现文件
//

#include "pch.h"
#include "11123270xxx.h"
#include "afxdialogex.h"
#include "CPerfDialog.h"


// CPerfDialog 对话框

IMPLEMENT_DYNAMIC(CPerfDialog, CDialogEx)

CPerfDialog::CPerfDialog(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_TIME, pParent)
{
	m_dSingleTime = 0.0;
	m_dMultiTime = 0.0;
}

CPerfDialog::~CPerfDialog()
{
}

void CPerfDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CPerfDialog, CDialogEx)
END_MESSAGE_MAP()


// CPerfDialog 消息处理程序
BOOL CPerfDialog::OnInitDialog() {
    CDialogEx::OnInitDialog();
    CString strMsg;
    strMsg.Format(_T("单线程耗时: %.2f 毫秒"), m_dSingleTime);
    SetDlgItemText(IDC_STATIC_SINGLE, strMsg);
    strMsg.Format(_T("多线程耗时: %.2f 毫秒"), m_dMultiTime);
    SetDlgItemText(IDC_STATIC_MULTI, strMsg);
    return TRUE;
}