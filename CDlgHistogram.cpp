// CDlgHistogram.cpp: 实现文件
//

#include "pch.h"
#include "11123270xxx.h"
#include "afxdialogex.h"
#include "CDlgHistogram.h"
#include "Dib.h"


// CDlgHistogram 对话框

IMPLEMENT_DYNAMIC(CDlgHistogram, CDialogEx)

CDlgHistogram::CDlgHistogram(CWnd* pParent /*=nullptr*/,CDib *pDib)
	: CDialogEx(IDD_DIG_HISTO, pParent), m_pHist(NULL), m_nMax(0)
{
	if (pDib != NULL) {
		if (pDib->GetBPP() == 8) {
			m_pHist = pDib->GrayValueCount();
			m_nMax = pDib->GetMaxColorTableEntries();
		}
		else if (pDib->GetBPP() == 24) {
			m_pColorHists = pDib->GetColorHistograms();
			m_bIsColor = TRUE;
			m_nMax = 256; // 每个通道256级
		}
	}
}

CDlgHistogram::~CDlgHistogram()
{
	if (m_pHist) delete[] m_pHist;
	if (m_pColorHists) {
		for (int i = 0; i < 3; i++)
			delete[] m_pColorHists[i];
		delete[] m_pColorHists;
	}
}

void CDlgHistogram::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlgHistogram, CDialogEx)
	ON_WM_PAINT()
END_MESSAGE_MAP()


// CDlgHistogram 消息处理程序

void CDlgHistogram::OnPaint()
{
    CPaintDC dc(this);
    if (!m_pHist && !m_pColorHists) return;

    CRect rect;
    GetClientRect(&rect);
    CWnd* pWnd = GetDlgItem(IDC_STATIC);
    pWnd->GetWindowRect(&rect);
    ScreenToClient(&rect);
    CDC* pDC = &dc;

    pWnd->UpdateWindow();
    pDC->Rectangle(rect);

    CPen axisPen(PS_SOLID, 2, RGB(0, 0, 0));
    CPen* pOldPen = pDC->SelectObject(&axisPen);

    rect.DeflateRect(20, 20);

    // Draw coordinate system
    pDC->MoveTo(rect.left, rect.bottom);
    pDC->LineTo(rect.left, rect.top);
    pDC->LineTo(rect.left - 5, rect.top + 5);
    pDC->MoveTo(rect.left, rect.top);
    pDC->LineTo(rect.left + 5, rect.top + 5);

    pDC->MoveTo(rect.left, rect.bottom);
    pDC->LineTo(rect.right, rect.bottom);
    pDC->LineTo(rect.right - 5, rect.bottom - 5);
    pDC->MoveTo(rect.right, rect.bottom);
    pDC->LineTo(rect.right - 5, rect.bottom + 5);

    const float fDelta = (rect.Width() - 10.0f) / 256.0f;

    if (m_bIsColor && m_pColorHists)
    {
        COLORREF colors[3] = { RGB(0,0,255), RGB(0,255,0), RGB(255,0,0) };
        for (int ch = 0; ch < 3; ch++)
        {
            CPen channelPen(PS_SOLID, 1, colors[ch]);
            CPen* pOldChannelPen = pDC->SelectObject(&channelPen);

            long nMaxCount = 0;
            for (int i = 0; i < 256; i++)
                if (m_pColorHists[ch][i] > nMaxCount)
                    nMaxCount = m_pColorHists[ch][i];

            for (int i = 0; i < 256; i++)
            {
                if (nMaxCount > 0)
                {
                    double dRatio = (double)m_pColorHists[ch][i] / nMaxCount;
                    int y = rect.bottom - 2 - (int)(dRatio * (rect.Height() - 10));
                    pDC->MoveTo(rect.left + (int)(i * fDelta) + 2, rect.bottom - 2);
                    pDC->LineTo(rect.left + (int)(i * fDelta) + 2, y);
                }
            }
            pDC->SelectObject(pOldChannelPen);
        }
    }
    else if (m_pHist)
    {
        CPen bluePen(PS_SOLID, 1, RGB(0, 0, 255));
        pDC->SelectObject(&bluePen);

        int nMax = 0;
        for (int i = 0; i < m_nMax; i++)
            if (m_pHist[i] > nMax) nMax = m_pHist[i];

        for (int i = 0; i < m_nMax; i++)
        {
            if (nMax > 0)
            {
                double dRatio = (double)m_pHist[i] / nMax;
                int y = rect.bottom - 2 - (int)(dRatio * (rect.Height() - 10));
                pDC->MoveTo(rect.left + (int)(i * fDelta) + 2, rect.bottom - 2);
                pDC->LineTo(rect.left + (int)(i * fDelta) + 2, y);
            }
        }
    }

    // Draw scale marks
    for (int i = 0; i < 256; i += 32)
    {
        int xPos = rect.left + (int)(i * fDelta) + 2;
        pDC->MoveTo(xPos, rect.bottom - 2);
        pDC->LineTo(xPos, rect.bottom + 3);
    }

    pDC->SelectObject(pOldPen);

}
