
// 11123270xxxDoc.cpp: CMy11123270xxxDoc 类的实现
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS 可以在实现预览、缩略图和搜索筛选器句柄的
// ATL 项目中进行定义，并允许与该项目共享文档代码。
#ifndef SHARED_HANDLERS
#include "11123270xxx.h"
#endif

#include "11123270xxxDoc.h"
#include "CDlgHistogram.h"
#include "CPerfDialog.h"
#include <propkey.h>
#include "Dib.h"
#include "CNotchFilterDialog.h"
#include "COpenCVProcess.h"
#include "CWatershedMarkers.h"
#include "CWatershedEdge.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CMy11123270xxxDoc

IMPLEMENT_DYNCREATE(CMy11123270xxxDoc, CDocument)

BEGIN_MESSAGE_MAP(CMy11123270xxxDoc, CDocument)
	ON_COMMAND(ID_INVERT, &CMy11123270xxxDoc::OnInvert)
	ON_COMMAND(ID_RED, &CMy11123270xxxDoc::OnRed)
	ON_COMMAND(ID_GREEN, &CMy11123270xxxDoc::OnGreen)
	ON_COMMAND(ID_BLUE, &CMy11123270xxxDoc::OnBlue)
	ON_COMMAND(ID_RESTORE, &CMy11123270xxxDoc::OnRestore)
	ON_COMMAND(ID_LINEARTRANSFORM, &CMy11123270xxxDoc::OnLineartransform)
	ON_COMMAND(ID_RESTORELINEARTRANSFORM, &CMy11123270xxxDoc::OnRestorelineartransform)
	ON_COMMAND(ID_BITPLANE0, &CMy11123270xxxDoc::OnBitplane0)
	ON_COMMAND(ID_BITPLANE1, &CMy11123270xxxDoc::OnBitplane1)
	ON_COMMAND(ID_BITPLANE2, &CMy11123270xxxDoc::OnBitplane2)
	ON_COMMAND(ID_BITPLANE3, &CMy11123270xxxDoc::OnBitplane3)
	ON_COMMAND(ID_BITPLANE4, &CMy11123270xxxDoc::OnBitplane4)
	ON_COMMAND(ID_BITPLANE5, &CMy11123270xxxDoc::OnBitplane5)
	ON_COMMAND(ID_BITPLANE6, &CMy11123270xxxDoc::OnBitplane6)
	ON_COMMAND(ID_BITPLANE7, &CMy11123270xxxDoc::OnBitplane7)
	ON_COMMAND(ID_RESTORE_BITPLANES, &CMy11123270xxxDoc::OnRestoreBitPlanes)
	ON_COMMAND(ID_HISTOGRAME, &CMy11123270xxxDoc::OnHistograme)
	ON_COMMAND(ID_HISTO_EQUAL, &CMy11123270xxxDoc::OnHistoEqual)
	ON_COMMAND(ID_RESTOREALL, &CMy11123270xxxDoc::OnRestoreall)
	ON_COMMAND(ID_SMOOTH, &CMy11123270xxxDoc::OnSmooth)
	ON_COMMAND(ID_LAPLACE_TRANSFORM, &CMy11123270xxxDoc::OnLaplaceTransform)
	ON_COMMAND(ID_LAPLACE_ENHANCE, &CMy11123270xxxDoc::OnLaplaceEnhance)
	ON_COMMAND(ID_GAUSSIAN_1, &CMy11123270xxxDoc::OnGaussian1)
	ON_COMMAND(ID_GAUSAIAN_5, &CMy11123270xxxDoc::OnGausaian5)
	ON_COMMAND(ID_GAUSSIAN_9, &CMy11123270xxxDoc::OnGaussian9)
	ON_COMMAND(ID_GAUSSIAN_13, &CMy11123270xxxDoc::OnGaussian13)
	ON_COMMAND(ID_GAUSSIAN_MUL_1, &CMy11123270xxxDoc::OnGaussianMul1)
	ON_COMMAND(ID_GAUSSIAN_MUL_5, &CMy11123270xxxDoc::OnGaussianMul5)
	ON_COMMAND(ID_GAUSSIAN_MUL_9, &CMy11123270xxxDoc::OnGaussianMul9)
	ON_COMMAND(ID_GAUSSIAN_MUL_13, &CMy11123270xxxDoc::OnGaussianMul13)
	ON_COMMAND(ID_GRADIENT_MAG, &CMy11123270xxxDoc::OnGradientMag)
	ON_COMMAND(ID_GRADIENT_DIR, &CMy11123270xxxDoc::OnGradientDir)
	ON_COMMAND(ID_CLAHE, &CMy11123270xxxDoc::OnClahe)
	ON_COMMAND(ID_GAU_TIME_1, &CMy11123270xxxDoc::OnGauTime1)
	ON_COMMAND(ID_GAU_TIME_5, &CMy11123270xxxDoc::OnGauTime5)
	ON_COMMAND(ID_GAU_TIME_9, &CMy11123270xxxDoc::OnGauTime9)
	ON_COMMAND(ID_GAU_TIME_13, &CMy11123270xxxDoc::OnGauTime13)
	ON_COMMAND(ID_FFT_2D, &CMy11123270xxxDoc::OnFft2d)
	ON_COMMAND(ID_IDEA_LOW, &CMy11123270xxxDoc::OnIdeaLow)
	ON_COMMAND(ID_CENTREWHITEBLOCK, &CMy11123270xxxDoc::OnCentrewhiteblock)
	ON_COMMAND(ID_ROTATE, &CMy11123270xxxDoc::OnRotate)
	ON_COMMAND(ID_SCALE_2, &CMy11123270xxxDoc::OnScale2)
	ON_COMMAND(ID_SCALE_5, &CMy11123270xxxDoc::OnScale5)
	ON_COMMAND(ID_IDEA_HIGH, &CMy11123270xxxDoc::OnIdeaHigh)
	ON_COMMAND(ID_GAUSSIAN_FILTER_LOW, &CMy11123270xxxDoc::OnGaussianFilterLow)
	ON_COMMAND(ID_GAUSSIAN_FILTER_HIGH, &CMy11123270xxxDoc::OnGaussianFilterHigh)
	ON_COMMAND(ID_BUTTERWORTH_LOW, &CMy11123270xxxDoc::OnButterworthLow)
	ON_COMMAND(ID_BUTTERWORTH_HIGH, &CMy11123270xxxDoc::OnButterworthHigh)
	ON_COMMAND(ID_SOBEL_DOMAIN, &CMy11123270xxxDoc::OnSobelDomain)
	ON_COMMAND(ID_LAPLACE_DOMAIN, &CMy11123270xxxDoc::OnLaplaceDomain)
	ON_COMMAND(ID_SULTANDPEPPER_NOISE, &CMy11123270xxxDoc::OnSultandpepperNoise)
	ON_COMMAND(ID_NOISE_TEST, &CMy11123270xxxDoc::OnNoiseTest)
	ON_COMMAND(ID_MEDIAN_FILTER, &CMy11123270xxxDoc::OnMedianFilter)
	ON_COMMAND(ID_DEGRADE, &CMy11123270xxxDoc::OnDegrade)
	ON_COMMAND(ID_WIENER_FILTER, &CMy11123270xxxDoc::OnWienerFilter)
	ON_COMMAND(ID_ADAPTIVE_FILTER_GAUSSIAN, &CMy11123270xxxDoc::OnAdaptiveFilterGaussian)
	ON_COMMAND(ID_MOTION, &CMy11123270xxxDoc::OnMotion)
	ON_COMMAND(ID_PERIODIC_NOISE, &CMy11123270xxxDoc::OnPeriodicNoise)
	ON_COMMAND(ID_NOTCH_FILTER, &CMy11123270xxxDoc::OnNotchFilter)
	ON_COMMAND(ID_CONSTRAINED_LEAST_SQUARES_FILTER, &CMy11123270xxxDoc::OnConstrainedLeastSquaresFilter)
	ON_COMMAND(ID_INVERSE_ATMO, &CMy11123270xxxDoc::OnInverseAtmo)
	ON_COMMAND(ID_INVERSE_FILTER_MOTION, &CMy11123270xxxDoc::OnInverseFilterMotion)
	ON_COMMAND(ID_GAUSSIAN_NOISE_5, &CMy11123270xxxDoc::OnGaussianNoise5)
	ON_COMMAND(ID_GAUSSIAN_NOISE_10, &CMy11123270xxxDoc::OnGaussianNoise10)
	ON_COMMAND(ID_GAUSSIAN_NOISE_15, &CMy11123270xxxDoc::OnGaussianNoise15)
	ON_COMMAND(ID_RGB_TEST, &CMy11123270xxxDoc::OnRgbTest)
	ON_COMMAND(ID_RGB_TO_HSL, &CMy11123270xxxDoc::OnRgbToHsl)
	ON_COMMAND(ID_HSL_H, &CMy11123270xxxDoc::OnHslH)
	ON_COMMAND(ID_HSL_S, &CMy11123270xxxDoc::OnHslS)
	ON_COMMAND(ID_HSL_L, &CMy11123270xxxDoc::OnHslL)
	ON_COMMAND(ID_HSL_TO_RGB, &CMy11123270xxxDoc::OnHslToRgb)
	ON_COMMAND(ID_COLOR_HIS_EQUAL, &CMy11123270xxxDoc::OnColorHisEqual)
	ON_COMMAND(ID_COLOR_ATOM, &CMy11123270xxxDoc::OnColorAtom)
	ON_COMMAND(ID_COLOR_GAUSSIAN, &CMy11123270xxxDoc::OnColorGaussian)
	ON_COMMAND(ID_COLOR_WIENER, &CMy11123270xxxDoc::OnColorWiener)
	ON_COMMAND(ID_BINARIZATION, &CMy11123270xxxDoc::OnBinarization)
	ON_COMMAND(ID_COMPLEMENT, &CMy11123270xxxDoc::OnComplement)
	ON_COMMAND(ID_ERODE, &CMy11123270xxxDoc::OnErode)
	ON_COMMAND(ID_DILATE, &CMy11123270xxxDoc::OnDilate)
	ON_COMMAND(ID_FILL_HOLE, &CMy11123270xxxDoc::OnFillHole)
	ON_COMMAND(ID_COUNTER, &CMy11123270xxxDoc::OnCounter)
	ON_COMMAND(ID_OUTLINE, &CMy11123270xxxDoc::OnOutline)
	ON_COMMAND(ID_OPENCV_BINA, &CMy11123270xxxDoc::OnOpencvBina)
	ON_COMMAND(ID_OPENCV_ERODE, &CMy11123270xxxDoc::OnOpencvErode)
	ON_COMMAND(ID_OPENCV_COMPLEMENT, &CMy11123270xxxDoc::OnOpencvComplement)
	ON_COMMAND(ID_OPENCV_DILATE, &CMy11123270xxxDoc::OnOpencvDilate)
	ON_COMMAND(ID_OPENCV_FILL_HOLE, &CMy11123270xxxDoc::OnOpencvFillHole)
	ON_COMMAND(ID_OPENCV_COUNTERS, &CMy11123270xxxDoc::OnOpencvCounters)
	ON_COMMAND(ID_OPENCV_OUTLINE, &CMy11123270xxxDoc::OnOpencvOutline)
	ON_COMMAND(ID_CANNY_STEP_1, &CMy11123270xxxDoc::OnCannyStep1)
	ON_COMMAND(ID_CANNY_STEP_2, &CMy11123270xxxDoc::OnCannyStep2)
	ON_COMMAND(ID_CANNY_STEP_3, &CMy11123270xxxDoc::OnCannyStep3)
	ON_COMMAND(ID_CANNY_STEP_4, &CMy11123270xxxDoc::OnCannyStep4)
	ON_COMMAND(ID_WATER, &CMy11123270xxxDoc::OnWater)
