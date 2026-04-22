// CNotchFilterDialog.cpp: 实现文件
//

#include "pch.h"
#include "11123270xxx.h"
#include "afxdialogex.h"
#include "CNotchFilterDialog.h"
#include "Dib.h"


// CNotchFilterDialog 对话框

IMPLEMENT_DYNAMIC(CNotchFilterDialog, CDialogEx)

CNotchFilterDialog::CNotchFilterDialog(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_NOTCH_FILTER, pParent)
{

}

CNotchFilterDialog::~CNotchFilterDialog()
{
}

void CNotchFilterDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_SPECTRUM_VIEW, m_picSpectrum);
}


BEGIN_MESSAGE_MAP(CNotchFilterDialog, CDialogEx)
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
    ON_WM_SIZING() // 添加消息映射
    ON_WM_SIZE()   // 添加消息映射
END_MESSAGE_MAP()


// CNotchFilterDialog 消息处理程序
CNotchFilterDialog::CNotchFilterDialog(CWnd* pParent, CDib* pDib)
    : CDialogEx(IDD_NOTCH_FILTER, pParent), m_pDib(pDib) {
    // 执行FFT并生成频域图像
    m_pDib->FFT2D();
    m_pDib->ShowFrequencySpectrum();
}

BOOL CNotchFilterDialog::OnInitDialog() {
    CDialogEx::OnInitDialog();

    // 获取频域图像的宽度和高度
    int imageWidth = m_pDib->GetWidth();
    int imageHeight = m_pDib->GetHeight();

    // 调整 Picture Control 的尺寸
    CRect rect;
    m_picSpectrum.GetWindowRect(&rect);
    ScreenToClient(&rect);
    rect.right = rect.left + imageWidth;
    rect.bottom = rect.top + imageHeight;
    m_picSpectrum.MoveWindow(&rect);

    // 设置对话框的初始大小
    SetWindowPos(NULL, 0, 0,
        1000, // 初始宽度
        900,  // 初始高度
        SWP_NOMOVE | SWP_NOZORDER); // 保持当前位置，不改变 Z 顺序

    // 确保频域图像已生成
    m_pDib->ShowFrequencySpectrum();

    // 强制重绘频谱控件
    UpdateWindow();

    return TRUE;
}



void CNotchFilterDialog::OnPaint() {
    CPaintDC dc(this);
    CRect rect;
    m_picSpectrum.GetClientRect(&rect);

    // 使用内存DC进行双缓冲绘制
    CDC memDC;
    memDC.CreateCompatibleDC(&dc);
    CBitmap bmp;
    bmp.CreateCompatibleBitmap(&dc, rect.Width(), rect.Height());
    CBitmap* pOldBmp = memDC.SelectObject(&bmp);

    // 设置拉伸模式为 HALFTONE 以消除锯齿和网格线
    dc.SetStretchBltMode(HALFTONE);
    dc.SetBrushOrg(0, 0); // 确保 HALFTONE 模式下的刷子原点正确

    // 确保频域图像被正确绘制
    if (m_pDib) {
        m_pDib->Draw(memDC.m_hDC, 0, 0, rect.Width(), rect.Height());
    }

    // 将内存DC内容复制到屏幕DC
    CDC* pDC = m_picSpectrum.GetDC();
    if (pDC) {
        pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &memDC, 0, 0, SRCCOPY);
        m_picSpectrum.ReleaseDC(pDC);
    }

    memDC.SelectObject(pOldBmp);
}




void CNotchFilterDialog::OnLButtonDown(UINT nFlags, CPoint point) {
    CRect rect;
    m_picSpectrum.GetWindowRect(&rect); // 获取控件的窗口坐标
    ScreenToClient(&rect); // 转换为对话框的客户区坐标

    // 检查鼠标是否点击在频域图像区域内
    if (!rect.PtInRect(point)) {
        CDialogEx::OnLButtonDown(nFlags, point);
        return;
    }

    // 将点击坐标转换为频域图像坐标
    CPoint freqPoint(
        (point.x - rect.left) * m_pDib->GetWidth() / rect.Width(),
        (rect.bottom - point.y) * m_pDib->GetHeight() / rect.Height() // 翻转 Y 坐标
    );

    // 添加噪声点并实时更新
    m_noisePoints.push_back(freqPoint);
    m_pDib->GenerateNotchFilter(m_noisePoints, m_radius);
    m_pDib->ShowFrequencySpectrum();

    // 强制控件立即重绘（包含子控件）
    m_picSpectrum.RedrawWindow(NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW);

    CDialogEx::OnLButtonDown(nFlags, point);
}


BOOL CNotchFilterDialog::OnEraseBkgnd(CDC* pDC) {
	// 禁用背景擦除以避免闪烁
	return TRUE;
}
void CNotchFilterDialog::OnOK() {
	// 应用陷波滤波器
	m_pDib->ApplyNotchFilter();
	CDialogEx::OnOK();
}

// 添加 OnSizing 函数，禁止调整窗口大小
void CNotchFilterDialog::OnSizing(UINT nSide, LPRECT lpRect) {
   
    CDialogEx::OnSizing(nSide, lpRect);
}

// 添加 OnSize 函数，防止窗口内容被拉伸
void CNotchFilterDialog::OnSize(UINT nType, int cx, int cy) {
    CDialogEx::OnSize(nType, cx, cy);
}