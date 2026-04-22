
// 11123270xxxDoc.h: CMy11123270xxxDoc 类的接口
//


#pragma once
#include "Dib.h"
#include "COpenCVProcess.h"


class CMy11123270xxxDoc : public CDocument
{
protected: // 仅从序列化创建
	CMy11123270xxxDoc() noexcept;
	DECLARE_DYNCREATE(CMy11123270xxxDoc)

// 特性
public:
	CDib *m_dib;
	BOOL m_bCenterImage; // 控制居中标志
	CPoint m_imagePosition; // 存储绘制位置
	COpenCVProcess* m_opencvprocess; // 添加此成员变量声明

// 操作
public:

// 重写
public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
#ifdef SHARED_HANDLERS
	virtual void InitializeSearchContent();
	virtual void OnDrawThumbnail(CDC& dc, LPRECT lprcBounds);
#endif // SHARED_HANDLERS

// 实现
public:
	virtual ~CMy11123270xxxDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// 生成的消息映射函数
protected:
	DECLARE_MESSAGE_MAP()

#ifdef SHARED_HANDLERS
	// 用于为搜索处理程序设置搜索内容的 Helper 函数
	void SetSearchContent(const CString& value);
#endif // SHARED_HANDLERS
public:
	virtual BOOL OnOpenDocument(LPCTSTR lpszPathName);
	afx_msg void OnInvert();
	afx_msg void OnRed();
	afx_msg void OnGreen();
	afx_msg void OnBlue();
	afx_msg void OnRestore();
	afx_msg void OnLineartransform();
	afx_msg void OnRestorelineartransform();
	afx_msg void OnBitplane0();
	afx_msg void OnBitplane1();
	afx_msg void OnBitplane2();
	afx_msg void OnBitplane3();
	afx_msg void OnBitplane4();
	afx_msg void OnBitplane5();
	afx_msg void OnBitplane6();
	afx_msg void OnBitplane7();
	afx_msg void OnRestoreBitPlanes();
	afx_msg void OnHistograme();
	afx_msg void OnHistoEqual();
	afx_msg void OnRestoreall();
	afx_msg void OnSmooth();
	afx_msg void OnLaplaceTransform();
	afx_msg void OnLaplaceEnhance();
	afx_msg void OnGaussian1();
	afx_msg void OnGausaian5();
	afx_msg void OnGaussian9();
	afx_msg void OnGaussian13();
	afx_msg void OnGaussianMul1();
	afx_msg void OnGaussianMul5();
	afx_msg void OnGaussianMul9();
	afx_msg void OnGaussianMul13();


	afx_msg void OnGradientMag();
	afx_msg void OnGradientDir();
	afx_msg void OnClahe();
	afx_msg void OnGauTime1();
	afx_msg void OnGauTime5();
	afx_msg void OnGauTime9();
	afx_msg void OnGauTime13();
	afx_msg void OnFft2d();
	afx_msg void OnWhiteBlock();
	afx_msg void OnIdeaLow();
	afx_msg void OnCentrewhiteblock();
	afx_msg void OnRotate();
	afx_msg void OnScale2();
	afx_msg void OnScale5();
	afx_msg void OnIdeaHigh();
	afx_msg void OnGaussianFilterLow();
	afx_msg void OnGaussianFilterHigh();
	afx_msg void OnButterworthLow();
	afx_msg void OnButterworthHigh();
	afx_msg void OnSobelDomain();
	afx_msg void OnLaplaceDomain();
	afx_msg void OnSultandpepperNoise();
	afx_msg void OnNoiseTest();
	afx_msg void OnMedianFilter();
	afx_msg void OnDegrade();
	afx_msg void OnWienerFilter();
	afx_msg void OnAdaptiveFilterGaussian();
	afx_msg void OnMotion();
	afx_msg void OnPeriodicNoise();
	afx_msg void OnNotchFilter();
	afx_msg void OnConstrainedLeastSquaresFilter();
	afx_msg void OnInverseAtmo();
	afx_msg void OnInverseFilterMotion();
	afx_msg void OnGaussianNoise5();
	afx_msg void OnGaussianNoise10();
	afx_msg void OnGaussianNoise15();
	afx_msg void OnRgbTest();
	afx_msg void OnRgbToHsl();
	afx_msg void OnHslH();
	afx_msg void OnHslS();
	afx_msg void OnHslL();
	afx_msg void OnHslToRgb();
	afx_msg void OnColorHisEqual();
	afx_msg void OnColorAtom();
	afx_msg void OnColorGaussian();
	afx_msg void OnColorWiener();
	afx_msg void OnBinarization();
	afx_msg void OnComplement();
	afx_msg void OnErode();
	afx_msg void OnDilate();
	afx_msg void OnFillHole();
	afx_msg void OnCounter();
	afx_msg void OnOutline();
	afx_msg void OnOpencvBina();
	afx_msg void OnOpencvErode();
	afx_msg void OnOpencvComplement();
	afx_msg void OnOpencvDilate();
	afx_msg void OnOpencvFillHole();
	afx_msg void OnOpencvCounters();
	afx_msg void OnOpencvOutline();
	afx_msg void OnCannyStep1();
	afx_msg void OnCannyStep2();
	afx_msg void OnCannyStep3();
	afx_msg void OnCannyStep4();
	afx_msg void OnWater();
};