END_MESSAGE_MAP()


// CMy11123270xxxDoc 构造/析构

CMy11123270xxxDoc::CMy11123270xxxDoc() noexcept:m_opencvprocess(nullptr)
{
	// TODO: 在此添加一次性构造代码
	m_dib = nullptr;
	
}

CMy11123270xxxDoc::~CMy11123270xxxDoc()
{
	if (m_dib != nullptr)
	{
		delete m_dib;
		m_dib = nullptr;
	}
	if (m_opencvprocess != nullptr)
	{
		delete m_opencvprocess;
		m_opencvprocess = nullptr;
	}
	m_bCenterImage = FALSE;
	m_imagePosition = CPoint(0, 0); // 默认位置
}

BOOL CMy11123270xxxDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: 在此添加重新初始化代码
	// (SDI 文档将重用该文档)

	return TRUE;
}




// CMy11123270xxxDoc 序列化

void CMy11123270xxxDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: 在此添加存储代码
	}
	else
	{
		// TODO: 在此添加加载代码
	}
}

#ifdef SHARED_HANDLERS

// 缩略图的支持
void CMy11123270xxxDoc::OnDrawThumbnail(CDC& dc, LPRECT lprcBounds)
{
	// 修改此代码以绘制文档数据
	dc.FillSolidRect(lprcBounds, RGB(255, 255, 255));

	CString strText = _T("TODO: implement thumbnail drawing here");
	LOGFONT lf;

	CFont* pDefaultGUIFont = CFont::FromHandle((HFONT) GetStockObject(DEFAULT_GUI_FONT));
	pDefaultGUIFont->GetLogFont(&lf);
	lf.lfHeight = 36;

	CFont fontDraw;
	fontDraw.CreateFontIndirect(&lf);

	CFont* pOldFont = dc.SelectObject(&fontDraw);
	dc.DrawText(strText, lprcBounds, DT_CENTER | DT_WORDBREAK);
	dc.SelectObject(pOldFont);
}

