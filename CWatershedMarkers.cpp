// CWatershedMarkers.cpp: 实现文件
//

#include "pch.h"
#include "11123270xxx.h"
#include "afxdialogex.h"
#include "CWatershedMarkers.h"
#include <opencv2/opencv.hpp>


// CWatershedMarkers 对话框

IMPLEMENT_DYNAMIC(CWatershedMarkers, CDialogEx)

CWatershedMarkers::CWatershedMarkers(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_WATER_MARKERS, pParent)
{

}

CWatershedMarkers::~CWatershedMarkers()
{
}

void CWatershedMarkers::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CWatershedMarkers, CDialogEx)
    ON_WM_PAINT()
END_MESSAGE_MAP()


// CWatershedMarkers 消息处理程序
void CWatershedMarkers::SetImage(const cv::Mat& img)
{
	m_img = img.clone();
    if (GetSafeHwnd()) {
        CRect rectWindow, rectClient;
        GetWindowRect(&rectWindow);
        GetClientRect(&rectClient);

        int borderWidth = (rectWindow.Width() - rectClient.Width());
        int borderHeight = (rectWindow.Height() - rectClient.Height());

        int width = m_img.cols + borderWidth;
        int height = m_img.rows + borderHeight;

        SetWindowPos(nullptr, 0, 0, width, height, SWP_NOMOVE | SWP_NOZORDER);
        Invalidate();
    }

}

BOOL CWatershedMarkers::OnInitDialog()
{
    CDialogEx::OnInitDialog();
    if (!m_img.empty()) {
        CRect rectWindow, rectClient;
        GetWindowRect(&rectWindow);
        GetClientRect(&rectClient);

        int borderWidth = (rectWindow.Width() - rectClient.Width());
        int borderHeight = (rectWindow.Height() - rectClient.Height());

        int width = m_img.cols + borderWidth;
        int height = m_img.rows + borderHeight;

        SetWindowPos(nullptr, 0, 0, width, height, SWP_NOMOVE | SWP_NOZORDER);
    }
    // 将cv::Mat转为CImage
    CImage cimage;
    cv::Mat rgb;
    if (m_img.channels() == 1)
        cv::cvtColor(m_img, rgb, cv::COLOR_GRAY2BGR);
    else
        rgb = m_img;
    cimage.Create(rgb.cols, rgb.rows, 24);
    for (int y = 0; y < rgb.rows; y++) {
        uchar* pSrc = rgb.ptr<uchar>(y);
        uchar* pDst = (uchar*)cimage.GetPixelAddress(0, y);
        memcpy(pDst, pSrc, rgb.cols * 3);
    }
    HBITMAP hBmp = (HBITMAP)cimage.Detach();

    return TRUE;
}

void CWatershedMarkers::OnPaint()
{
    CPaintDC dc(this);
    if (!m_img.empty()) {
        // 转换为CImage
        CImage cimage;
        cv::Mat rgb;
        if (m_img.channels() == 1)
            cv::cvtColor(m_img, rgb, cv::COLOR_GRAY2BGR);
        else
            rgb = m_img;
        cimage.Create(rgb.cols, rgb.rows, 24);
        for (int y = 0; y < rgb.rows; y++) {
            uchar* pSrc = rgb.ptr<uchar>(y);
            uchar* pDst = (uchar*)cimage.GetPixelAddress(0, y);
            memcpy(pDst, pSrc, rgb.cols * 3);
        }
        cimage.Draw(dc, 0, 0);
    }
}
