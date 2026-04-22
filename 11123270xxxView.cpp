
// 11123270xxxView.cpp: CMy11123270xxxView 类的实现
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS 可以在实现预览、缩略图和搜索筛选器句柄的
// ATL 项目中进行定义，并允许与该项目共享文档代码。
#ifndef SHARED_HANDLERS
#include "11123270xxx.h"
#endif

#include "11123270xxxDoc.h"
#include "11123270xxxView.h"
#include "MainFrm.h"
#include "CPaletteDialog.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CMy11123270xxxView

IMPLEMENT_DYNCREATE(CMy11123270xxxView, CView)

BEGIN_MESSAGE_MAP(CMy11123270xxxView, CView)
	// 标准打印命令
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview)
	ON_WM_MOUSEMOVE()
	ON_COMMAND(ID_IMAGE_CENTRE, &CMy11123270xxxView::OnImageCentre)
	ON_COMMAND(ID_IMAGE_RESET, &CMy11123270xxxView::OnImageReset)
	ON_COMMAND(ID_PSEUDOCOLOR, &CMy11123270xxxView::OnPseudocolor)
END_MESSAGE_MAP()

// CMy11123270xxxView 构造/析构

CMy11123270xxxView::CMy11123270xxxView() noexcept
{
	// TODO: 在此处添加构造代码

}

CMy11123270xxxView::~CMy11123270xxxView()
{
}

BOOL CMy11123270xxxView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: 在此处通过修改
	//  CREATESTRUCT cs 来修改窗口类或样式

	return CView::PreCreateWindow(cs);
}

// CMy11123270xxxView 绘图

void CMy11123270xxxView::OnDraw(CDC* pDC)
{
	CMy11123270xxxDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc || !pDoc->m_dib) return;

	int x = pDoc->m_imagePosition.x;
	int y = pDoc->m_imagePosition.y;

	// 如果处于居中模式，实时计算位置（应对窗口大小变化）
	if (pDoc->m_bCenterImage)
	{
		CRect clientRect;
		GetClientRect(&clientRect);
		x = (clientRect.Width() - pDoc->m_dib->GetWidth()) / 2;
		y = (clientRect.Height() - pDoc->m_dib->GetHeight()) / 2;
	}

	pDoc->m_dib->Draw(pDC->m_hDC, x, y);

	// 更新状态栏
	CMainFrame* pMainFrame = (CMainFrame*)AfxGetMainWnd();
	if (pMainFrame)
	{
		pMainFrame->UpdateStatusBarWithImageInfo(*pDoc->m_dib);
	}
}


// CMy11123270xxxView 打印

BOOL CMy11123270xxxView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// 默认准备
	return DoPreparePrinting(pInfo);
}

void CMy11123270xxxView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 添加额外的打印前进行的初始化过程
}

void CMy11123270xxxView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 添加打印后进行的清理过程
}


// CMy11123270xxxView 诊断

#ifdef _DEBUG
void CMy11123270xxxView::AssertValid() const
{
	CView::AssertValid();
}

void CMy11123270xxxView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CMy11123270xxxDoc* CMy11123270xxxView::GetDocument() const // 非调试版本是内联的
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CMy11123270xxxDoc)));
	return (CMy11123270xxxDoc*)m_pDocument;
}
#endif //_DEBUG

// 将鼠标坐标转换为图像坐标
CPoint CMy11123270xxxView::ConvertToImagePoint(CPoint point) const {
	return point;
}
// 鼠标移动事件处理
void CMy11123270xxxView::OnMouseMove(UINT nFlags, CPoint point) {
	CDib* pDib = GetDocument()->m_dib;
	if (pDib && pDib->m_pFrequencyData) {
		CPoint imgPoint = ConvertToImagePoint(point);  // 转换为图像坐标
		int width = pDib->GetWidth();
		int height = pDib->GetHeight();

		// 检查坐标是否在图像范围内
		if (imgPoint.x >= 0 && imgPoint.x < width && imgPoint.y >= 0 && imgPoint.y < height) {
			int index = imgPoint.y * width + imgPoint.x;
			complex<double> value = pDib->m_pFrequencyData[index];

			// 计算幅值和相位（弧度转角度）
			double magnitude = abs(value);
			double phase = arg(value) * 180.0 / 3.141592653589793;

			// 更新状态栏
			CString str;
			str.Format(_T("幅值: %.2f, 相位: %.2f°"), magnitude, phase);
			GetParentFrame()->SetMessageText(str);  // 直接设置状态栏文本
		}
	}
	CView::OnMouseMove(nFlags, point);
}

// CMy11123270xxxView 消息处理程序


void CMy11123270xxxView::OnImageCentre()
{
	// TODO: 在此添加命令处理程序代码
	CMy11123270xxxDoc* pDoc = GetDocument();
	if (pDoc)
	{
		// 计算居中位置
		CRect clientRect;
		GetClientRect(&clientRect);
		pDoc->m_imagePosition.x = (clientRect.Width() - pDoc->m_dib->GetWidth()) / 2;
		pDoc->m_imagePosition.y = (clientRect.Height() - pDoc->m_dib->GetHeight()) / 2;

		pDoc->m_bCenterImage = TRUE;
		Invalidate(); // 触发重绘
	}
}

void CMy11123270xxxView::OnImageReset()
{
	// TODO: 在此添加命令处理程序代码
	CMy11123270xxxDoc* pDoc = GetDocument();
	if (pDoc)
	{
		pDoc->m_bCenterImage = FALSE;
		pDoc->m_imagePosition = CPoint(0, 0); // 重置位置
		Invalidate(); // 触发重绘
	}
}

void CMy11123270xxxView::OnPseudocolor()
{
	// TODO: 在此添加命令处理程序代码
	CMy11123270xxxDoc* pDoc = GetDocument();
	if (!pDoc || !pDoc->m_dib || pDoc->m_dib->GetBPP() != 8) {
		AfxMessageBox(_T("请先加载8位灰度图像"));
		return;
	}

	CPaletteDialog dlg;
	dlg.m_clrStart = RGB(0, 0, 255);  // 默认蓝色起始
	dlg.m_clrEnd = RGB(255, 0, 0);    // 默认红色结束
	
	if (dlg.DoModal() == IDOK)
	{
		// 获取用户设置参数
		int nMinVal, nMaxVal;
		dlg.GetValues(nMinVal, nMaxVal);

		// 应用伪彩变换
		RGBQUAD pal[256];
		BYTE r1 = GetRValue(dlg.m_clrStart);
		BYTE g1 = GetGValue(dlg.m_clrStart);
		BYTE b1 = GetBValue(dlg.m_clrStart);
		BYTE r2 = GetRValue(dlg.m_clrEnd);
		BYTE g2 = GetGValue(dlg.m_clrEnd);
		BYTE b2 = GetBValue(dlg.m_clrEnd);

		for (int i = 0; i < 256; ++i)
		{
			float t = (i < nMinVal) ? 0 :
				(i > nMaxVal) ? 1 :
				(float)(i - nMinVal) / (nMaxVal - nMinVal);

			pal[i].rgbRed = r1 + (r2 - r1) * t;
			pal[i].rgbGreen = g1 + (g2 - g1) * t;
			pal[i].rgbBlue = b1 + (b2 - b1) * t;
		}

		// 更新调色板
		pDoc->m_dib->SetColorTable(0, 256, pal);
		Invalidate();  // 触发重绘
		UpdateWindow();
	}
}