// 搜索处理程序的支持
void CMy11123270xxxDoc::InitializeSearchContent()
{
	CString strSearchContent;
	// 从文档数据设置搜索内容。
	// 内容部分应由“;”分隔

	// 例如:     strSearchContent = _T("point;rectangle;circle;ole object;")；
	SetSearchContent(strSearchContent);
}

void CMy11123270xxxDoc::SetSearchContent(const CString& value)
{
	if (value.IsEmpty())
	{
		RemoveChunk(PKEY_Search_Contents.fmtid, PKEY_Search_Contents.pid);
	}
	else
	{
		CMFCFilterChunkValueImpl *pChunk = nullptr;
		ATLTRY(pChunk = new CMFCFilterChunkValueImpl);
		if (pChunk != nullptr)
		{
			pChunk->SetTextValue(PKEY_Search_Contents, value, CHUNK_TEXT);
			SetChunkValue(pChunk);
		}
	}
}

#endif // SHARED_HANDLERS

// CMy11123270xxxDoc 诊断

#ifdef _DEBUG
void CMy11123270xxxDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CMy11123270xxxDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG


// CMy11123270xxxDoc 命令

BOOL CMy11123270xxxDoc::OnOpenDocument(LPCTSTR lpszPathName)
{
	if (!CDocument::OnOpenDocument(lpszPathName))
		return FALSE;

	// TODO:  在此添加您专用的创建代码
	if (m_dib != nullptr)
	{
		delete m_dib;
		m_dib = nullptr;
	}
	m_dib = new CDib;
	m_dib->LoadFile(lpszPathName);

	// 初始化OpenCV处理器
	if (m_opencvprocess != nullptr) {
		delete m_opencvprocess;
		m_opencvprocess = nullptr;
	}
	m_opencvprocess = new COpenCVProcess(m_dib); // 关键：在m_dib有效时创建

	if (!CDocument::OnOpenDocument(lpszPathName))
		return FALSE;

	// 加载新图像后强制初始化坐标
	m_bCenterImage = FALSE;
	m_imagePosition = CPoint(0, 0);

	return TRUE;
}


void CMy11123270xxxDoc::OnInvert()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr)
	{
		m_dib->Invert();
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnRed()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr)
	{
		m_dib->ConvertToColor("red");
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnGreen()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr)
	{
		m_dib->ConvertToColor("green");
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnBlue()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr)
	{
		m_dib->ConvertToColor("blue");
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnRestore()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr)
	{
		m_dib->RestoreColor();
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnLineartransform()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr)
	{
		m_dib->LinearTransform();
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnRestorelineartransform()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr)
	{
		m_dib->RestoreLinearTransform();
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnBitplane0()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr)
	{
		m_dib->BitPlaneSlicing(0);
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnBitplane1()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr)
	{
		m_dib->BitPlaneSlicing(1);
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnBitplane2()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr)
	{
		m_dib->BitPlaneSlicing(2);
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnBitplane3()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr)
	{
		m_dib->BitPlaneSlicing(3);
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnBitplane4()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr)
	{
		m_dib->BitPlaneSlicing(4);
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnBitplane5()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr)
	{
		m_dib->BitPlaneSlicing(5);
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnBitplane6()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr)
	{
		m_dib->BitPlaneSlicing(6);
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnBitplane7()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr)
	{
		m_dib->BitPlaneSlicing(7);
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnRestoreBitPlanes()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr)
	{
		m_dib->RestoreBitPlanes();
		UpdateAllViews(NULL);
	}
}


void CMy11123270xxxDoc::OnHistograme()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr)
	{
		CDlgHistogram dlg(nullptr,m_dib);
		dlg.DoModal();
	}
	
}

void CMy11123270xxxDoc::OnHistoEqual()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr)
	{
		m_dib->HistogramEqualization();
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnRestoreall()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr)
	{
		m_dib->RestoreAll();
		m_dib->RestoreColor();
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnSmooth()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr)
	{
		m_dib->Smoothing();
		UpdateAllViews(NULL);
	}
}


void CMy11123270xxxDoc::OnLaplaceTransform()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr)
	{
		m_dib->LaplaceTransform();
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnLaplaceEnhance()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr)
	{
		m_dib->LaplaceEnhance();
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnGaussian1()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr)
	{
		m_dib->GaussianSmooth(1.0f);
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnGausaian5()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr)
	{
		m_dib->GaussianSmooth(5.0f);
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnGaussian9()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr)
	{
		m_dib->GaussianSmooth(9.0f);
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnGaussian13()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr)
	{
		m_dib->GaussianSmooth(13.0f);
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnGaussianMul1()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->GaussianBlur_MultiThread(1.0f);
		UpdateAllViews(NULL);
	}

}

void CMy11123270xxxDoc::OnGaussianMul5()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->GaussianBlur_MultiThread(5.0f);
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnGaussianMul9()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->GaussianBlur_MultiThread(9.0f);
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnGaussianMul13()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->GaussianBlur_MultiThread(13.0f);
		UpdateAllViews(NULL);
	}
}


void CMy11123270xxxDoc::OnGradientMag()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->SobelGradientMagnitude();
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnGradientDir()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->SobelGradientDirection();
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnClahe()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->CLAHE(64, 2.0f);
		UpdateAllViews(NULL);
	}
}


void CMy11123270xxxDoc::OnGauTime1()
{
	// TODO: 在此添加命令处理程序代码
	if (!m_dib || m_dib->IsNull()) return;

	// 1. 创建备份对象
	CDib backupDib;
	if (!backupDib.Create(m_dib->GetWidth(), m_dib->GetHeight(), m_dib->GetBPP(), 0)) {
		AfxMessageBox(_T("备份位图创建失败！"));
		return;
	}

	// 2. 复制颜色表（针对8位图）
	if (m_dib->IsIndexed()) {
		int nColors = m_dib->GetMaxColorTableEntries();
		RGBQUAD* pal = new RGBQUAD[nColors];
		m_dib->GetColorTable(0, nColors, pal);
		backupDib.SetColorTable(0, nColors, pal);
		delete[] pal;
	}

	// 3. 复制像素数据
	HDC hdcSrc = m_dib->GetDC();
	HDC hdcDst = backupDib.GetDC();
	BitBlt(hdcDst, 0, 0, m_dib->GetWidth(), m_dib->GetHeight(), hdcSrc, 0, 0, SRCCOPY);
	m_dib->ReleaseDC();
	backupDib.ReleaseDC();

	LARGE_INTEGER freq, start, end;
	QueryPerformanceFrequency(&freq);

	// 4. 单线程测试
	QueryPerformanceCounter(&start);
	m_dib->GaussianSmooth(1.0f);
	QueryPerformanceCounter(&end);
	double timeSingle = (end.QuadPart - start.QuadPart) * 1000.0 / freq.QuadPart;

	// 5. 恢复原数据
	m_dib->Destroy();
	if (!m_dib->Create(backupDib.GetWidth(), backupDib.GetHeight(), backupDib.GetBPP(), 0)) {
		AfxMessageBox(_T("恢复位图失败！"));
		return;
	}
	if (backupDib.IsIndexed()) {
		int nColors = backupDib.GetMaxColorTableEntries();
		RGBQUAD* pal = new RGBQUAD[nColors];
		backupDib.GetColorTable(0, nColors, pal);
		m_dib->SetColorTable(0, nColors, pal);
		delete[] pal;
	}
	HDC hdcRestore = m_dib->GetDC();
	HDC hdcBackup = backupDib.GetDC();
	BitBlt(hdcRestore, 0, 0, backupDib.GetWidth(), backupDib.GetHeight(), hdcBackup, 0, 0, SRCCOPY);
	m_dib->ReleaseDC();
	backupDib.ReleaseDC();

	// 6. 多线程测试
	QueryPerformanceCounter(&start);
	m_dib->GaussianBlur_MultiThread(1.0f);
	QueryPerformanceCounter(&end);
	double timeMulti = (end.QuadPart - start.QuadPart) * 1000.0 / freq.QuadPart;

	// 7. 最终恢复原数据
	m_dib->Destroy();
	if (!m_dib->Create(backupDib.GetWidth(), backupDib.GetHeight(), backupDib.GetBPP(), 0)) {
		AfxMessageBox(_T("恢复位图失败！"));
		return;
	}
	if (backupDib.IsIndexed()) {
		int nColors = backupDib.GetMaxColorTableEntries();
		RGBQUAD* pal = new RGBQUAD[nColors];
		backupDib.GetColorTable(0, nColors, pal);
		m_dib->SetColorTable(0, nColors, pal);
		delete[] pal;
	}
	hdcRestore = m_dib->GetDC();
	hdcBackup = backupDib.GetDC();
	BitBlt(hdcRestore, 0, 0, backupDib.GetWidth(), backupDib.GetHeight(), hdcBackup, 0, 0, SRCCOPY);
	m_dib->ReleaseDC();
	backupDib.ReleaseDC();

	// 8. 显示结果
	CPerfDialog dlg;
	dlg.m_dSingleTime = timeSingle;
	dlg.m_dMultiTime = timeMulti;
	dlg.DoModal();

	UpdateAllViews(NULL);
}

void CMy11123270xxxDoc::OnGauTime5()
{
	// TODO: 在此添加命令处理程序代码
	if (!m_dib || m_dib->IsNull()) return;

	// 1. 创建备份对象
	CDib backupDib;
	if (!backupDib.Create(m_dib->GetWidth(), m_dib->GetHeight(), m_dib->GetBPP(), 0)) {
		AfxMessageBox(_T("备份位图创建失败！"));
		return;
	}

	// 2. 复制颜色表（针对8位图）
	if (m_dib->IsIndexed()) {
		int nColors = m_dib->GetMaxColorTableEntries();
		RGBQUAD* pal = new RGBQUAD[nColors];
		m_dib->GetColorTable(0, nColors, pal);
		backupDib.SetColorTable(0, nColors, pal);
		delete[] pal;
	}

	// 3. 复制像素数据
	HDC hdcSrc = m_dib->GetDC();
	HDC hdcDst = backupDib.GetDC();
	BitBlt(hdcDst, 0, 0, m_dib->GetWidth(), m_dib->GetHeight(), hdcSrc, 0, 0, SRCCOPY);
	m_dib->ReleaseDC();
	backupDib.ReleaseDC();

	LARGE_INTEGER freq, start, end;
	QueryPerformanceFrequency(&freq);

	// 4. 单线程测试
	QueryPerformanceCounter(&start);
	m_dib->GaussianSmooth(5.0f);
	QueryPerformanceCounter(&end);
	double timeSingle = (end.QuadPart - start.QuadPart) * 1000.0 / freq.QuadPart;

	// 5. 恢复原数据
	m_dib->Destroy();
	if (!m_dib->Create(backupDib.GetWidth(), backupDib.GetHeight(), backupDib.GetBPP(), 0)) {
		AfxMessageBox(_T("恢复位图失败！"));
		return;
	}
	if (backupDib.IsIndexed()) {
		int nColors = backupDib.GetMaxColorTableEntries();
		RGBQUAD* pal = new RGBQUAD[nColors];
		backupDib.GetColorTable(0, nColors, pal);
		m_dib->SetColorTable(0, nColors, pal);
		delete[] pal;
	}
	HDC hdcRestore = m_dib->GetDC();
	HDC hdcBackup = backupDib.GetDC();
	BitBlt(hdcRestore, 0, 0, backupDib.GetWidth(), backupDib.GetHeight(), hdcBackup, 0, 0, SRCCOPY);
	m_dib->ReleaseDC();
	backupDib.ReleaseDC();

	// 6. 多线程测试
	QueryPerformanceCounter(&start);
	m_dib->GaussianBlur_MultiThread(5.0f);
	QueryPerformanceCounter(&end);
	double timeMulti = (end.QuadPart - start.QuadPart) * 1000.0 / freq.QuadPart;

	// 7. 最终恢复原数据
	m_dib->Destroy();
	if (!m_dib->Create(backupDib.GetWidth(), backupDib.GetHeight(), backupDib.GetBPP(), 0)) {
		AfxMessageBox(_T("恢复位图失败！"));
		return;
	}
	if (backupDib.IsIndexed()) {
		int nColors = backupDib.GetMaxColorTableEntries();
		RGBQUAD* pal = new RGBQUAD[nColors];
		backupDib.GetColorTable(0, nColors, pal);
		m_dib->SetColorTable(0, nColors, pal);
		delete[] pal;
	}
	hdcRestore = m_dib->GetDC();
	hdcBackup = backupDib.GetDC();
	BitBlt(hdcRestore, 0, 0, backupDib.GetWidth(), backupDib.GetHeight(), hdcBackup, 0, 0, SRCCOPY);
	m_dib->ReleaseDC();
	backupDib.ReleaseDC();

	// 8. 显示结果
	CPerfDialog dlg;
	dlg.m_dSingleTime = timeSingle;
	dlg.m_dMultiTime = timeMulti;
	dlg.DoModal();

	UpdateAllViews(NULL);
}

void CMy11123270xxxDoc::OnGauTime9()
{
	// TODO: 在此添加命令处理程序代码
	if (!m_dib || m_dib->IsNull()) return;

	// 1. 创建备份对象
	CDib backupDib;
	if (!backupDib.Create(m_dib->GetWidth(), m_dib->GetHeight(), m_dib->GetBPP(), 0)) {
		AfxMessageBox(_T("备份位图创建失败！"));
		return;
	}

	// 2. 复制颜色表（针对8位图）
	if (m_dib->IsIndexed()) {
		int nColors = m_dib->GetMaxColorTableEntries();
		RGBQUAD* pal = new RGBQUAD[nColors];
		m_dib->GetColorTable(0, nColors, pal);
		backupDib.SetColorTable(0, nColors, pal);
		delete[] pal;
	}

	// 3. 复制像素数据
	HDC hdcSrc = m_dib->GetDC();
	HDC hdcDst = backupDib.GetDC();
	BitBlt(hdcDst, 0, 0, m_dib->GetWidth(), m_dib->GetHeight(), hdcSrc, 0, 0, SRCCOPY);
	m_dib->ReleaseDC();
	backupDib.ReleaseDC();

	LARGE_INTEGER freq, start, end;
	QueryPerformanceFrequency(&freq);

	// 4. 单线程测试
	QueryPerformanceCounter(&start);
	m_dib->GaussianSmooth(9.0f);
	QueryPerformanceCounter(&end);
	double timeSingle = (end.QuadPart - start.QuadPart) * 1000.0 / freq.QuadPart;

	// 5. 恢复原数据
	m_dib->Destroy();
	if (!m_dib->Create(backupDib.GetWidth(), backupDib.GetHeight(), backupDib.GetBPP(), 0)) {
		AfxMessageBox(_T("恢复位图失败！"));
		return;
	}
	if (backupDib.IsIndexed()) {
		int nColors = backupDib.GetMaxColorTableEntries();
		RGBQUAD* pal = new RGBQUAD[nColors];
		backupDib.GetColorTable(0, nColors, pal);
		m_dib->SetColorTable(0, nColors, pal);
		delete[] pal;
	}
	HDC hdcRestore = m_dib->GetDC();
	HDC hdcBackup = backupDib.GetDC();
	BitBlt(hdcRestore, 0, 0, backupDib.GetWidth(), backupDib.GetHeight(), hdcBackup, 0, 0, SRCCOPY);
	m_dib->ReleaseDC();
	backupDib.ReleaseDC();

	// 6. 多线程测试
	QueryPerformanceCounter(&start);
	m_dib->GaussianBlur_MultiThread(9.0f);
	QueryPerformanceCounter(&end);
	double timeMulti = (end.QuadPart - start.QuadPart) * 1000.0 / freq.QuadPart;

	// 7. 最终恢复原数据
	m_dib->Destroy();
	if (!m_dib->Create(backupDib.GetWidth(), backupDib.GetHeight(), backupDib.GetBPP(), 0)) {
		AfxMessageBox(_T("恢复位图失败！"));
		return;
	}
	if (backupDib.IsIndexed()) {
		int nColors = backupDib.GetMaxColorTableEntries();
		RGBQUAD* pal = new RGBQUAD[nColors];
		backupDib.GetColorTable(0, nColors, pal);
		m_dib->SetColorTable(0, nColors, pal);
		delete[] pal;
	}
	hdcRestore = m_dib->GetDC();
	hdcBackup = backupDib.GetDC();
	BitBlt(hdcRestore, 0, 0, backupDib.GetWidth(), backupDib.GetHeight(), hdcBackup, 0, 0, SRCCOPY);
	m_dib->ReleaseDC();
	backupDib.ReleaseDC();

	// 8. 显示结果
	CPerfDialog dlg;
	dlg.m_dSingleTime = timeSingle;
	dlg.m_dMultiTime = timeMulti;
	dlg.DoModal();

	UpdateAllViews(NULL);
}

void CMy11123270xxxDoc::OnGauTime13()
{
	// TODO: 在此添加命令处理程序代码
	if (!m_dib || m_dib->IsNull()) return;

	// 1. 创建备份对象
	CDib backupDib;
	if (!backupDib.Create(m_dib->GetWidth(), m_dib->GetHeight(), m_dib->GetBPP(), 0)) {
		AfxMessageBox(_T("备份位图创建失败！"));
		return;
	}

	// 2. 复制颜色表（针对8位图）
	if (m_dib->IsIndexed()) {
		int nColors = m_dib->GetMaxColorTableEntries();
		RGBQUAD* pal = new RGBQUAD[nColors];
		m_dib->GetColorTable(0, nColors, pal);
		backupDib.SetColorTable(0, nColors, pal);
		delete[] pal;
	}

	// 3. 复制像素数据
	HDC hdcSrc = m_dib->GetDC();
	HDC hdcDst = backupDib.GetDC();
	BitBlt(hdcDst, 0, 0, m_dib->GetWidth(), m_dib->GetHeight(), hdcSrc, 0, 0, SRCCOPY);
	m_dib->ReleaseDC();
	backupDib.ReleaseDC();

	LARGE_INTEGER freq, start, end;
	QueryPerformanceFrequency(&freq);

	// 4. 单线程测试
	QueryPerformanceCounter(&start);
	m_dib->GaussianSmooth(13.0f);
	QueryPerformanceCounter(&end);
	double timeSingle = (end.QuadPart - start.QuadPart) * 1000.0 / freq.QuadPart;

	// 5. 恢复原数据
	m_dib->Destroy();
	if (!m_dib->Create(backupDib.GetWidth(), backupDib.GetHeight(), backupDib.GetBPP(), 0)) {
		AfxMessageBox(_T("恢复位图失败！"));
		return;
	}
	if (backupDib.IsIndexed()) {
		int nColors = backupDib.GetMaxColorTableEntries();
		RGBQUAD* pal = new RGBQUAD[nColors];
		backupDib.GetColorTable(0, nColors, pal);
		m_dib->SetColorTable(0, nColors, pal);
		delete[] pal;
	}
	HDC hdcRestore = m_dib->GetDC();
	HDC hdcBackup = backupDib.GetDC();
	BitBlt(hdcRestore, 0, 0, backupDib.GetWidth(), backupDib.GetHeight(), hdcBackup, 0, 0, SRCCOPY);
	m_dib->ReleaseDC();
	backupDib.ReleaseDC();

	// 6. 多线程测试
	QueryPerformanceCounter(&start);
	m_dib->GaussianBlur_MultiThread(13.0f);
	QueryPerformanceCounter(&end);
	double timeMulti = (end.QuadPart - start.QuadPart) * 1000.0 / freq.QuadPart;

	// 7. 最终恢复原数据
	m_dib->Destroy();
	if (!m_dib->Create(backupDib.GetWidth(), backupDib.GetHeight(), backupDib.GetBPP(), 0)) {
		AfxMessageBox(_T("恢复位图失败！"));
		return;
	}
	if (backupDib.IsIndexed()) {
		int nColors = backupDib.GetMaxColorTableEntries();
		RGBQUAD* pal = new RGBQUAD[nColors];
		backupDib.GetColorTable(0, nColors, pal);
		m_dib->SetColorTable(0, nColors, pal);
		delete[] pal;
	}
	hdcRestore = m_dib->GetDC();
	hdcBackup = backupDib.GetDC();
	BitBlt(hdcRestore, 0, 0, backupDib.GetWidth(), backupDib.GetHeight(), hdcBackup, 0, 0, SRCCOPY);
	m_dib->ReleaseDC();
	backupDib.ReleaseDC();

	// 8. 显示结果
	CPerfDialog dlg;
	dlg.m_dSingleTime = timeSingle;
	dlg.m_dMultiTime = timeMulti;
	dlg.DoModal();

	UpdateAllViews(NULL);
}

void CMy11123270xxxDoc::OnFft2d()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->FFT2D();
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnCentrewhiteblock()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->GenerateCenterWhiteBlock(256, 256, 8);
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnIdeaLow()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->IdealLowPassFilter(30);
		UpdateAllViews(NULL);
	}
}


void CMy11123270xxxDoc::OnRotate()
{
	// TODO: 在此添加命令处理程序代码
    if (m_dib != nullptr) {
        m_dib->GeometricTransform("rotate", 45.0f);
        UpdateAllViews(NULL);
    }
}

void CMy11123270xxxDoc::OnScale2()
{
	// TODO: 在此添加命令处理程序代码
    if (m_dib != nullptr) {
        m_dib->GeometricTransform("scale", 2.0f);
        UpdateAllViews(NULL);
    }
}

void CMy11123270xxxDoc::OnScale5()
{
	// TODO: 在此添加命令处理程序代码
    if (m_dib != nullptr) {
        m_dib->GeometricTransform("scale", 0.5f);
        UpdateAllViews(NULL);
    }
}

void CMy11123270xxxDoc::OnIdeaHigh()
{
	// TODO: 在此添加命令处理程序代码
    if (m_dib != nullptr) {
        m_dib->IdealHighPassFilter(30);
        UpdateAllViews(NULL);
    }
}

void CMy11123270xxxDoc::OnGaussianFilterLow()
{
	// TODO: 在此添加命令处理程序代码
    if (m_dib != nullptr) {
        m_dib->GaussianLowPassFilter(30);
        UpdateAllViews(NULL);
    }
}

void CMy11123270xxxDoc::OnGaussianFilterHigh()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->GaussianHighPassFilter(30);
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnButterworthLow()
{
	// TODO: 在此添加命令处理程序代码
    if (m_dib != nullptr) {
        m_dib->ButterworthLowPassFilter(50,3);
        UpdateAllViews(NULL);
    }
}

void CMy11123270xxxDoc::OnButterworthHigh()
{
	// TODO: 在此添加命令处理程序代码
    if (m_dib != nullptr) {
        m_dib->ButterworthHighPassFilter(50,3);
        UpdateAllViews(NULL);
    }
}


void CMy11123270xxxDoc::OnSobelDomain()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->SobelFrequencyDomain();
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnLaplaceDomain()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->LaplaceFrequencyDomain();
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnSultandpepperNoise()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->AddSaltAndPepperNoise(0.05);
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnNoiseTest()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->GenerateNoiseModelTestImage(512, 512, 8);
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnMedianFilter()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->MedianFilter(15);
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnDegrade()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->DegradeImage();
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnWienerFilter()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->WienerFilter(0.01);
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnAdaptiveFilterGaussian()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->AdaptiveGaussianFilter(25.0,21,7);
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnMotion()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->MotionBlur(20, 45);
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnPeriodicNoise()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->AddPeriodicNoise(50, 0.2, 45);
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnNotchFilter()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib == nullptr || m_dib->IsNull()) return;

	CNotchFilterDialog dlg(AfxGetMainWnd(), m_dib);
	if (dlg.DoModal() == IDOK) {
		m_dib->ApplyNotchFilter(); // 应用滤波
		UpdateAllViews(NULL);      // 刷新视图
	}
}

void CMy11123270xxxDoc::OnConstrainedLeastSquaresFilter()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->ConstrainedLeastSquaresFilter(0.01, 20, 45);
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnInverseAtmo()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->InverseFilterAtmo(85,10);
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnInverseFilterMotion()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->InverseFilterMotion(20, 45);
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnGaussianNoise5()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->AddGaussianNoise(0.0, 5.0);
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnGaussianNoise10()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->AddGaussianNoise(0.0, 10.0);
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnGaussianNoise15()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->AddGaussianNoise(0.0, 15.0);
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnRgbTest()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->GenerateRGBOverlapImage(512, 512);
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnRgbToHsl()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->ConvertRGBToHSL();
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnHslH()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->ConvertRGBToHSL();
		m_dib->ShowChannel('H');
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnHslS()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->ConvertRGBToHSL();
		m_dib->ShowChannel('S');
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnHslL()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->ConvertRGBToHSL();
		m_dib->ShowChannel('I');
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnHslToRgb()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->ConvertHSLToRGB();
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnColorHisEqual()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->HistogramEqualizationForColorImage();
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnColorAtom()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->DegradeImageForRGB();
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnColorGaussian()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->AddGaussianNoise(0.0, 15.0);
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnColorWiener()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->WienerFilterForRGB(0.01);
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnBinarization()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->BinarizeByIntensity();
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnComplement()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->ComplementBinaryImage();
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnErode()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->Erode();
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnDilate()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->Dilate();
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnFillHole()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->FillHole();
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnCounter()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->ExtractContours();
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnOutline()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr) {
		m_dib->Outline();
		UpdateAllViews(NULL);
	}
}

void CMy11123270xxxDoc::OnOpencvBina()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr && m_opencvprocess != nullptr) {
		// 执行OpenCV二值化
		m_opencvprocess->BinarizeByIntensity();

		// 将Mat数据写回CDib
		m_opencvprocess->Mat2Dib(*m_dib);  // 关键步骤：更新m_dib数据

		// 刷新视图
		UpdateAllViews(NULL);
	}
	else {
		AfxMessageBox(_T("图像或OpenCV处理器未初始化！"));
	}
}

void CMy11123270xxxDoc::OnOpencvErode()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr && m_opencvprocess != nullptr) {
		// 执行OpenCV腐蚀操作
		m_opencvprocess->Erode();
		// 将Mat数据写回CDib
		m_opencvprocess->Mat2Dib(*m_dib);  // 关键步骤：更新m_dib数据
		// 刷新视图
		UpdateAllViews(NULL);
	}
	else {
		AfxMessageBox(_T("图像或OpenCV处理器未初始化！"));
	}
}

void CMy11123270xxxDoc::OnOpencvComplement()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr && m_opencvprocess != nullptr) {
		// 执行OpenCV二值图像补充操作
		m_opencvprocess->ComplementBinaryImage();
		// 将Mat数据写回CDib
		m_opencvprocess->Mat2Dib(*m_dib);  // 关键步骤：更新m_dib数据
		// 刷新视图
		UpdateAllViews(NULL);
	}
	else {
		AfxMessageBox(_T("图像或OpenCV处理器未初始化！"));
	}
}

void CMy11123270xxxDoc::OnOpencvDilate()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr && m_opencvprocess != nullptr) {
		// 执行OpenCV膨胀操作
		m_opencvprocess->Dilate();
		// 将Mat数据写回CDib
		m_opencvprocess->Mat2Dib(*m_dib);  // 关键步骤：更新m_dib数据
		// 刷新视图
		UpdateAllViews(NULL);
	}
	else {
		AfxMessageBox(_T("图像或OpenCV处理器未初始化！"));
	}
}

void CMy11123270xxxDoc::OnOpencvFillHole()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr && m_opencvprocess != nullptr) {
		// 执行OpenCV填充孔操作
		m_opencvprocess->FillHole();
		// 将Mat数据写回CDib
		m_opencvprocess->Mat2Dib(*m_dib);  // 关键步骤：更新m_dib数据
		// 刷新视图
		UpdateAllViews(NULL);
	}
	else {
		AfxMessageBox(_T("图像或OpenCV处理器未初始化！"));
	}
}

void CMy11123270xxxDoc::OnOpencvCounters()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr && m_opencvprocess != nullptr) {
		// 执行OpenCV轮廓提取操作
		m_opencvprocess->ExtractContours();
		// 将Mat数据写回CDib
		m_opencvprocess->Mat2Dib(*m_dib);  // 关键步骤：更新m_dib数据
		// 刷新视图
		UpdateAllViews(NULL);
	}
	else {
		AfxMessageBox(_T("图像或OpenCV处理器未初始化！"));
	}
}

void CMy11123270xxxDoc::OnOpencvOutline()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr && m_opencvprocess != nullptr) {
		// 执行OpenCV轮廓提取操作
		m_opencvprocess->Outline();
		// 将Mat数据写回CDib
		m_opencvprocess->Mat2Dib(*m_dib);  // 关键步骤：更新m_dib数据
		// 刷新视图
		UpdateAllViews(NULL);
	}
	else {
		AfxMessageBox(_T("图像或OpenCV处理器未初始化！"));
	}
}

void CMy11123270xxxDoc::OnCannyStep1()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr && m_opencvprocess != nullptr) {
		// 执行OpenCV轮廓提取操作
		m_opencvprocess->CannyStep1();
		// 将Mat数据写回CDib
		m_opencvprocess->Mat2Dib(*m_dib);  // 关键步骤：更新m_dib数据
		// 刷新视图
		UpdateAllViews(NULL);
	}
	else {
		AfxMessageBox(_T("图像或OpenCV处理器未初始化！"));
	}
}

void CMy11123270xxxDoc::OnCannyStep2()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr && m_opencvprocess != nullptr) {
		// 执行OpenCV轮廓提取操作
		m_opencvprocess->CannyStep2();
		// 将Mat数据写回CDib
		m_opencvprocess->Mat2Dib(*m_dib);  // 关键步骤：更新m_dib数据
		// 刷新视图
		UpdateAllViews(NULL);
	}
	else {
		AfxMessageBox(_T("图像或OpenCV处理器未初始化！"));
	}
}

void CMy11123270xxxDoc::OnCannyStep3()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr && m_opencvprocess != nullptr) {
		// 执行OpenCV轮廓提取操作
		m_opencvprocess->CannyStep3();
		// 将Mat数据写回CDib
		m_opencvprocess->Mat2Dib(*m_dib);  // 关键步骤：更新m_dib数据
		// 刷新视图
		UpdateAllViews(NULL);
	}
	else {
		AfxMessageBox(_T("图像或OpenCV处理器未初始化！"));
	}
}

void CMy11123270xxxDoc::OnCannyStep4()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr && m_opencvprocess != nullptr) {
		// 执行OpenCV轮廓提取操作
		m_opencvprocess->CannyStep4();
		// 将Mat数据写回CDib
		m_opencvprocess->Mat2Dib(*m_dib);  // 关键步骤：更新m_dib数据
		// 刷新视图
		UpdateAllViews(NULL);
	}
	else {
		AfxMessageBox(_T("图像或OpenCV处理器未初始化！"));
	}
}

void CMy11123270xxxDoc::OnWater()
{
	// TODO: 在此添加命令处理程序代码
	if (m_dib != nullptr && m_opencvprocess != nullptr) {
		// 先生成两个结果
		m_opencvprocess->WatershedStep1_ShowMarkers();
		const cv::Mat& result = m_opencvprocess->cvimg.clone(); // 克隆，防止后续覆盖
		m_opencvprocess->WatershedStep3_ShowFinalResult();
		const cv::Mat& edgeResult = m_opencvprocess->cvimg.clone();

		// 创建两个对话框对象
		CWatershedMarkers* pDlgMarkers = new CWatershedMarkers;
		pDlgMarkers->SetImage(result);
		CWatershedEdge* pDlgEdge = new CWatershedEdge;
		pDlgEdge->SetImage(edgeResult);

		// 设置为无模式对话框
		pDlgMarkers->Create(IDD_WATER_MARKERS, AfxGetMainWnd());
		pDlgMarkers->ShowWindow(SW_SHOW);
		pDlgEdge->Create(IDD_WATERSHED_EDGE, AfxGetMainWnd());
		pDlgEdge->ShowWindow(SW_SHOW);

		m_opencvprocess->WatershedStep2_ShowFloodEdges();
		m_opencvprocess->Mat2Dib(*m_dib);
		UpdateAllViews(NULL);

	}
	else {
		AfxMessageBox(_T("图像或OpenCV处理器未初始化！"));
	}
}
