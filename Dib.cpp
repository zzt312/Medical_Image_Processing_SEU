#include "pch.h"
#include "Dib.h"
#include <thread>
#include <vector>
#include <chrono>
#include <cmath>
#include <mutex>
#include <algorithm>
#include <iostream>
#include <unordered_map>

CDib::CDib(void) :m_pDibBits(NULL), m_pGrayValueCount(NULL), 
m_pOriginalPalette(NULL), m_pOriginalBits(NULL),
m_pOriginalLinearBits(NULL),m_pOriginalMulti(NULL),
m_tempBufferMulti(NULL), m_pFrequencyData(NULL)
{
	// initialized variables
	m_nBitCount = 0;
	m_nWidth = 0;
	m_nHeight = 0;
	m_nWidthBytes = 0;

}


CDib::CDib(CDib& Dib) :m_pDibBits(NULL), m_pGrayValueCount(NULL), 
m_pOriginalPalette(NULL), m_pOriginalBits(NULL),
m_pOriginalLinearBits(NULL), m_pOriginalMulti(NULL),
m_tempBufferMulti(NULL), m_pFrequencyData(NULL)
{
	// initialized variables
	m_nBitCount = 0;
	m_nWidth = 0;
	m_nHeight = 0;
	m_nWidthBytes = 0;

	if(&Dib == NULL)
	{
		return;
	}
	if(!IsNull())
	{
		Destroy();
	}
	Create(Dib.GetWidth(),Dib.GetHeight(),Dib.GetBPP(),0);
	m_nWidth = Dib.m_nWidth;
	m_nHeight = Dib.m_nHeight;
	if(IsIndexed())
	{
		int nColors=Dib.GetMaxColorTableEntries();
		if(nColors > 0)
		{
			RGBQUAD* pal = new RGBQUAD[nColors];
			Dib.GetColorTable(0, nColors, pal);
			SetColorTable(0, nColors, pal);
			delete[] pal;
		} 
	}
	if (m_pOriginalLinearBits != NULL)
	{
		delete[] m_pOriginalLinearBits;
		m_pOriginalLinearBits = NULL;
	}

	m_nWidthBytes =abs(GetPitch()) ;
	m_nBitCount = GetBPP();
	m_pDibBits = (unsigned char*)GetBits()+(m_nHeight-1)*GetPitch();
	memcpy(m_pDibBits,Dib.m_pDibBits,m_nHeight*m_nWidthBytes);

}

CDib::~CDib(void)
{
	m_pDibBits = NULL;
	if (m_pGrayValueCount != NULL)
	{
		delete []m_pGrayValueCount;
		m_pGrayValueCount = NULL;
	}
	if (m_pOriginalPalette != NULL)
	{
		delete[] m_pOriginalPalette;
		m_pOriginalPalette = NULL;
	}
	if (m_pOriginalBits != NULL)
	{
		delete[] m_pOriginalBits;
		m_pOriginalBits = NULL;
	}
	if (m_pOriginalLinearBits != NULL)
	{
		delete[] m_pOriginalLinearBits;
		m_pOriginalLinearBits = NULL;
	}

	if (m_pOriginalMulti) free(m_pOriginalMulti);
	if (m_tempBufferMulti) free(m_tempBufferMulti);

	if (!IsNull()) Destroy(); // 确保 CImage 资源被释放
	if (m_pOriginalBits) {
		delete[] m_pOriginalBits;
		m_pOriginalBits = nullptr;
	}
}

void CDib::LoadFile( LPCTSTR lpszPathName )
{
	Load(lpszPathName);
	m_nWidth = GetWidth();
	m_nHeight = GetHeight();
	m_nWidthBytes =abs(GetPitch()) ;
	m_nBitCount = GetBPP();
	BYTE* pBits = static_cast<BYTE*>(GetBits());

	if (pBits) {
		m_pDibBits = pBits + (m_nHeight - 1) * GetPitch();
	}
	else {
		// 处理错误：无法获取图像数据
		m_pDibBits = nullptr;
	}
}

inline int clamp(int value, int low, int high)
{
	if (value < low)return low;
	if (value > high)return high;
	return value;
}


void CDib::Invert()
{
	if (m_pOriginalBits == NULL)
	{
		m_pOriginalBits = new unsigned char[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}
	for (int i = 0; i < m_nHeight; i++)
	{
		for (int j = 0; j < m_nWidthBytes; j++)
		{
			*(m_pDibBits + i*m_nWidthBytes + j) = 255 - *(m_pDibBits + i*m_nWidthBytes + j);
		}
	}
}

long* CDib::GrayValueCount()
{
	long nColors = GetMaxColorTableEntries();
	if (nColors == 0)
	{
		return NULL;
	}
	long *pGrayValueCount = new long[nColors];
	memset(pGrayValueCount,0,nColors*sizeof(long));
	for (int i=0;i<m_nHeight;i++)
	{
		for (int j=0;j<m_nWidth;j++)
		{
			pGrayValueCount[*(m_pDibBits + i*m_nWidthBytes +j)]++;
		}
	}
	return pGrayValueCount;
}

void CDib::ConvertToColor(const std::string& color) {
	if (m_nBitCount == 8){
		int nColors = GetMaxColorTableEntries();
		if (nColors > 0)
		{
			if (m_pOriginalPalette == NULL) {
				m_pOriginalPalette = new RGBQUAD[nColors];
				GetColorTable(0, nColors, m_pOriginalPalette);
			}
			
			RGBQUAD* pal = new RGBQUAD[nColors];
			GetColorTable(0, nColors, pal);
			for (int i = 0; i < nColors; i++)
			{
				if (color == "red") {
					pal[i].rgbBlue = 0;
					pal[i].rgbGreen = 0;
				}
				else if (color == "green") {
					pal[i].rgbBlue = 0;
					pal[i].rgbRed = 0;
				}
				else if (color == "blue") {
					pal[i].rgbRed = 0;
					pal[i].rgbGreen = 0;
				}
			}
			SetColorTable(0, nColors, pal);
			delete[] pal;
			return;
		}
	}
	else if (m_nBitCount == 24) {
		if (m_pOriginalBits == NULL)
	{
		m_pOriginalBits = new unsigned char[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}
		for (int i = 0; i < m_nHeight; i++)
		{
			for (int j = 0; j < m_nWidth; j++)
			{
				unsigned char* pixel = m_pDibBits + i * m_nWidthBytes + j * 3;
				if (color == "red")
				{
					pixel[0] = 0; // Green
					pixel[1] = 0; // Blue
				}
				else if (color == "green")
				{
					pixel[0] = 0; // Blue
					pixel[2] = 0; // Red
				}
				else if (color == "blue")
				{
					pixel[1] = 0; // Green
					pixel[2] = 0; // Red
				}
			}
		}
	}
}

void CDib::RestoreColor()
{
	if (m_nBitCount == 8 && m_pOriginalPalette != NULL) // Indexed color image
	{
		int nColors = GetMaxColorTableEntries();
		SetColorTable(0, nColors, m_pOriginalPalette);
	}
	else if (m_nBitCount == 24 && m_pOriginalBits != NULL) // True color image
	{
		memcpy(m_pDibBits, m_pOriginalBits, m_nHeight * m_nWidthBytes);
	}
}

CString CDib::GetImageInfo() const
{
	CString info;
	info.Format(_T("尺寸: %ld*%ld，位数: %d-bits"), m_nWidth, m_nHeight, m_nBitCount);
	return info;
}

void CDib::LinearTransform()
{
	if (m_pDibBits == NULL)
	{
		return;
	}

	if (m_pOriginalLinearBits == NULL)
	{
		m_pOriginalLinearBits = new unsigned char[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalLinearBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}
	if (m_pOriginalBits == NULL)
	{
		m_pOriginalBits = new unsigned char[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}
	memcpy(m_pDibBits, m_pOriginalBits, m_nHeight * m_nWidthBytes);
    for (int i = 0; i < m_nHeight; i++)
    {
        for (int j = 0; j < m_nWidthBytes; j++)
        {
            unsigned char& pixel = *(m_pDibBits + i * m_nWidthBytes + j);
            if (pixel < 100)
            {
                pixel = 0;
            }
            else if (pixel >= 100 && pixel <= 150)
            {
                pixel = static_cast<unsigned char>(100 + (pixel - 100) * (100.0 / 50.0));
            }
            else if (pixel > 150 && pixel <= 200)
            {
                pixel = static_cast<unsigned char>(200 + (pixel - 150) * (25.0 / 50.0));
            }
            else
            {
                pixel = 225;
            }
        }
    }
}


void CDib::RestoreLinearTransform()
{
    if (m_pOriginalLinearBits != NULL)
    {
        memcpy(m_pDibBits, m_pOriginalLinearBits, m_nHeight * m_nWidthBytes);
    }
}

// 位平面分解（支持8位灰度和24位彩色图像）
void CDib::BitPlaneSlicing(int plane) {
	if (m_nBitCount != 8 && m_nBitCount != 24) return;

	// 确保存在原始备份（仅在首次调用时备份）
	if (m_pOriginalBitPlane == nullptr) {
		m_pOriginalBitPlane = new unsigned char[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBitPlane, m_pDibBits, m_nHeight * m_nWidthBytes);
	}
	if (m_pOriginalBits == NULL)
	{
		m_pOriginalBits = new unsigned char[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}
	// 关键步骤：每次切换前恢复原始数据
	 // 仅在需要时恢复（例如切换不同位平面时）
	static int last_plane = -1;
	if (last_plane != plane) {
		memcpy(m_pDibBits, m_pOriginalBitPlane, m_nHeight * m_nWidthBytes);
		last_plane = plane;
	}

	// 应用新的位平面掩码
	const unsigned char mask = 1 << plane;

	// 处理8位灰度图像
	if (m_nBitCount == 8) {
		for (int i = 0; i < m_nHeight; i++) {
			for (int j = 0; j < m_nWidth; j++) {
				unsigned char& pixel = *(m_pDibBits + i * m_nWidthBytes + j);
				pixel = (pixel & mask) ? 255 : 0;  // 二值化显示
			}
		}
	}
	// 处理24位彩色图像（每个通道独立处理）
	else if (m_nBitCount == 24) {
		for (int i = 0; i < m_nHeight; i++) {
			for (int j = 0; j < m_nWidth; j++) {
				unsigned char* pixel = m_pDibBits + i * m_nWidthBytes + j * 3;
				for (int ch = 0; ch < 3; ch++) {
					pixel[ch] = (pixel[ch] & mask) ? 255 : 0;
				}
			}
		}
	}
}

// 恢复原始位数据
void CDib::RestoreBitPlanes() {
	if (m_pOriginalBitPlane != nullptr) {
		// 恢复原始数据并释放备份
		memcpy(m_pDibBits, m_pOriginalBitPlane, m_nHeight * m_nWidthBytes);
		delete[] m_pOriginalBitPlane;
		m_pOriginalBitPlane = nullptr;  // 置空指针，避免野指针
	}
}

long** CDib::GetColorHistograms() {
	long** hists = new long* [3];
	for (int ch = 0; ch < 3; ch++) {
		hists[ch] = new long[256] {0};
	}

	if (m_nBitCount == 24) {
		for (int i = 0; i < m_nHeight; i++) {
			BYTE* pLine = m_pDibBits + i * m_nWidthBytes;
			for (int j = 0; j < m_nWidth; j++) {
				hists[0][pLine[j * 3]]++;   // Blue
				hists[1][pLine[j * 3 + 1]]++; // Green
				hists[2][pLine[j * 3 + 2]]++; // Red
			}
		}
	}
	return hists;
}

void CDib::HistogramEqualization()
{
	if (!m_pDibBits || m_nWidth <= 0 || m_nHeight <= 0) return;

	// 备份原始数据（确保内存有效）
	if (m_pOriginalBits == nullptr) {
		m_pOriginalBits = new BYTE[m_nHeight * m_nWidthBytes];
		if (m_pOriginalBits) {
			memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
		}
	}
	if (!m_pOriginalBits) return;

	if (m_nBitCount == 8) {
		// 原有灰度处理保持不变
		long* pHist = GrayValueCount();
		if (!pHist) return;

		long nPixels = m_nWidth * m_nHeight;
		long nAccum = 0;
		BYTE map[256];

		for (int i = 0; i < 256; i++) {
			nAccum += pHist[i];
			map[i] = (BYTE)((nAccum * 255.0) / nPixels + 0.5);
		}

		BYTE* pData = m_pDibBits;
		for (DWORD i = 0; i < m_nHeight * m_nWidthBytes; i++) {
			if (i < m_nHeight * m_nWidthBytes) { // 边界检查
				pData[i] = map[pData[i]];
			}
		}

		delete[] pHist;
	}
	else if (m_nBitCount == 24) {
		// 处理每个颜色通道（BGR顺序）
		for (int ch = 0; ch < 3; ch++) {
			// 统计原始数据直方图（带边界检查）
			long hist[256] = { 0 };
			for (int i = 0; i < m_nHeight; i++) {
				if (i >= m_nHeight) break; // 行边界检查
				BYTE* pLine = m_pOriginalBits + i * m_nWidthBytes;
				for (int j = 0; j < m_nWidth; j++) {
					if (j >= m_nWidth) break; // 列边界检查
					int offset = j * 3 + ch;
					if (offset < m_nWidthBytes) { // 内存边界检查
						hist[pLine[offset]]++;
					}
				}
			}

			// 计算累积分布（带防零除保护）
			long cumul[256] = { 0 };
			cumul[0] = hist[0];
			for (int i = 1; i < 256; i++) {
				cumul[i] = cumul[i - 1] + hist[i];
			}

			// 找最小非零累积值
			long minCumul = 0;
			for (int i = 0; i < 256; i++) {
				if (cumul[i] > 0) {
					minCumul = cumul[i];
					break;
				}
			}

			// 创建映射表（带分母有效性验证）
			BYTE map[256] = { 0 };
			if (cumul[255] > minCumul) {
				const double scale = 255.0 / (cumul[255] - minCumul);
				for (int i = 0; i < 256; i++) {
					if (cumul[i] > 0) {
						map[i] = (BYTE)clamp((cumul[i] - minCumul) * scale, 0.0, 255.0);
					}
				}
			}

			// 应用映射（带双重边界检查）
			for (int i = 0; i < m_nHeight; i++) {
				if (i >= m_nHeight) break;
				BYTE* pLine = m_pDibBits + i * m_nWidthBytes;
				for (int j = 0; j < m_nWidth; j++) {
					if (j >= m_nWidth) break;
					int offset = j * 3 + ch;
					if (offset < m_nWidthBytes) { // 内存边界检查
						pLine[offset] = map[pLine[offset]];
					}
				}
			}
		}
	}
}

void CDib::RestoreAll()
{
	if (m_pOriginalBits == NULL)
	{
		m_pOriginalBits = new unsigned char[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}
	memcpy(m_pDibBits, m_pOriginalBits, m_nHeight * m_nWidthBytes);
	if (m_pFrequencyData) {
		delete[] m_pFrequencyData;
		m_pFrequencyData = nullptr;
	}
}

void CDib::Smoothing()
{
	if (m_pOriginalBits == NULL)
	{
		m_pOriginalBits = new unsigned char[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}
	for (int i = 1; i < m_nHeight - 1; i++)
	{
		for (int j = 1; j < m_nWidth - 1; j++)
		{
			int sum = 0;
			for (int k = -1; k <= 1; k++)
			{
				for (int l = -1; l <= 1; l++)
				{
					sum += *(m_pDibBits + (i + k) * m_nWidthBytes + (j + l))*Smoth_Kernel[(k+1)*3+1+1];
				}
			}
			*(m_pDibBits + i * m_nWidthBytes + j) = sum / 9;
		}
	}
}

void CDib::LaplaceTransform()
{
	if (m_pOriginalBits == NULL)
	{
		m_pOriginalBits = new unsigned char[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}
	BYTE* pNewBits = new BYTE[m_nHeight * m_nWidthBytes];
	for (int i = 1; i < m_nHeight - 1; i++)
	{
		for (int j = 1; j < m_nWidth - 1; j++)
		{
			for (int c = 0; c < m_nBitCount / 8; c++) {
				int sum = 0;
				for (int k = -1; k <= 1; k++)
				{
					for (int l = -1; l <= 1; l++)
					{
						int Index = (k + 1) * 3 + (l + 1);
						sum += m_pDibBits [(i + k) * m_nWidthBytes + (j + l) *(m_nBitCount / 8) + c]* Laplace_Kernel[Index];
					}
				}
				pNewBits[i * m_nWidthBytes + j * (m_nBitCount / 8) + c] = clamp(sum,0,255);
			}
		}
		
		
	}
	memcpy(m_pDibBits, pNewBits, m_nHeight * m_nWidthBytes);
	delete[] pNewBits;
}

void CDib::LaplaceEnhance()
{
	if (m_pOriginalBits == NULL)
	{
		m_pOriginalBits = new unsigned char[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}
	BYTE* pNewBits = new BYTE[m_nHeight * m_nWidthBytes];
	for (int i = 1; i < m_nHeight - 1; i++)
	{
		for (int j = 1; j < m_nWidth - 1; j++)
		{
			for (int c = 0; c < m_nBitCount / 8; c++) {
				int sum = 0;
				for (int k = -1; k <= 1; k++)
				{
					for (int l = -1; l <= 1; l++)
					{
						int Index = (k + 1) * 3 + (l + 1);
						sum += m_pDibBits[(i + k) * m_nWidthBytes + (j + l) * (m_nBitCount / 8) + c] * Laplace_Kernel[Index];
					}
				}
				pNewBits[i * m_nWidthBytes + j * (m_nBitCount / 8) + c] = clamp(m_pDibBits[i * m_nWidthBytes + j * (m_nBitCount / 8) + c] + sum, 0, 255);
			}
		}
	}
	memcpy(m_pDibBits, pNewBits, m_nHeight * m_nWidthBytes);
	delete[] pNewBits;
}

void CDib::GaussianSmooth(float sigma)
{
	if (m_nBitCount != 8 && m_nBitCount != 24) return;

	// 备份原始数据
	if (m_pOriginalBits == nullptr) {
		m_pOriginalBits = new BYTE[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}

	// 生成高斯核
	float* kernel = nullptr;
	int kernelSize = 0;
	GenerateGaussianKernel(sigma, &kernel, &kernelSize);

	// 执行可分离卷积
	if (kernel && kernelSize > 0) {
		SeparableConvolution(kernel, kernelSize);
	}

	// 释放内核内存
	delete[] kernel;
}

void CDib::GaussianBlur_MultiThread(float sigma)
{
	if (m_nBitCount != 8 && m_nBitCount != 24) return;
	// 备份原始数据
	if (m_pOriginalBits == nullptr) {
		m_pOriginalBits = new BYTE[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}
	float* kernel = NULL;
	int kernelSize = 0;
	GenerateGaussianKernel(sigma, &kernel, &kernelSize);

	// 分配临时缓冲区
	if (m_tempBufferMulti) free(m_tempBufferMulti);
	m_tempBufferMulti = (BYTE*)calloc(m_nHeight * m_nWidthBytes, 1);

	// 执行卷积
	RunHorizontalConv(kernel, kernelSize, m_pDibBits, m_tempBufferMulti);
	RunVerticalConv(kernel, kernelSize, m_tempBufferMulti, m_pDibBits);

	free(kernel);
}

void CDib::GenerateGaussianKernel(float sigma, float** kernel, int* kernelSize)
{
	if (sigma <= 0) {
		*kernel = nullptr;
		*kernelSize = 0;
		return;
	}

	// 计算核半径和大小
	const int radius = static_cast<int>(ceil(3 * sigma)); // 3σ原则
	*kernelSize = 2 * radius + 1;
	*kernel = new float[*kernelSize]; // 动态分配数组

	// 计算高斯核值
	float sum = 0.0f;
	for (int i = -radius; i <= radius; ++i) {
		float val = exp(-(i * i) / (2 * sigma * sigma));
		(*kernel)[i + radius] = val;
		sum += val;
	}

	// 归一化
	for (int i = 0; i < *kernelSize; ++i) {
		(*kernel)[i] /= sum;
	}
}

void CDib::SeparableConvolution(const float* kernel, int kernelSize)
{
	if (!kernel || kernelSize <= 0) return;

	// 创建临时缓冲区
	BYTE* temp = new BYTE[m_nHeight * m_nWidthBytes];
	memset(temp, 0, m_nHeight * m_nWidthBytes);

	// 水平卷积
	for (int y = 0; y < m_nHeight; ++y) {
		HorizontalConvolution(kernel, kernelSize,m_pDibBits + y * m_nWidthBytes,temp + y * m_nWidthBytes);
	}

	// 垂直卷积
	for (int x = 0; x < m_nWidth; ++x) {
		VerticalConvolution(kernel, kernelSize, temp, x); // 传递列索引x
	}

	delete[] temp;
}

void CDib::HorizontalConvolution(const float* kernel, int kernelSize, BYTE* src, BYTE* dst)
{
	const int radius = (kernelSize - 1) / 2;

	for (int x = 0; x < m_nWidth; ++x) {
		float sum[3] = { 0 };

		for (int k = -radius; k <= radius; ++k) {
			int px = clamp(x + k, 0, m_nWidth - 1);

			if (m_nBitCount == 8) { // 灰度图像
				sum[0] += kernel[k + radius] * src[px];
			}
			else { // 24位彩色
				for (int c = 0; c < 3; ++c) {
					sum[c] += kernel[k + radius] * src[px * 3 + c];
				}
			}
		}

		// 写入结果
		if (m_nBitCount == 8) {
			dst[x] = static_cast<BYTE>(clamp(sum[0], 0.0f, 255.0f));
		}
		else {
			for (int c = 0; c < 3; ++c) {
				dst[x * 3 + c] = static_cast<BYTE>(clamp(sum[c], 0.0f, 255.0f));
			}
		}
	}
}

void CDib::VerticalConvolution(const float* kernel, int kernelSize, BYTE* src, int x)
{
	const int radius = (kernelSize - 1) / 2;
	const int pixelSize = (m_nBitCount == 8) ? 1 : 3;

	for (int y = 0; y < m_nHeight; ++y) {
		float sum[3] = { 0 };

		for (int k = -radius; k <= radius; ++k) {
			int py = clamp(y + k, 0, m_nHeight - 1);
			BYTE* p = src + py * m_nWidthBytes + x * pixelSize;

			if (m_nBitCount == 8) {
				sum[0] += kernel[k + radius] * p[0];
			}
			else {
				for (int c = 0; c < 3; ++c) {
					sum[c] += kernel[k + radius] * p[c];
				}
			}
		}

		// 写入结果
		BYTE* output = m_pDibBits + y * m_nWidthBytes + x * pixelSize;
		if (m_nBitCount == 8) {
			output[0] = static_cast<BYTE>(clamp(sum[0], 0.0f, 255.0f));
		}
		else {
			for (int c = 0; c < 3; ++c) {
				output[c] = static_cast<BYTE>(clamp(sum[c], 0.0f, 255.0f));
			}
		}
	}
}

// 水平卷积多线程执行
void CDib::RunHorizontalConv(float* kernel, int size, BYTE* src, BYTE* dst) {
	SYSTEM_INFO sysInfo;
	GetSystemInfo(&sysInfo);
	const int threadNum = sysInfo.dwNumberOfProcessors;

	HANDLE* threads = (HANDLE*)malloc(threadNum * sizeof(HANDLE));
	ThreadParam* params = (ThreadParam*)malloc(threadNum * sizeof(ThreadParam));

	const int rowsPerThread = m_nHeight / threadNum;
	int remainder = m_nHeight % threadNum;

	for (int i = 0; i < threadNum; ++i) {
		params[i].pThis = this;
		params[i].kernel = kernel;
		params[i].kernelSize = size;
		params[i].src = src;
		params[i].dst = dst;
		params[i].start = i * rowsPerThread;
		params[i].end = params[i].start + rowsPerThread;

		if (i == threadNum - 1 && remainder > 0) {
			params[i].end += remainder;
		}

		threads[i] = CreateThread(NULL, 0, HorizontalThreadProc, &params[i], 0, NULL);
	}

	WaitForMultipleObjects(threadNum, threads, TRUE, INFINITE);

	for (int i = 0; i < threadNum; ++i) CloseHandle(threads[i]);
	free(threads);
	free(params);
}

// 垂直卷积多线程执行
void CDib::RunVerticalConv(float* kernel, int size, BYTE* src, BYTE* dst) {
	SYSTEM_INFO sysInfo;
	GetSystemInfo(&sysInfo);
	const int threadNum = sysInfo.dwNumberOfProcessors;

	HANDLE* threads = (HANDLE*)malloc(threadNum * sizeof(HANDLE));
	ThreadParam* params = (ThreadParam*)malloc(threadNum * sizeof(ThreadParam));

	const int colsPerThread = m_nWidth / threadNum;
	int remainder = m_nWidth % threadNum;

	for (int i = 0; i < threadNum; ++i) {
		params[i].pThis = this;
		params[i].kernel = kernel;
		params[i].kernelSize = size;
		params[i].src = src;
		params[i].dst = dst;
		params[i].start = i * colsPerThread;
		params[i].end = params[i].start + colsPerThread;

		if (i == threadNum - 1 && remainder > 0) {
			params[i].end += remainder;
		}

		threads[i] = CreateThread(NULL, 0, VerticalThreadProc, &params[i], 0, NULL);
	}

	WaitForMultipleObjects(threadNum, threads, TRUE, INFINITE);

	for (int i = 0; i < threadNum; ++i) CloseHandle(threads[i]);
	free(threads);
	free(params);
}

// 水平卷积线程函数
DWORD WINAPI CDib::HorizontalThreadProc(LPVOID lpParam) {
	ThreadParam* param = (ThreadParam*)lpParam;
	CDib* pThis = param->pThis;
	const int channels = (pThis->m_nBitCount == 24) ? 3 : 1;

	for (int y = param->start; y < param->end; ++y) {
		BYTE* srcRow = param->src + y * pThis->m_nWidthBytes;
		BYTE* dstRow = param->dst + y * pThis->m_nWidthBytes;

		for (int x = 0; x < pThis->m_nWidth; ++x) {
			float sum[3] = { 0 };
			const int radius = (param->kernelSize - 1) / 2;

			for (int k = -radius; k <= radius; ++k) {
				int px = x + k;
				px = (px < 0) ? 0 : ((px >= pThis->m_nWidth) ? pThis->m_nWidth - 1 : px);

				if (pThis->m_nBitCount == 8) {
					sum[0] += param->kernel[k + radius] * srcRow[px];
				}
				else {
					for (int c = 0; c < 3; ++c) {
						sum[c] += param->kernel[k + radius] * srcRow[px * 3 + c];
					}
				}
			}

			if (pThis->m_nBitCount == 8) {
				dstRow[x] = (BYTE)fmaxf(0, fminf(255, sum[0]));
			}
			else {
				for (int c = 0; c < 3; ++c) {
					dstRow[x * 3 + c] = (BYTE)fmaxf(0, fminf(255, sum[c]));
				}
			}
		}
	}
	return 0;
}

// 垂直卷积线程函数
DWORD WINAPI CDib::VerticalThreadProc(LPVOID lpParam) {
	ThreadParam* param = (ThreadParam*)lpParam;
	CDib* pThis = param->pThis;
	const int channels = (pThis->m_nBitCount == 24) ? 3 : 1;

	for (int x = param->start; x < param->end; ++x) {
		for (int y = 0; y < pThis->m_nHeight; ++y) {
			float sum[3] = { 0 };
			const int radius = (param->kernelSize - 1) / 2;

			for (int k = -radius; k <= radius; ++k) {
				int py = y + k;
				py = (py < 0) ? 0 : ((py >= pThis->m_nHeight) ? pThis->m_nHeight - 1 : py);

				BYTE* p = param->src + py * pThis->m_nWidthBytes + x * channels;

				if (pThis->m_nBitCount == 8) {
					sum[0] += param->kernel[k + radius] * p[0];
				}
				else {
					for (int c = 0; c < 3; ++c) {
						sum[c] += param->kernel[k + radius] * p[c];
					}
				}
			}

			BYTE* output = param->dst + y * pThis->m_nWidthBytes + x * channels;
			if (pThis->m_nBitCount == 8) {
				output[0] = (BYTE)fmaxf(0, fminf(255, sum[0]));
			}
			else {
				for (int c = 0; c < 3; ++c) {
					output[c] = (BYTE)fmaxf(0, fminf(255, sum[c]));
				}
			}
		}
	}
	return 0;
}

void CDib::SobelGradientMagnitude() {
	if (m_pOriginalBits == NULL) {
		m_pOriginalBits = new BYTE[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}

	BYTE* pNewBits = new BYTE[m_nHeight * m_nWidthBytes];
	memset(pNewBits, 0, m_nHeight * m_nWidthBytes);

	int pixelSize = (m_nBitCount == 8) ? 1 : 3;

	for (int i = 1; i < m_nHeight - 1; ++i) {
		for (int j = 1; j < m_nWidth - 1; ++j) {
			for (int c = 0; c < pixelSize; ++c) {
				int gx = 0, gy = 0;
				for (int k = -1; k <= 1; ++k) {
					for (int l = -1; l <= 1; ++l) {
						BYTE val = m_pDibBits[(i + k) * m_nWidthBytes + (j + l) * pixelSize + c];
						int kernelIndex = (k + 1) * 3 + (l + 1);
						gx += val * Sobel_X_Kernel[kernelIndex];
						gy += val * Sobel_Y_Kernel[kernelIndex];
					}
				}
				int magnitude = static_cast<int>(sqrt(gx * gx + gy * gy));
				magnitude = clamp(magnitude, 0, 255);
				pNewBits[i * m_nWidthBytes + j * pixelSize + c] = static_cast<BYTE>(magnitude);
			}
		}
	}

	memcpy(m_pDibBits, pNewBits, m_nHeight * m_nWidthBytes);
	delete[] pNewBits;
}

void CDib::SobelGradientDirection() {
	if (m_pOriginalBits == NULL) {
		m_pOriginalBits = new BYTE[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}

	BYTE* pNewBits = new BYTE[m_nHeight * m_nWidthBytes];
	memset(pNewBits, 0, m_nHeight * m_nWidthBytes);

	int pixelSize = (m_nBitCount == 8) ? 1 : 3;

	for (int i = 1; i < m_nHeight - 1; ++i) {
		for (int j = 1; j < m_nWidth - 1; ++j) {
			for (int c = 0; c < pixelSize; ++c) {
				int gx = 0, gy = 0;
				for (int k = -1; k <= 1; ++k) {
					for (int l = -1; l <= 1; ++l) {
						BYTE val = m_pDibBits[(i + k) * m_nWidthBytes + (j + l) * pixelSize + c];
						int kernelIndex = (k + 1) * 3 + (l + 1);
						gx += val * Sobel_X_Kernel[kernelIndex];
						gy += val * Sobel_Y_Kernel[kernelIndex];
					}
				}
				if (gx == 0 && gy == 0) {
					pNewBits[i * m_nWidthBytes + j * pixelSize + c] = 0;
					continue;
				}
				float angle = atan2(static_cast<float>(gy), static_cast<float>(gx));
				angle = angle * 180.0f / Pi;
				if (angle < 0) angle += 360.0f;
				BYTE dir = static_cast<BYTE>((angle * 255.0f) / 360.0f);
				pNewBits[i * m_nWidthBytes + j * pixelSize + c] = dir;
			}
		}
	}

	memcpy(m_pDibBits, pNewBits, m_nHeight * m_nWidthBytes);
	delete[] pNewBits;
}


void CDib::CLAHE(int tileSize, float clipLimit)
{
	if (!m_pDibBits || (m_nBitCount != 8 && m_nBitCount != 24)) return;
	if (m_pOriginalBits == NULL) {
		m_pOriginalBits = new BYTE[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}
	const int channels = m_nBitCount / 8;
	const int width = m_nWidth;
	const int height = m_nHeight;
	const int stride = m_nWidthBytes;

	BYTE* tempBuffer = new BYTE[height * stride];
	memcpy(tempBuffer, m_pDibBits, height * stride);

	for (int ch = 0; ch < channels; ch++)
	{
		const int numTilesX = (width + tileSize - 1) / tileSize;
		const int numTilesY = (height + tileSize - 1) / tileSize;
		const int totalTiles = numTilesX * numTilesY;

		// 结构体存储块信息
		typedef struct {
			int* hist;
			int cdfMin;
			int cdfMax;
			int pixelCount;
		} TileData;

		TileData* tiles = new TileData[totalTiles];
		for (int i = 0; i < totalTiles; i++) {
			tiles[i].hist = new int[256];
			memset(tiles[i].hist, 0, 256 * sizeof(int));
			tiles[i].pixelCount = 0;
		}

		// 第一阶段：计算直方图和实际像素数
		for (int ty = 0; ty < numTilesY; ty++) {
			const int yStart = ty * tileSize;
			const int yEnd = min(yStart + tileSize, height);

			for (int tx = 0; tx < numTilesX; tx++) {
				const int xStart = tx * tileSize;
				const int xEnd = min(xStart + tileSize, width);
				const int tileIdx = ty * numTilesX + tx;

				tiles[tileIdx].pixelCount = (xEnd - xStart) * (yEnd - yStart);

				for (int y = yStart; y < yEnd; y++) {
					BYTE* pLine = tempBuffer + y * stride + ch;
					for (int x = xStart; x < xEnd; x++) {
						const BYTE val = pLine[x * channels];
						tiles[tileIdx].hist[val]++;
					}
				}
			}
		}

		// 第二阶段：对比度限制处理
		for (int t = 0; t < totalTiles; t++) {
			const int actualPixels = tiles[t].pixelCount;
			const int clipThreshold = static_cast<int>(clipLimit * actualPixels / 256.0f);

			int* hist = tiles[t].hist;
			int excess = 0;

			// 直方图裁剪
			for (int i = 0; i < 256; i++) {
				if (hist[i] > clipThreshold) {
					excess += hist[i] - clipThreshold;
					hist[i] = clipThreshold;
				}
			}

			// 重新分配
			const int addPerBin = excess / 256;
			const int remaining = excess % 256;
			for (int i = 0; i < 256; i++) hist[i] += addPerBin;
			for (int i = 0; i < remaining; i++) hist[i]++;
		}

		// 第三阶段：计算CDF并归一化（关键修改部分）
		for (int t = 0; t < totalTiles; t++) {
			int* hist = tiles[t].hist;

			// 计算CDF
			for (int i = 1; i < 256; i++) {
				hist[i] += hist[i - 1];
			}

			// 查找最小/最大CDF值
			tiles[t].cdfMin = 0;
			for (int i = 0; i < 256; i++) {
				if (hist[i] > 0) {
					tiles[t].cdfMin = hist[i];
					break;
				}
			}
			tiles[t].cdfMax = hist[255];

			// 应用直方图均衡化归一化思想
			if (tiles[t].cdfMax > tiles[t].cdfMin) {
				const float scale = 255.0f / (tiles[t].cdfMax - tiles[t].cdfMin);
				for (int i = 0; i < 256; i++) {
					hist[i] = static_cast<int>((hist[i] - tiles[t].cdfMin) * scale);
				}
			}
		}

		// 第四阶段：插值处理
		for (int y = 0; y < height; y++) {
			BYTE* pDst = m_pDibBits + y * stride + ch;
			const BYTE* pSrc = tempBuffer + y * stride + ch;

			for (int x = 0; x < width; x++) {
				const int tx = x / tileSize;
				const int ty = y / tileSize;

				// 获取相邻块索引
				const int tx0 = max(tx - 1, 0);
				const int tx1 = min(tx + 1, numTilesX - 1);
				const int ty0 = max(ty - 1, 0);
				const int ty1 = min(ty + 1, numTilesY - 1);

				const int tileIndices[4] = {
					ty0 * numTilesX + tx0,
					ty0 * numTilesX + tx1,
					ty1 * numTilesX + tx0,
					ty1 * numTilesX + tx1
				};

				// 计算插值权重
				const float dx = static_cast<float>(x % tileSize) / tileSize;
				const float dy = static_cast<float>(y % tileSize) / tileSize;
				const float weights[4] = {
					(1 - dx) * (1 - dy),
					dx * (1 - dy),
					(1 - dx) * dy,
					dx * dy
				};

				const BYTE srcVal = pSrc[x * channels];

				// 加权计算最终值
				float finalValue = 0;
				for (int i = 0; i < 4; i++) {
					const TileData& tile = tiles[tileIndices[i]];
					if (tile.cdfMax > tile.cdfMin) {
						finalValue += weights[i] * tile.hist[srcVal];
					}
				}

				// 边界保护
				pDst[x * channels] = static_cast<BYTE>(clamp(finalValue, 0.0f, 255.0f));
			}
		}

		// 释放内存
		for (int i = 0; i < totalTiles; i++) {
			delete[] tiles[i].hist;
		}
		delete[] tiles;
	}

	delete[] tempBuffer;
}

void CDib::FFT2D() {
	if (!m_pDibBits) return;
	if (m_pOriginalBits == NULL) {
		m_pOriginalBits = new BYTE[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}

	int nWidth = GetWidth();
	int nHeight = GetHeight();

	if ((nWidth & (nWidth - 1)) || (nHeight & (nHeight - 1))) {
		AfxMessageBox(_T("Image dimensions must be powers of 2 for FFT"));
		return;
	}

	// 创建复数数组并预处理
	complex<double>* pComplexImage = new complex<double>[nWidth * nHeight];
	// 加载图像数据并中心化(乘以(-1)^(x+y))
	for (int y = 0; y < nHeight; y++) {
		for (int x = 0; x < nWidth; x++) {
			// 获取像素值(假设已经是灰度图像)
			BYTE pixel = m_pDibBits[y * m_nWidthBytes + x];
			pComplexImage[y * nWidth + x] = complex<double>(pixel, 0);

			// 频谱中心化
			if ((x + y) % 2) {
				pComplexImage[y * nWidth + x] *= -1;
			}
		}
	}

	// 多线程处理开始
	SYSTEM_INFO sysInfo;
	GetSystemInfo(&sysInfo);
	const int threadNum = sysInfo.dwNumberOfProcessors;

	HANDLE* threads = (HANDLE*)malloc(threadNum * sizeof(HANDLE));
	ThreadParam* params = (ThreadParam*)malloc(threadNum * sizeof(ThreadParam));

	// 第一阶段：并行处理行FFT
	int rowsPerThread = nHeight / threadNum;
	int remainder = nHeight % threadNum;

	for (int i = 0; i < threadNum; ++i) {
		params[i].pThis = this;
		params[i].data = pComplexImage;
		params[i].width = nWidth;
		params[i].height = nHeight;
		params[i].start = i * rowsPerThread;
		params[i].end = params[i].start + rowsPerThread;
		params[i].isColumn = false;

		if (i == threadNum - 1) params[i].end += remainder;

		threads[i] = CreateThread(NULL, 0, FFTRowThreadProc, &params[i], 0, NULL);
	}
	WaitForMultipleObjects(threadNum, threads, TRUE, INFINITE);

	// 第二阶段：并行处理列FFT
	int colsPerThread = nWidth / threadNum;
	remainder = nWidth % threadNum;

	for (int i = 0; i < threadNum; ++i) {
		params[i].start = i * colsPerThread;
		params[i].end = params[i].start + colsPerThread;
		params[i].isColumn = true;

		if (i == threadNum - 1) params[i].end += remainder;

		threads[i] = CreateThread(NULL, 0, FFTColThreadProc, &params[i], 0, NULL);
	}
	WaitForMultipleObjects(threadNum, threads, TRUE, INFINITE);



	// 清理线程资源
	for (int i = 0; i < threadNum; ++i) CloseHandle(threads[i]);
	free(threads);
	free(params);

	// 计算对数幅度谱并归一化显示
	double maxLog = 1; // 避免除以0
	for (int i = 0; i < nWidth * nHeight; i++) {
		double magnitude = log(1 + abs(pComplexImage[i]));
		if (magnitude > maxLog) maxLog = magnitude;
	}

	//  更新图像数据
	for (int y = 0; y < nHeight; y++) {
		for (int x = 0; x < nWidth; x++) {
			// 计算归一化对数幅度
			double normalized = 255 * log(1 + abs(pComplexImage[y * nWidth + x])) / maxLog;
			m_pDibBits[y * m_nWidthBytes + x] = static_cast<BYTE>(normalized);
		}
	}

	// 在计算对数幅度谱并显示之后，保存频域数据
	if (m_pFrequencyData) {
		delete[] m_pFrequencyData;
		m_pFrequencyData = nullptr;
	}
	m_pFrequencyData = new complex<double>[nWidth * nHeight];
	memcpy(m_pFrequencyData, pComplexImage, nWidth * nHeight * sizeof(complex<double>));

	delete[] pComplexImage;
}


// 行FFT线程处理函数
DWORD WINAPI CDib::FFTRowThreadProc(LPVOID lpParam) {
	ThreadParam* param = (ThreadParam*)lpParam;
	const int width = param->width;

	for (int y = param->start; y < param->end; ++y) {
		param->pThis->FFT(param->data + y * width, width);
	}
	return 0;
}

// 列FFT线程处理函数
DWORD WINAPI CDib::FFTColThreadProc(LPVOID lpParam) {
	ThreadParam* param = (ThreadParam*)lpParam;
	const int width = param->width;
	const int height = param->height;

	complex<double>* column = new complex<double>[height];

	for (int x = param->start; x < param->end; ++x) {
		// 提取列数据
		for (int y = 0; y < height; ++y) {
			column[y] = param->data[y * width + x];
		}

		// 执行FFT
		param->pThis->FFT(column, height);

		// 写回数据
		for (int y = 0; y < height; ++y) {
			param->data[y * width + x] = column[y];
		}
	}

	delete[] column;
	return 0;
}


void CDib::FFT(complex<double>* pComplex, int nLength)
{
	// Base case
	if (nLength <= 1)
	{
		return;
	}
	// Split the array into even and odd parts
	complex<double>* pEven = new complex<double>[nLength / 2];
	complex<double>* pOdd = new complex<double>[nLength / 2];
	for (int i = 0; i < nLength / 2; i++)
	{
		pEven[i] = pComplex[2 * i];
		pOdd[i] = pComplex[2 * i + 1];
	}
	// Recursively compute FFT on even and odd parts
	FFT(pEven, nLength / 2);
	FFT(pOdd, nLength / 2);
	// Combine the results
	for (int i = 0; i < nLength / 2; i++)
	{
		double theta = -2 * Pi * i / nLength;
		complex<double> twiddle = complex<double>(cos(theta), sin(theta)) * pOdd[i];
		pComplex[i] = pEven[i] + twiddle;
		pComplex[i + nLength / 2] = pEven[i] - twiddle;
	}
	// Clean up
	delete[] pEven;
	delete[] pOdd;
}

void CDib::IFFT2D()
{
	// Get the size of the image
	int nWidth = GetWidth();
	int nHeight = GetHeight();
	// Create a complex array to store the image
	complex<double>* pComplexImage = new complex<double>[nWidth * nHeight];
	memcpy(pComplexImage, m_pOriginalLinearBits, nWidth * nHeight * sizeof(complex<double>));

	// Perform 1D IFFT on each row
	for (int i = 0; i < nHeight; i++)
	{
		IFFT(pComplexImage + i * nWidth, nWidth);
	}

	// Perform 1D IFFT on each column
	complex<double>* pColumn = new complex<double>[nHeight];
	for (int i = 0; i < nWidth; i++)
	{
		for (int j = 0; j < nHeight; j++)
		{
			pColumn[j] = pComplexImage[j * nWidth + i];
		}
		IFFT(pColumn, nHeight);
		for (int j = 0; j < nHeight; j++)
		{
			pComplexImage[j * nWidth + i] = pColumn[j];
		}
	}

	// Normalize the magnitude of the IFFT
	double maxMagnitude = 0;
	for (int i = 0; i < nHeight; i++)
	{
		for (int j = 0; j < nWidth; j++)
		{
			double magnitude = abs(pComplexImage[i * nWidth + j]);
			if (magnitude > maxMagnitude)
			{
				maxMagnitude = magnitude;
			}
		}
	}
	for (int i = 0; i < nHeight; i++)
	{
		for (int j = 0; j < nWidth; j++)
		{
			double magnitude = abs(pComplexImage[i * nWidth + j]);
			*(m_pDibBits + i * m_nWidthBytes + j) = (unsigned char)(255.0 * magnitude / maxMagnitude);
		}
	}

	// Clean up
	delete[] pComplexImage;
	delete[] pColumn;
}

void CDib::IFFT(complex<double>* pComplex, int nLength)
{
	// Base case
	if (nLength <= 1)
	{
		return;
	}
	// Split the array into even and odd parts
	complex<double>* pEven = new complex<double>[nLength / 2];
	complex<double>* pOdd = new complex<double>[nLength / 2];
	for (int i = 0; i < nLength / 2; i++)
	{
		pEven[i] = pComplex[2 * i];
		pOdd[i] = pComplex[2 * i + 1];
	}
	// Recursively compute IFFT on even and odd parts
	IFFT(pEven, nLength / 2);
	IFFT(pOdd, nLength / 2);
	// Combine the results
	for (int i = 0; i < nLength / 2; i++)
	{
		double theta = 2 * Pi * i / nLength;
		complex<double> twiddle = complex<double>(cos(theta), sin(theta)) * pOdd[i];
		pComplex[i] = pEven[i] + twiddle;
		pComplex[i + nLength / 2] = pEven[i] - twiddle;
	}
	// Clean up
	delete[] pEven;
	delete[] pOdd;
}

//新建一个含中心白色块（20*20）的纯黑图像
void CDib::GenerateCenterWhiteBlock(int nWidth, int nHeight, int bpp) {
	if (!IsNull()) Destroy();

	// 创建图像
	Create(nWidth, nHeight, bpp, 0);

	// 更新成员变量
	m_nWidth = nWidth;
	m_nHeight = nHeight; // 注意存储绝对值

	//创建调色板
	RGBQUAD* pRGB = new RGBQUAD[256];
	for (int i = 0; i < 256; i++) {
		pRGB[i].rgbRed = pRGB[i].rgbBlue = pRGB[i].rgbGreen = i;
	}
	SetColorTable(0, 256, pRGB);
	delete[]pRGB;

	m_nBitCount = bpp;
	m_nWidthBytes = abs(GetPitch());
	m_pDibBits = (unsigned char*)GetBits() + (m_nHeight - 1) * GetPitch();

	//绘制图像
	int boxWidth = 20;
	int boxHeight = 20;
	for (int i = 0; i < m_nHeight; i++) {
		for (int j = 0; j < m_nWidth; j++) {
			if (i >= m_nHeight / 2 - boxHeight / 2 && i < m_nHeight / 2 + boxHeight / 2 &&
				j >= m_nWidth / 2 - boxWidth / 2 && j < m_nWidth / 2 + boxWidth / 2) {
				m_pDibBits[i * m_nWidthBytes + j * (m_nBitCount / 8)] = 255;
			}
			else {
				m_pDibBits[i * m_nWidthBytes + j * (m_nBitCount / 8)] = 0;
			}
		}
	}
}

//实现理想滤波器
// 理想低通滤波器
void CDib::IdealLowPassFilter(double d0) {
	ApplyIdealFilter(d0, true);
}

// 理想高通滤波器
void CDib::IdealHighPassFilter(double d0) {
	ApplyIdealFilter(d0, false);
}

// 公共滤波器实现
void CDib::ApplyIdealFilter(double d0, bool isLowPass) {
	if (!m_pDibBits) return;
	if (m_pOriginalBits == NULL) {
		m_pOriginalBits = new BYTE[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}
	int width = GetWidth();
	int height = GetHeight();

	// 检查是否为2的幂次方
	if ((width & (width - 1)) || (height & (height - 1))) {
		AfxMessageBox(_T("Image dimensions must be powers of 2 for FFT"));
		return;
	}

	// 备份原始数据
	BYTE* pOriginalData = new BYTE[m_nWidthBytes * height];
	memcpy(pOriginalData, m_pDibBits, m_nWidthBytes * height);

	// 创建复数数组并预处理（中心化）
	complex<double>* pComplex = new complex<double>[width * height];
	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			BYTE pixel = pOriginalData[y * m_nWidthBytes + x];
			pComplex[y * width + x] = complex<double>(pixel, 0);
			if ((x + y) % 2) pComplex[y * width + x] *= -1;
		}
	}

	// 行FFT
	for (int y = 0; y < height; y++) {
		FFT(pComplex + y * width, width);
	}

	// 列FFT
	complex<double>* column = new complex<double>[height];
	for (int x = 0; x < width; x++) {
		for (int y = 0; y < height; y++) {
			column[y] = pComplex[y * width + x];
		}
		FFT(column, height);
		for (int y = 0; y < height; y++) {
			pComplex[y * width + x] = column[y];
		}
	}
	delete[] column;

	// 应用滤波器
	int centerX = width / 2;
	int centerY = height / 2;
	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			double dx = x - centerX;
			double dy = y - centerY;
			double distance = sqrt(dx * dx + dy * dy);

			if ((isLowPass && distance > d0) || (!isLowPass && distance < d0)) {
				pComplex[y * width + x] = 0;
			}
		}
	}

	// 行IFFT + 归一化
	for (int y = 0; y < height; y++) {
		IFFT(pComplex + y * width, width);
		for (int x = 0; x < width; x++) {
			pComplex[y * width + x] /= width;
		}
	}

	// 列IFFT + 归一化
	column = new complex<double>[height];
	for (int x = 0; x < width; x++) {
		for (int y = 0; y < height; y++) {
			column[y] = pComplex[y * width + x];
		}
		IFFT(column, height);
		for (int y = 0; y < height; y++) {
			pComplex[y * width + x] = column[y] / static_cast<double>(height);
		}
	}
	delete[] column;

	// 后处理（中心化复原）
	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			if ((x + y) % 2) {
				pComplex[y * width + x] *= -1;
			}
		}
	}

	// 归一化显示
	double maxMag = 0;
	for (int i = 0; i < width * height; i++) {
		double mag = abs(pComplex[i]);
		if (mag > maxMag) maxMag = mag;
	}

	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			double mag = abs(pComplex[y * width + x]);
			m_pDibBits[y * m_nWidthBytes + x] = static_cast<BYTE>(255 * mag / maxMag);
		}
	}

	delete[] pOriginalData;
	delete[] pComplex;
}

//几何变换
void CDib::GeometricTransform(const std::string& operation, float param) {
	if (!m_pDibBits || (operation != "rotate" && operation != "scale")) return;
	

	// 记录原图尺寸
	const int origWidth = m_nWidth;
	const int origHeight = m_nHeight;

	// 计算新尺寸
	int newWidth = origWidth;
	int newHeight = origHeight;
	double cosAngle = 1.0, sinAngle = 0.0;

	if (operation == "rotate") {
		double radians = param * Pi / 180.0;
		cosAngle = cos(radians);
		sinAngle = sin(radians);
		newWidth = static_cast<int>(abs(origWidth * cosAngle) + abs(origHeight * sinAngle));
		newHeight = static_cast<int>(abs(origWidth * sinAngle) + abs(origHeight * cosAngle));
	}
	else if (operation == "scale") {
		if (param <= 0) return;
		newWidth = static_cast<int>(origWidth * param);
		newHeight = static_cast<int>(origHeight * param);
	}

	// 创建临时图像（新尺寸）
	CDib temp;
	if (!temp.Create(newWidth, newHeight, GetBPP())) return;

	// 复制调色板（针对索引图像）
	if (GetBPP() <= 8) {
		RGBQUAD palette[256];
		GetColorTable(0, 256, palette);
		temp.SetColorTable(0, 256, palette);
	}

	// 计算原图和新图的中心坐标
	const double origCenterX = origWidth / 2.0;
	const double origCenterY = origHeight / 2.0;
	const double newCenterX = newWidth / 2.0;
	const double newCenterY = newHeight / 2.0;

	// 反向映射变换（严格中心对齐）
	for (int y = 0; y < newHeight; y++) {
		for (int x = 0; x < newWidth; x++) {
			// Step 1: 将新图像坐标转换为以新中心为原点的坐标系
			double srcX = x - newCenterX;
			double srcY = y - newCenterY;

			// Step 2: 应用逆变换
			double origX = srcX, origY = srcY;
			if (operation == "rotate") {
				origX = srcX * cosAngle + srcY * sinAngle;
				origY = -srcX * sinAngle + srcY * cosAngle;
			}
			else if (operation == "scale") {
				origX /= param;
				origY /= param;
			}

			// Step 3: 转换回原图的坐标系
			origX += origCenterX;
			origY += origCenterY;

			// Step 4: 最近邻插值
			int nearestX = static_cast<int>(origX + 0.5);
			int nearestY = static_cast<int>(origY + 0.5);

			// Step 5: 边界检查并复制像素
			if (nearestX >= 0 && nearestX < origWidth && nearestY >= 0 && nearestY < origHeight) {
				COLORREF color = GetPixel(nearestX, nearestY);
				temp.SetPixel(x, y, color);
			}
		}
	}

	// 替换当前图像
	Destroy();
	Attach(temp.Detach());
	m_pDibBits = (BYTE*)GetBits();
	m_nWidth = newWidth;
	m_nHeight = newHeight;
	m_nWidthBytes = abs(GetPitch());
}

//高斯滤波器
// 高斯低通滤波器
void CDib::GaussianLowPassFilter(double sigma) {
	ApplyGaussianFilter(sigma, true);
}

// 高斯高通滤波器
void CDib::GaussianHighPassFilter(double sigma) {
	ApplyGaussianFilter(sigma, false);
}

// 高斯滤波器公共实现
void CDib::ApplyGaussianFilter(double sigma, bool isLowPass) {
	if (!m_pDibBits) return;
	if (m_pOriginalBits == NULL) {
		m_pOriginalBits = new BYTE[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}

	int width = GetWidth();
	int height = GetHeight();

	// 备份原始数据
	BYTE* pOriginalData = new BYTE[m_nWidthBytes * height];
	memcpy(pOriginalData, m_pDibBits, m_nWidthBytes * height);

	// 创建复数数组并预处理（完全复用原有流程）
	complex<double>* pComplex = new complex<double>[width * height];
	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			BYTE pixel = pOriginalData[y * m_nWidthBytes + x];
			pComplex[y * width + x] = complex<double>(pixel, 0);
			if ((x + y) % 2) pComplex[y * width + x] *= -1;
		}
	}

	// 执行FFT（完全使用现有FFT函数）
	for (int y = 0; y < height; y++) {
		FFT(pComplex + y * width, width);
	}

	complex<double>* column = new complex<double>[height];
	for (int x = 0; x < width; x++) {
		for (int y = 0; y < height; y++) {
			column[y] = pComplex[y * width + x];
		}
		FFT(column, height);
		for (int y = 0; y < height; y++) {
			pComplex[y * width + x] = column[y];
		}
	}
	delete[] column;

	// 应用高斯滤波器（仅修改滤波逻辑）
	int centerX = width / 2;
	int centerY = height / 2;
	double sigmaSq = 2.0 * sigma * sigma;
	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			double dx = x - centerX;
			double dy = y - centerY;
			double distanceSq = dx * dx + dy * dy;

			double H = exp(-distanceSq / sigmaSq);
			if (!isLowPass) H = 1.0 - H;

			pComplex[y * width + x] *= H;
		}
	}

	// 执行IFFT（完全使用现有IFFT函数）
	for (int y = 0; y < height; y++) {
		IFFT(pComplex + y * width, width);
		for (int x = 0; x < width; x++) {
			pComplex[y * width + x] /= width;
		}
	}

	column = new complex<double>[height];
	for (int x = 0; x < width; x++) {
		for (int y = 0; y < height; y++) {
			column[y] = pComplex[y * width + x];
		}
		IFFT(column, height);
		for (int y = 0; y < height; y++) {
			pComplex[y * width + x] = column[y] / static_cast<double>(height);
		}
	}
	delete[] column;

	// 后处理中心化（完全复用原有逻辑）
	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			if ((x + y) % 2) {
				pComplex[y * width + x] *= -1;
			}
		}
	}

	// 归一化显示（完全复用原有逻辑）
	double maxMag = 0;
	for (int i = 0; i < width * height; i++) {
		double mag = abs(pComplex[i]);
		if (mag > maxMag) maxMag = mag;
	}

	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			double mag = abs(pComplex[y * width + x]);
			m_pDibBits[y * m_nWidthBytes + x] = static_cast<BYTE>(255 * mag / maxMag);
		}
	}

	delete[] pOriginalData;
	delete[] pComplex;
}

//巴特沃斯滤波器
// 巴特沃斯低通滤波器
void CDib::ButterworthLowPassFilter(double d0, int order) {
	ApplyButterworthFilter(d0, order, true);
}
// 巴特沃斯高通滤波器
void CDib::ButterworthHighPassFilter(double d0, int order) {
	ApplyButterworthFilter(d0, order, false);
}
// 巴特沃斯滤波器核心实现
void CDib::ApplyButterworthFilter(double d0, int order, bool isLowPass) {
	if (!m_pDibBits) return;
	if (m_pOriginalBits == NULL) {
		m_pOriginalBits = new BYTE[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}

	int width = GetWidth();
	int height = GetHeight();

	// 备份原始数据（完全复用原有流程）
	BYTE* pOriginalData = new BYTE[m_nWidthBytes * height];
	memcpy(pOriginalData, m_pDibBits, m_nWidthBytes * height);

	// 创建复数数组并预处理（完全复用）
	complex<double>* pComplex = new complex<double>[width * height];
	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			BYTE pixel = pOriginalData[y * m_nWidthBytes + x];
			pComplex[y * width + x] = complex<double>(pixel, 0);
			if ((x + y) % 2) pComplex[y * width + x] *= -1;
		}
	}

	// 执行FFT（完全复用现有函数）
	for (int y = 0; y < height; y++) {
		FFT(pComplex + y * width, width);
	}

	complex<double>* column = new complex<double>[height];
	for (int x = 0; x < width; x++) {
		for (int y = 0; y < height; y++) {
			column[y] = pComplex[y * width + x];
		}
		FFT(column, height);
		for (int y = 0; y < height; y++) {
			pComplex[y * width + x] = column[y];
		}
	}
	delete[] column;

	// 应用巴特沃斯滤波器
	int centerX = width / 2;
	int centerY = height / 2;
	double d0Sq = d0 * d0;
	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			double dx = x - centerX;
			double dy = y - centerY;
			double distanceSq = dx * dx + dy * dy;

			double H = 1.0 / (1.0 + pow(distanceSq / d0Sq, order));
			if (!isLowPass) H = 1.0 - H;

			pComplex[y * width + x] *= H;
		}
	}

	// 以下部分完全复用原有IFFT处理流程
	for (int y = 0; y < height; y++) {
		IFFT(pComplex + y * width, width);
		for (int x = 0; x < width; x++) {
			pComplex[y * width + x] /= width;
		}
	}

	column = new complex<double>[height];
	for (int x = 0; x < width; x++) {
		for (int y = 0; y < height; y++) {
			column[y] = pComplex[y * width + x];
		}
		IFFT(column, height);
		for (int y = 0; y < height; y++) {
			pComplex[y * width + x] = column[y] / static_cast<double>(height);
		}
	}
	delete[] column;

	// 后处理中心化（完全复用）
	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			if ((x + y) % 2) {
				pComplex[y * width + x] *= -1;
			}
		}
	}

	// 归一化显示
	double maxMag = 0;
	for (int i = 0; i < width * height; i++) {
		double mag = abs(pComplex[i]);
		if (mag > maxMag) maxMag = mag;
	}

	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			double mag = abs(pComplex[y * width + x]);
			m_pDibBits[y * m_nWidthBytes + x] = static_cast<BYTE>(255 * mag / maxMag);
		}
	}

	delete[] pOriginalData;
	delete[] pComplex;
}

// Sobel频域变换
void CDib::SobelFrequencyDomain() {
	if (!m_pDibBits) return;
	if (m_pOriginalBits == NULL) {
		m_pOriginalBits = new BYTE[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}

	const int width = GetWidth();
	const int height = GetHeight();

	// 1. 备份原始数据
	BYTE* pOriginalData = new BYTE[m_nWidthBytes * height];
	memcpy(pOriginalData, m_pDibBits, m_nWidthBytes * height);

	// 2. 创建复数数组并预处理（中心化）
	complex<double>* pComplex = new complex<double>[width * height];
	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			BYTE pixel = pOriginalData[y * m_nWidthBytes + x];
			pComplex[y * width + x] = complex<double>(pixel, 0);
			if ((x + y) % 2) pComplex[y * width + x] *= -1; // 中心化
		}
	}

	// 3. 执行正向FFT（行+列）
	// --- 行FFT ---
	for (int y = 0; y < height; y++) {
		FFT(pComplex + y * width, width);
	}
	// --- 列FFT ---
	complex<double>* column = new complex<double>[height];
	for (int x = 0; x < width; x++) {
		for (int y = 0; y < height; y++) {
			column[y] = pComplex[y * width + x];
		}
		FFT(column, height);
		for (int y = 0; y < height; y++) {
			pComplex[y * width + x] = column[y];
		}
	}
	delete[] column;

	// 4. 设计正确的频域Sobel滤波器
	complex<double>* pSobelX = new complex<double>[width * height];
	complex<double>* pSobelY = new complex<double>[width * height];
	const double cx = width / 2.0;
	const double cy = height / 2.0;
	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			// 计算归一化频率
			double u = (x - cx) / cx;
			double v = (y - cy) / cy;
			// Sobel X方向：虚数部分为导数响应
			pSobelX[y * width + x] = complex<double>(0, -2 * Pi * u);
			// Sobel Y方向：虚数部分为导数响应
			pSobelY[y * width + x] = complex<double>(0, -2 * Pi * v);
		}
	}

	// 5. 分别计算X/Y方向梯度
	complex<double>* pFx = new complex<double>[width * height];
	complex<double>* pFy = new complex<double>[width * height];
	memcpy(pFx, pComplex, width * height * sizeof(complex<double>));
	memcpy(pFy, pComplex, width * height * sizeof(complex<double>));

	// 应用X方向滤波器
	for (int i = 0; i < width * height; i++) {
		pFx[i] *= pSobelX[i];
	}
	// 应用Y方向滤波器
	for (int i = 0; i < width * height; i++) {
		pFy[i] *= pSobelY[i];
	}

	// 6. 执行逆向FFT（X/Y方向分别处理）
	// --- X方向逆FFT ---
	for (int y = 0; y < height; y++) {
		IFFT(pFx + y * width, width);
		for (int x = 0; x < width; x++) {
			pFx[y * width + x] /= width; // 行归一化
		}
	}
	complex<double>* colFx = new complex<double>[height];
	for (int x = 0; x < width; x++) {
		for (int y = 0; y < height; y++) {
			colFx[y] = pFx[y * width + x];
		}
		IFFT(colFx, height);
		for (int y = 0; y < height; y++) {
			pFx[y * width + x] = colFx[y] / static_cast<double>(height); // 列归一化
		}
	}
	delete[] colFx;

	// --- Y方向逆FFT ---
	for (int y = 0; y < height; y++) {
		IFFT(pFy + y * width, width);
		for (int x = 0; x < width; x++) {
			pFy[y * width + x] /= width;
		}
	}
	complex<double>* colFy = new complex<double>[height];
	for (int x = 0; x < width; x++) {
		for (int y = 0; y < height; y++) {
			colFy[y] = pFy[y * width + x];
		}
		IFFT(colFy, height);
		for (int y = 0; y < height; y++) {
			pFy[y * width + x] = colFy[y] / static_cast<double>(height);
		}
	}
	delete[] colFy;

	// 7. 后处理中心化复原
	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			if ((x + y) % 2) {
				pFx[y * width + x] *= -1;
				pFy[y * width + x] *= -1;
			}
		}
	}

	// 8. 计算梯度幅值并归一化
	double maxMag = 1e-6;
	for (int i = 0; i < width * height; i++) {
		// 跳过中心点（避免零频率问题）
		if (i != (height / 2) * width + (width / 2)) {
			double mag = sqrt(norm(pFx[i]) + norm(pFy[i]));
			if (mag > maxMag) maxMag = mag;
		}
	}

	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			double mag = sqrt(norm(pFx[y * width + x]) + norm(pFy[y * width + x]));
			m_pDibBits[y * m_nWidthBytes + x] = static_cast<BYTE>(255 * mag / maxMag);
		}
	}

	// 9. 清理内存
	delete[] pOriginalData;
	delete[] pComplex;
	delete[] pSobelX;
	delete[] pSobelY;
	delete[] pFx;
	delete[] pFy;
}

// Laplace频域变换
// 拉普拉斯频域变换（完整修正版）
void CDib::LaplaceFrequencyDomain() {
	if (!m_pDibBits) return;
	if (m_pOriginalBits == NULL) {
		m_pOriginalBits = new BYTE[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}

	const int width = GetWidth();
	const int height = GetHeight();

	// 1. 备份原始数据
	BYTE* pOriginalData = new BYTE[m_nWidthBytes * height];
	memcpy(pOriginalData, m_pDibBits, m_nWidthBytes * height);

	// 2. 创建复数数组并预处理（中心化）
	complex<double>* pComplex = new complex<double>[width * height];
	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			BYTE pixel = pOriginalData[y * m_nWidthBytes + x];
			pComplex[y * width + x] = complex<double>(pixel, 0);
			if ((x + y) % 2) pComplex[y * width + x] *= -1; // 中心化
		}
	}

	// 3. 执行正向FFT（行+列）
	// --- 行FFT ---
	for (int y = 0; y < height; y++) {
		FFT(pComplex + y * width, width);
	}
	// --- 列FFT ---
	complex<double>* column = new complex<double>[height];
	for (int x = 0; x < width; x++) {
		for (int y = 0; y < height; y++) {
			column[y] = pComplex[y * width + x];
		}
		FFT(column, height);
		for (int y = 0; y < height; y++) {
			pComplex[y * width + x] = column[y];
		}
	}
	delete[] column;

	// 4. 设计拉普拉斯频域滤波器
	complex<double>* pLaplaceFilter = new complex<double>[width * height];
	const double cx = width / 2.0;
	const double cy = height / 2.0;
	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			// 计算归一化频率（范围[-0.5, 0.5]）
			double u = (x - cx) / width;
			double v = (y - cy) / height;
			// 拉普拉斯频域响应：-4π²(u² + v²)
			double H = -4 * Pi * Pi * (u * u + v * v);
			pLaplaceFilter[y * width + x] = complex<double>(H, 0);
		}
	}

	// 5. 应用拉普拉斯滤波器
	for (int i = 0; i < width * height; i++) {
		pComplex[i] *= pLaplaceFilter[i];
	}

	// 6. 执行逆向FFT
	// --- 行IFFT ---
	for (int y = 0; y < height; y++) {
		IFFT(pComplex + y * width, width);
		for (int x = 0; x < width; x++) {
			pComplex[y * width + x] /= width; // 行归一化
		}
	}
	// --- 列IFFT ---
	complex<double>* colBuffer = new complex<double>[height];
	for (int x = 0; x < width; x++) {
		for (int y = 0; y < height; y++) {
			colBuffer[y] = pComplex[y * width + x];
		}
		IFFT(colBuffer, height);
		for (int y = 0; y < height; y++) {
			pComplex[y * width + x] = colBuffer[y] / static_cast<double>(height); // 列归一化
		}
	}
	delete[] colBuffer;

	// 7. 后处理中心化复原
	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			if ((x + y) % 2) {
				pComplex[y * width + x] *= -1;
			}
		}
	}

	// 8. 提取实部并动态范围归一化
	double minVal = DBL_MAX, maxVal = -DBL_MAX;
	for (int i = 0; i < width * height; i++) {
		double realPart = pComplex[i].real();
		if (realPart < minVal) minVal = realPart;
		if (realPart > maxVal) maxVal = realPart;
	}

	const double range = maxVal - minVal;
	if (range > 0) {
		for (int y = 0; y < height; y++) {
			for (int x = 0; x < width; x++) {
				double normalized = (pComplex[y * width + x].real() - minVal) * 255.0 / range;
				m_pDibBits[y * m_nWidthBytes + x] = static_cast<BYTE>(clamp(normalized, 0.0, 255.0));
			}
		}
	}
	else {
		memset(m_pDibBits, 0, m_nHeight * m_nWidthBytes); // 全黑处理
	}

	// 9. 清理内存
	delete[] pOriginalData;
	delete[] pComplex;
	delete[] pLaplaceFilter;
}

//高斯噪声
#include <random>
void CDib::AddGaussianNoise(double mean, double stddev)  
{  
if (!m_pDibBits) return;
// 备份原始数据
if (m_pOriginalBits == NULL) {
	m_pOriginalBits = new BYTE[m_nHeight * m_nWidthBytes];
	memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
}
// 使用当前时间作为随机数种子  
unsigned seed = static_cast<unsigned>(std::chrono::system_clock::now().time_since_epoch().count());  
std::default_random_engine generator(seed);  
std::normal_distribution<double> distribution(mean, stddev);  

// 遍历每个像素并添加噪声  
for (int y = 0; y < m_nHeight; ++y) {  
	for (int x = 0; x < m_nWidth; ++x) {  
		if (m_nBitCount == 24) { // 处理24位RGB彩色图像  
			BYTE* pixel = m_pDibBits + y * m_nWidthBytes + x * 3;  
			for (int c = 0; c < 3; ++c) { // 分别处理R、G、B通道  
				double noise = distribution(generator);  
				int newValue = static_cast<int>(pixel[c] + noise);  
				// 限制像素值在0-255范围内  
				newValue = max(0, min(255, newValue));  
				pixel[c] = static_cast<BYTE>(newValue);  
			}  
		}  
		else if (m_nBitCount == 8) { // 处理8位灰度图像  
			double noise = distribution(generator);  
			int newValue = static_cast<int>(*(m_pDibBits + y * m_nWidthBytes + x) + noise);  
			// 限制像素值在0-255范围内  
			newValue = max(0, min(255, newValue));  
			*(m_pDibBits + y * m_nWidthBytes + x) = static_cast<BYTE>(newValue);  
		}  
	}  
}  
}

//椒盐噪声
void CDib::AddSaltAndPepperNoise(double prob)  
{  
   if (!m_pDibBits) return;  
   // 备份原始数据
   if (m_pOriginalBits == NULL) {
	   m_pOriginalBits = new BYTE[m_nHeight * m_nWidthBytes];
	   memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
   }
   // 使用当前时间作为随机数种子，确保每次生成的噪声独立  
   unsigned seed = static_cast<unsigned>(std::chrono::system_clock::now().time_since_epoch().count());  
   std::default_random_engine generator(seed);  
   std::uniform_real_distribution<double> distribution(0.0, 1.0);  

   // 遍历每个像素并添加噪声  
   for (int y = 0; y < m_nHeight; ++y) {  
       for (int x = 0; x < m_nWidth; ++x) {  
           if (m_nBitCount == 24) { // 处理24位RGB彩色图像  
               BYTE* pixel = m_pDibBits + y * m_nWidthBytes + x * 3;  
               for (int c = 0; c < 3; ++c) { // 分别处理R、G、B通道  
                   double randValue = distribution(generator);  
                   if (randValue < prob) {  
                       pixel[c] = 255; // 盐  
                   }  
                   else if (randValue > 1 - prob) {  
                       pixel[c] = 0; // 椒  
                   }  
               }  
           }  
           else if (m_nBitCount == 8) { // 处理8位灰度图像  
               double randValue = distribution(generator);  
               if (randValue < prob) {  
                   *(m_pDibBits + y * m_nWidthBytes + x) = 255; // 盐  
               }  
               else if (randValue > 1 - prob) {  
                   *(m_pDibBits + y * m_nWidthBytes + x) = 0; // 椒  
               }  
           }  
       }  
   }  
}
//噪声测试图像生成
void CDib::GenerateNoiseModelTestImage(int width, int height, int bpp) {
	if (!IsNull()) Destroy();

	// 创建图像
	Create(width, height, bpp, 0);

	// 更新成员变量
	m_nWidth = width;
	m_nHeight = height;
	m_nBitCount = bpp;
	m_nWidthBytes = abs(GetPitch());
	m_pDibBits = (unsigned char*)GetBits() + (m_nHeight - 1) * GetPitch();

	// 创建调色板（仅适用于8位图像）
	if (bpp == 8) {
		RGBQUAD* pRGB = new RGBQUAD[256];
		for (int i = 0; i < 256; i++) {
			pRGB[i].rgbRed = pRGB[i].rgbBlue = pRGB[i].rgbGreen = i;
		}
		SetColorTable(0, 256, pRGB);
		delete[] pRGB;
	}

	// 绘制黑色区域（整个背景）
	memset(m_pDibBits, 50, m_nHeight * m_nWidthBytes);

	// 绘制灰色区域（略小的方形）
	int graySquareSize = width / 2; // 灰色方形的边长
	int grayStartX = (width - graySquareSize) / 2;
	int grayStartY = (height - graySquareSize) / 2;
	for (int y = grayStartY; y < grayStartY + graySquareSize; y++) {
		for (int x = grayStartX; x < grayStartX + graySquareSize; x++) {
			m_pDibBits[y * m_nWidthBytes + x] = 130; // 灰色值
		}
	}

	// 绘制近白色区域（居中的圆形）
	int circleRadius = graySquareSize / 4; // 圆的半径
	int centerX = width / 2;
	int centerY = height / 2;
	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			int dx = x - centerX;
			int dy = y - centerY;
			if (dx * dx + dy * dy <= circleRadius * circleRadius) {
				m_pDibBits[y * m_nWidthBytes + x] = 200; // 近白色值
			}
		}
	}
}
// 自适应中值滤波器
void CDib::MedianFilter(int maxWindowSize) {
	if (!m_pDibBits || maxWindowSize % 2 == 0) return;

	BYTE* pOriginalData = new BYTE[m_nHeight * m_nWidthBytes];
	memcpy(pOriginalData, m_pDibBits, m_nHeight * m_nWidthBytes);

	for (int y = 0; y < m_nHeight; ++y) {
		for (int x = 0; x < m_nWidth; ++x) {
			int windowSize = 3; // 初始窗口大小为3x3
			bool isNoise = true;

			// 动态调整窗口直至检测到有效信号或达到最大窗口
			while (isNoise && windowSize <= maxWindowSize) {
				int radius = windowSize / 2;
				std::vector<BYTE> windowR, windowG, windowB;
				int minR = 255, maxR = 0, medianR;
				int minG = 255, maxG = 0, medianG;
				int minB = 255, maxB = 0, medianB;

				// 收集邻域像素并计算统计量
				for (int dy = -radius; dy <= radius; ++dy) {
					int ny = clamp(y + dy, 0, m_nHeight - 1);
					for (int dx = -radius; dx <= radius; ++dx) {
						int nx = clamp(x + dx, 0, m_nWidth - 1);
						BYTE* pixel = pOriginalData + ny * m_nWidthBytes + nx * 3;

						BYTE r = pixel[2]; // Red
						BYTE g = pixel[1]; // Green
						BYTE b = pixel[0]; // Blue

						windowR.push_back(r);
						windowG.push_back(g);
						windowB.push_back(b);

						if (r < minR) minR = r;
						if (r > maxR) maxR = r;
						if (g < minG) minG = g;
						if (g > maxG) maxG = g;
						if (b < minB) minB = b;
						if (b > maxB) maxB = b;
					}
				}

				// 计算当前像素是否为脉冲噪声
				BYTE* currentPixel = pOriginalData + y * m_nWidthBytes + x * 3;
				BYTE currentR = currentPixel[2];
				BYTE currentG = currentPixel[1];
				BYTE currentB = currentPixel[0];

				if (currentR > minR && currentR < maxR &&
					currentG > minG && currentG < maxG &&
					currentB > minB && currentB < maxB) {
					isNoise = false; // 非噪声像素，跳过滤波
					break;
				}

				// 计算中值并判断是否为有效信号
				std::sort(windowR.begin(), windowR.end());
				std::sort(windowG.begin(), windowG.end());
				std::sort(windowB.begin(), windowB.end());
				medianR = windowR[windowR.size() / 2];
				medianG = windowG[windowG.size() / 2];
				medianB = windowB[windowB.size() / 2];

				if (medianR > minR && medianR < maxR &&
					medianG > minG && medianG < maxG &&
					medianB > minB && medianB < maxB) {
					BYTE* outputPixel = m_pDibBits + y * m_nWidthBytes + x * 3;
					outputPixel[2] = medianR; // Red
					outputPixel[1] = medianG; // Green
					outputPixel[0] = medianB; // Blue
					isNoise = false;
				}
				else {
					windowSize += 2; // 增大窗口继续检测
				}
			}
		}
	}
	delete[] pOriginalData;
}


//图像退化(大气湍流)
void CDib::DegradeImage()
{
	if (!m_pDibBits) return;

	// 备份原始数据
	if (m_pOriginalBits == NULL) {
		m_pOriginalBits = new BYTE[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}

	int width = m_nWidth;
	int height = m_nHeight;

	// 仅处理尺寸为2的幂的图像
	if ((width & (width - 1)) != 0 || (height & (height - 1)) != 0) return;

	// 创建复数数组并中心化
	complex<double>* pComplex = new complex<double>[width * height];
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			BYTE pixel = m_pOriginalBits[y * m_nWidthBytes + x];
			pComplex[y * width + x] = complex<double>(pixel, 0);
			if ((x + y) % 2) pComplex[y * width + x] *= -1;
		}
	}

	// 行FFT
	for (int y = 0; y < height; ++y) {
		FFT(pComplex + y * width, width);
	}

	// 列FFT
	complex<double>* column = new complex<double>[height];
	for (int x = 0; x < width; ++x) {
		for (int y = 0; y < height; ++y) column[y] = pComplex[y * width + x];
		FFT(column, height);
		for (int y = 0; y < height; ++y) pComplex[y * width + x] = column[y];
	}
	delete[] column;

	// 应用大气湍流模型（k=0.001，指数5/6）
	const double k = 0.001;
	int centerX = width / 2;
	int centerY = height / 2;
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			double dx = x - centerX;
			double dy = y - centerY;
			double distSq = dx * dx + dy * dy;
			double H = exp(-k * pow(distSq, 5.0 / 6.0));
			pComplex[y * width + x] *= H;
		}
	}

	// 行IFFT并归一化
	for (int y = 0; y < height; ++y) {
		IFFT(pComplex + y * width, width);
		for (int x = 0; x < width; ++x) pComplex[y * width + x] /= width;
	}

	// 列IFFT并归一化
	column = new complex<double>[height];
	for (int x = 0; x < width; ++x) {
		for (int y = 0; y < height; ++y) column[y] = pComplex[y * width + x];
		IFFT(column, height);
		for (int y = 0; y < height; ++y)
			pComplex[y * width + x] = column[y] / static_cast<double>(height);

	}
	delete[] column;

	// 反中心化并计算幅度
	double maxMag = 0;
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			if ((x + y) % 2) pComplex[y * width + x] *= -1;
			double mag = abs(pComplex[y * width + x]);
			if (mag > maxMag) maxMag = mag;
		}
	}

	// 更新图像数据
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			double mag = abs(pComplex[y * width + x]);
			m_pDibBits[y * m_nWidthBytes + x] = static_cast<BYTE>(255 * mag / maxMag);
		}
	}

	delete[] pComplex;
}

//维纳滤波器
void CDib::WienerFilter(double K) {
	if (!m_pDibBits) return;

	int width = GetWidth();
	int height = GetHeight();

	// 仅处理尺寸为2的幂的图像
	if ((width & (width - 1)) || (height & (height - 1))) return;

	// 中心化预处理并执行FFT
	complex<double>* pComplex = new complex<double>[width * height];
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			BYTE val = m_pDibBits[y * m_nWidthBytes + x]; // 使用退化后的图像数据
			pComplex[y * width + x] = complex<double>(val, 0);
			if ((x + y) % 2) pComplex[y * width + x] *= -1; // 中心化
		}
	}

	// 行FFT
	for (int y = 0; y < height; ++y) FFT(pComplex + y * width, width);

	// 列FFT
	complex<double>* colBuf = new complex<double>[height];
	for (int x = 0; x < width; ++x) {
		for (int y = 0; y < height; ++y) colBuf[y] = pComplex[y * width + x];
		FFT(colBuf, height);
		for (int y = 0; y < height; ++y) pComplex[y * width + x] = colBuf[y];
	}
	delete[] colBuf;

	// 计算综合退化传递函数H = H_atmospheric * H_motion
	const double degrade_k = 0.001;   // 大气湍流参数
	const double L = 10.0;            // 运动模糊长度（像素）
	const int direction = 0;          // 0:水平方向,1:垂直方向
	int centerX = width / 2, centerY = height / 2;

	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			// 大气湍流模型
			double dx = x - centerX, dy = y - centerY;
			double distSq = dx * dx + dy * dy;
			double H_atmospheric = exp(-degrade_k * pow(distSq, 5.0 / 6.0));

			// 运动模糊模型（水平方向）
			double u = (x - centerX) / double(width);
			double motion_arg = Pi * L * u;
			complex<double> H_motion(1.0, 0.0);
			if (fabs(motion_arg) > 1e-6) {
				H_motion = complex<double>(sin(motion_arg) / motion_arg, 0) *
					exp(complex<double>(0, -Pi * L * u));
			}

			// 综合传递函数
			complex<double> H_total = H_atmospheric * H_motion;

			// 维纳滤波公式：H*/(|H|² + K) + 高斯噪声抑制
			complex<double> H_conj = conj(H_total);
			double H_mag_sq = norm(H_total);
			pComplex[y * width + x] *= H_conj / (H_mag_sq + K + 1e-10);
		}
	}

	// 行IFFT并归一化
	for (int y = 0; y < height; ++y) {
		IFFT(pComplex + y * width, width);
		for (int x = 0; x < width; ++x) pComplex[y * width + x] /= width;
	}

	// 列IFFT并归一化
	colBuf = new complex<double>[height];
	for (int x = 0; x < width; ++x) {
		for (int y = 0; y < height; ++y) colBuf[y] = pComplex[y * width + x];
		IFFT(colBuf, height);
		for (int y = 0; y < height; ++y)
			pComplex[y * width + x] = colBuf[y] / static_cast<double>(height);
	}
	delete[] colBuf;

	// 反中心化并归一化幅度
	double maxMag = 1e-6;
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			if ((x + y) % 2) pComplex[y * width + x] *= -1;
			maxMag = fmax(maxMag, abs(pComplex[y * width + x]));
		}
	}

	// 更新像素数据
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			double mag = abs(pComplex[y * width + x]);
			m_pDibBits[y * m_nWidthBytes + x] =
				static_cast<BYTE>(clamp(255 * mag / maxMag, 0.0, 255.0));
		}
	}

	delete[] pComplex;
}


//自适应滤波器去除高斯噪声
#include <numeric>
void CDib::AdaptiveGaussianFilter(float sigma, int searchWindow, int patchSize) {
	if (!m_pDibBits) return;

	const int bytesPerPixel = m_nBitCount / 8;
	const int width = m_nWidth;
	const int height = m_nHeight;
	const int stride = m_nWidthBytes;

	// 创建临时缓冲区存储原始图像
	std::vector<BYTE> tempBuffer(m_pDibBits, m_pDibBits + height * stride);

	// 多线程处理
	const int numThreads = std::thread::hardware_concurrency();

	// 为每个颜色通道独立处理
	for (int c = 0; c < bytesPerPixel; ++c) {
		// 提取当前通道
		std::vector<BYTE> channelSrc(height * width);
		std::vector<BYTE> channelDst(height * width);

		for (int y = 0; y < height; ++y) {
			for (int x = 0; x < width; ++x) {
				channelSrc[y * width + x] = tempBuffer[y * stride + x * bytesPerPixel + c];
			}
		}

		// 为当前通道自适应设置衰减参数h
		const double h = 10 * sigma; // 根据噪声强度自适应调整

		std::vector<std::thread> threads;

		// 分块处理当前通道
		auto processChannelSection = [&](int startY, int endY) {
			for (int y = startY; y < endY; ++y) {
				for (int x = 0; x < width; ++x) {
					double sumWeights = 0.0;
					double sumValues = 0.0;

					// 搜索窗口范围
					const int sw = (searchWindow - 1) / 2;
					const int pw = (patchSize - 1) / 2;

					for (int dy = -sw; dy <= sw; ++dy) {
						for (int dx = -sw; dx <= sw; ++dx) {
							const int xi = x + dx;
							const int yi = y + dy;
							if (xi < 0 || xi >= width || yi < 0 || yi >= height)
								continue;

							// 计算块相似度
							double distance = 0.0;
							for (int py = -pw; py <= pw; ++py) {
								for (int px = -pw; px <= pw; ++px) {
									const int x1 = clamp(x + px, 0, width - 1);
									const int y1 = clamp(y + py, 0, height - 1);
									const int x2 = clamp(xi + px, 0, width - 1);
									const int y2 = clamp(yi + py, 0, height - 1);

									const BYTE v1 = channelSrc[y1 * width + x1];
									const BYTE v2 = channelSrc[y2 * width + x2];
									distance += (v1 - v2) * (v1 - v2);
								}
							}

							// 计算权重
							const double weight = exp(-distance / (h * h));
							sumWeights += weight;
							sumValues += weight * channelSrc[yi * width + xi];
						}
					}

					// 更新像素值
					if (sumWeights > 0) {
						channelDst[y * width + x] = static_cast<BYTE>(sumValues / sumWeights);
					}
					else {
						channelDst[y * width + x] = channelSrc[y * width + x];
					}
				}
			}
			};

		// 分块处理
		const int rowsPerThread = (height + numThreads - 1) / numThreads;
		for (int i = 0; i < numThreads; ++i) {
			int start = i * rowsPerThread;
			int end = min(start + rowsPerThread, height);
			threads.emplace_back(processChannelSection, start, end);
		}

		// 等待所有线程完成
		for (auto& t : threads) t.join();
		threads.clear();

		// 将处理后的通道数据写回原图像
		for (int y = 0; y < height; ++y) {
			for (int x = 0; x < width; ++x) {
				m_pDibBits[y * stride + x * bytesPerPixel + c] = channelDst[y * width + x];
			}
		}
	}
}



// 噪声水平估计（基于全局标准差）
double CDib::CalculateGlobalNoiseSigma() {
	double sum = 0, sqSum = 0;
	const int totalPixels = m_nWidth * m_nHeight;

	// 计算均值和方差
	for (int y = 0; y < m_nHeight; ++y) {
		for (int x = 0; x < m_nWidth; ++x) {
			BYTE val = m_pDibBits[y * m_nWidthBytes + x];
			sum += val;
			sqSum += val * val;
		}
	}

	double mean = sum / totalPixels;
	double variance = (sqSum / totalPixels) - (mean * mean);
	return sqrt(variance);
}

//运动模糊
void CDib::MotionBlur(int length, double angle)
{
	if (!m_pDibBits) return;
	// 备份原始数据
	if (m_pOriginalBits == NULL) {
		m_pOriginalBits = new BYTE[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}
	int width = GetWidth();
	int height = GetHeight();

	if ((width & (width - 1)) != 0 || (height & (height - 1)) != 0) return;

	complex<double>* pComplex = new complex<double>[width * height];
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			BYTE pixel = m_pDibBits[y * m_nWidthBytes + x];
			pComplex[y * width + x] = complex<double>(pixel, 0);
			if ((x + y) % 2) pComplex[y * width + x] *= -1;
		}
	}

	// 行FFT
	for (int y = 0; y < height; ++y) {
		FFT(pComplex + y * width, width);
	}

	// 列FFT
	complex<double>* column = new complex<double>[height];
	for (int x = 0; x < width; ++x) {
		for (int y = 0; y < height; ++y) column[y] = pComplex[y * width + x];
		FFT(column, height);
		for (int y = 0; y < height; ++y) pComplex[y * width + x] = column[y];
	}
	delete[] column;

	// 应用运动模糊模型
	const double radians = angle * Pi / 180.0;
	const double cosTheta = cos(radians);
	const double sinTheta = sin(radians);
	const int centerX = width / 2;
	const int centerY = height / 2;

	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			double u = (x - centerX) / static_cast<double>(width);
			double v = (y - centerY) / static_cast<double>(height);
			double freqProjection = u * cosTheta + v * sinTheta;

			complex<double> H(1.0, 0.0);
			if (fabs(freqProjection) > 1e-6) {
				const double arg = Pi * length * freqProjection;
				H = complex<double>(sin(arg) / arg, 0) * exp(complex<double>(0, -arg));
			}
			pComplex[y * width + x] *= H;
		}
	}

	// 行IFFT
	for (int y = 0; y < height; ++y) {
		IFFT(pComplex + y * width, width);
		for (int x = 0; x < width; ++x) pComplex[y * width + x] /= width;
	}

	// 列IFFT
	column = new complex<double>[height];
	for (int x = 0; x < width; ++x) {
		for (int y = 0; y < height; ++y) column[y] = pComplex[y * width + x];
		IFFT(column, height);
		for (int y = 0; y < height; ++y)
			pComplex[y * width + x] = column[y] / static_cast<double>(height);
	}
	delete[] column;

	// 后处理
	double maxMag = 0;
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			if ((x + y) % 2) pComplex[y * width + x] *= -1;
			double mag = abs(pComplex[y * width + x]);
			if (mag > maxMag) maxMag = mag;
		}
	}

	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			double mag = abs(pComplex[y * width + x]);
			m_pDibBits[y * m_nWidthBytes + x] = static_cast<BYTE>(255 * mag / maxMag);
		}
	}

	delete[] pComplex;
}

// 周期噪声
void CDib::AddPeriodicNoise(double amplitude, double frequency, double angle, double phase) {
	if (!m_pDibBits) return;
	// 备份原始数据
	if (m_pOriginalBits == NULL) {
		m_pOriginalBits = new BYTE[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}
	// 计算频率分量
	double radians = angle * Pi / 180.0;
	double fx = frequency * cos(radians);
	double fy = frequency * sin(radians);

	// 遍历所有像素
	for (int y = 0; y < m_nHeight; ++y) {
		for (int x = 0; x < m_nWidth; ++x) {
			// 计算噪声值
			double noise = amplitude * sin(2 * Pi * (fx * x + fy * y) + phase);

			// 处理不同位深
			if (m_nBitCount == 8) { // 灰度图像
				BYTE* pPixel = m_pDibBits + y * m_nWidthBytes + x;
				int newVal = static_cast<int>(*pPixel + noise);
				*pPixel = clamp(newVal, 0, 255);
			}
			else if (m_nBitCount == 24) { // 彩色图像（所有通道叠加相同噪声）
				BYTE* pPixel = m_pDibBits + y * m_nWidthBytes + x * 3;
				for (int c = 0; c < 3; ++c) {
					int newVal = static_cast<int>(pPixel[c] + noise);
					pPixel[c] = clamp(newVal, 0, 255);
				}
			}
		}
	}
}

//子窗口弹出后需要扩大一下窗口才能更新图像
// 点击点击噪声点后同样扩大一下窗口可以观察陷波点
// 选择完成后点击确认即可查看滤波结果
// 可多次选择噪声点，一次选择多个噪声点
// 生成陷波滤波器
void CDib::GenerateNotchFilter(std::vector<CPoint> noisePoints, int radius) {
	const int width = GetWidth();
	const int height = GetHeight();
	const int centerX = width / 2;
	const int centerY = height / 2;

	for (auto& pt : noisePoints) {
		// 转换为以中心为原点的坐标
		int dx = pt.x - centerX;
		int dy = pt.y - centerY;

		// 清除噪声点及其共轭对称点
		for (int ky = -radius; ky <= radius; ++ky) {
			for (int kx = -radius; kx <= radius; ++kx) {
				// 噪声点坐标（中心坐标系）
				int x = (centerX + dx + kx + width) % width;
				int y = (centerY + dy + ky + height) % height;
				m_pFrequencyData[y * width + x] = 0;

				// 共轭对称点（绕中心对称）
				int symX = (width - x) % width;  // 直接取模避免负值
				int symY = (height - y) % height;
				m_pFrequencyData[symY * width + symX] = 0;
			}
		}
	}
}

// 显示频域幅度谱
void CDib::ShowFrequencySpectrum() {
	if (!m_pFrequencyData) {
		// 如果频域数据为空，重新计算频域数据
		FFT2D();
	}

	const int width = GetWidth();
	const int height = GetHeight();
	double maxMag = 1e-6;

	// 计算对数幅度
	for (int i = 0; i < width * height; i++) {
		double mag = log(1 + abs(m_pFrequencyData[i]) + 1e-6); // 增加偏移量避免数值问题
		if (mag > maxMag) maxMag = mag;
	}

	// 更新显示数据
	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			double mag = log(1 + abs(m_pFrequencyData[y * width + x]) + 1e-6);
			m_pDibBits[y * m_nWidthBytes + x] = (BYTE)(255 * mag / maxMag);
		}
	}
}

// 应用陷波滤波器
void CDib::ApplyNotchFilter() {
	if (!m_pFrequencyData || m_nWidth <= 0 || m_nHeight <= 0) return;
	// 备份原始数据
	if (m_pOriginalBits == NULL) {
		m_pOriginalBits = new BYTE[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}
	const int width = GetWidth();
	const int height = GetHeight();

	// 检查图像尺寸是否为2的幂
	if ((width & (width - 1)) || (height & (height - 1))) {
		AfxMessageBox(_T("Image dimensions must be powers of 2 for IFFT"));
		return;
	}

	// --- 执行逆FFT ---
	complex<double>* column = new complex<double>[height];

	// 行逆FFT
	for (int y = 0; y < height; y++) {
		IFFT(m_pFrequencyData + y * width, width);
	}

	// 列逆FFT
	for (int x = 0; x < width; x++) {
		for (int y = 0; y < height; y++) {
			column[y] = m_pFrequencyData[y * width + x];
		}
		IFFT(column, height);
		for (int y = 0; y < height; y++) {
			m_pFrequencyData[y * width + x] = column[y];
		}
	}
	delete[] column;

	// --- 反中心化处理 ---
	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			if ((x + y) % 2) {
				m_pFrequencyData[y * width + x] *= -1;  // 抵消FFT前的中心化
			}
		}
	}

	// --- 归一化并更新图像数据 ---
	double minVal = DBL_MAX, maxVal = -DBL_MAX;
	for (int i = 0; i < width * height; i++) {
		double real = m_pFrequencyData[i].real();
		real = fabs(real); // 取绝对值避免负值
		if (real < minVal) minVal = real;
		if (real > maxVal) maxVal = real;
	}
	double range = maxVal - minVal;
	if (range < 1e-6) range = 1;

	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			double real = fabs(m_pFrequencyData[y * width + x].real());
			double normalized = (real - minVal) / range * 255;
			m_pDibBits[y * m_nWidthBytes + x] = clamp(static_cast<int>(normalized), 0, 255);
		}
	}

	// --- 清理频域数据 ---
	if (m_pFrequencyData) {
		delete[] m_pFrequencyData;
		m_pFrequencyData = nullptr;  // 避免悬空指针
	}
}

// 约束最小二乘滤波器
void CDib::ConstrainedLeastSquaresFilter(double gamma, int motionLength, double motionAngle) {
	if (!m_pDibBits) return;
	// 备份原始数据
	if (m_pOriginalBits == NULL) {
		m_pOriginalBits = new BYTE[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}
	int width = GetWidth();
	int height = GetHeight();

	// 检查是否为2的幂次方
	if ((width & (width - 1)) || (height & (height - 1))) {
		AfxMessageBox(_T("Image dimensions must be powers of 2 for FFT"));
		return;
	}

	// Step 1: 将图像数据转换为频域
	complex<double>* pComplex = new complex<double>[width * height];
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			BYTE pixel = m_pDibBits[y * m_nWidthBytes + x];
			pComplex[y * width + x] = complex<double>(pixel, 0);
			if ((x + y) % 2) pComplex[y * width + x] *= -1; // 中心化
		}
	}

	// 执行FFT变换
	// 行FFT
	for (int y = 0; y < height; ++y) {
		FFT(pComplex + y * width, width);
	}
	// 列FFT
	complex<double>* column = new complex<double>[height];
	for (int x = 0; x < width; ++x) {
		for (int y = 0; y < height; ++y) {
			column[y] = pComplex[y * width + x];
		}
		FFT(column, height);
		for (int y = 0; y < height; ++y) {
			pComplex[y * width + x] = column[y];
		}
	}
	delete[] column;

	// Step 2: 生成运动模糊传递函数H
	complex<double>* H = new complex<double>[width * height];
	const double radians = motionAngle * Pi / 180.0;
	const double cosTheta = cos(radians);
	const double sinTheta = sin(radians);
	const int centerX = width / 2;
	const int centerY = height / 2;

	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			double u = (x - centerX) / static_cast<double>(width);
			double v = (y - centerY) / static_cast<double>(height);
			double freqProjection = u * cosTheta + v * sinTheta;

			complex<double> H_val(1.0, 0.0);
			if (fabs(freqProjection) > 1e-6 && motionLength > 0) {
				double arg = Pi * motionLength * freqProjection;
				H_val = complex<double>(sin(arg) / arg, 0.0) * exp(complex<double>(0, -arg));
			}
			H[y * width + x] = H_val;
		}
	}

	// Step 3: 生成拉普拉斯算子的频域响应P
	complex<double>* P = new complex<double>[width * height];
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			double u = (x - centerX) / static_cast<double>(width);
			double v = (y - centerY) / static_cast<double>(height);
			P[y * width + x] = -4 * Pi * Pi * (u * u + v * v);
		}
	}

	// Step 4: 构建滤波器并应用
	for (int i = 0; i < width * height; ++i) {
		complex<double> H_conj = conj(H[i]);
		double H_squared = norm(H[i]);
		double P_squared = norm(P[i]);
		complex<double> filter = H_conj / (H_squared + gamma * P_squared + 1e-10);
		pComplex[i] *= filter;
	}

	// Step 5: 执行逆FFT恢复图像
	// 行IFFT
	for (int y = 0; y < height; ++y) {
		IFFT(pComplex + y * width, width);
		for (int x = 0; x < width; ++x) {
			pComplex[y * width + x] /= width; // 归一化
		}
	}
	// 列IFFT
	column = new complex<double>[height];
	for (int x = 0; x < width; ++x) {
		for (int y = 0; y < height; ++y) {
			column[y] = pComplex[y * width + x];
		}
		IFFT(column, height);
		for (int y = 0; y < height; ++y) {
			pComplex[y * width + x] = column[y] / static_cast<double>(height);
		}
	}
	delete[] column;

	// 后处理：反中心化并归一化
	double maxMag = 0;
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			if ((x + y) % 2) pComplex[y * width + x] *= -1;
			double mag = abs(pComplex[y * width + x]);
			if (mag > maxMag) maxMag = mag;
		}
	}

	// 更新图像数据
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			double mag = abs(pComplex[y * width + x]);
			m_pDibBits[y * m_nWidthBytes + x] = static_cast<BYTE>(clamp(255 * mag / maxMag, 0.0, 255.0));
		}
	}

	// 清理内存
	delete[] pComplex;
	delete[] H;
	delete[] P;
}


//逆滤波
// 大气湍流模型的逆滤波
void CDib::InverseFilterAtmo(double d0, int order) {
	if (!m_pDibBits) return;

	int width = GetWidth();
	int height = GetHeight();

	if ((width & (width - 1)) || (height & (height - 1))) return;

	complex<double>* pComplex = new complex<double>[width * height];
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			BYTE pixel = m_pDibBits[y * m_nWidthBytes + x];
			pComplex[y * width + x] = complex<double>(pixel, 0);
			if ((x + y) % 2) pComplex[y * width + x] *= -1;
		}
	}

	// 行FFT
	for (int y = 0; y < height; ++y) FFT(pComplex + y * width, width);

	// 列FFT
	complex<double>* colBuf = new complex<double>[height];
	for (int x = 0; x < width; ++x) {
		for (int y = 0; y < height; ++y) colBuf[y] = pComplex[y * width + x];
		FFT(colBuf, height);
		for (int y = 0; y < height; ++y) pComplex[y * width + x] = colBuf[y];
	}
	delete[] colBuf;

	// 退化模型和正则化
	const double epsilon = 1e-3; // 增大正则化参数
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			double dx = x - width / 2;
			double dy = y - height / 2;
			double distSq = dx * dx + dy * dy;

			// 模糊传递函数
			double H = exp(-0.001 * pow(distSq, 5.0 / 6.0)); // 示例退化模型
			pComplex[y * width + x] *= conj(H) / (norm(H) + epsilon);
		}
	}

	// 行IFFT
	for (int y = 0; y < height; ++y) {
		IFFT(pComplex + y * width, width);
		for (int x = 0; x < width; ++x) pComplex[y * width + x] /= width;
	}

	// 列IFFT
	colBuf = new complex<double>[height];
	for (int x = 0; x < width; ++x) {
		for (int y = 0; y < height; ++y) colBuf[y] = pComplex[y * width + x];
		IFFT(colBuf, height);
		for (int y = 0; y < height; ++y)
			pComplex[y * width + x] = colBuf[y] / static_cast<double>(height);
	}
	delete[] colBuf;

	// 反中心化并归一化
	double maxMag = 0;
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			if ((x + y) % 2) pComplex[y * width + x] *= -1;
			maxMag = fmax(maxMag, abs(pComplex[y * width + x]));
		}
	}

	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			double mag = abs(pComplex[y * width + x]);
			m_pDibBits[y * m_nWidthBytes + x] = static_cast<BYTE>(255 * mag / maxMag);
		}
	}

	delete[] pComplex;
}

// 运动模糊的逆滤波
void CDib::InverseFilterMotion(double blur_length, int blur_angle) {
	if (!m_pDibBits) return;

	int width = GetWidth();
	int height = GetHeight();

	if ((width & (width - 1)) || (height & (height - 1))) return;

	complex<double>* pComplex = new complex<double>[width * height];
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			BYTE pixel = m_pDibBits[y * m_nWidthBytes + x];
			pComplex[y * width + x] = complex<double>(pixel, 0);
			if ((x + y) % 2) pComplex[y * width + x] *= -1;
		}
	}

	// 行FFT
	for (int y = 0; y < height; ++y) FFT(pComplex + y * width, width);

	// 列FFT
	complex<double>* colBuf = new complex<double>[height];
	for (int x = 0; x < width; ++x) {
		for (int y = 0; y < height; ++y) colBuf[y] = pComplex[y * width + x];
		FFT(colBuf, height);
		for (int y = 0; y < height; ++y) pComplex[y * width + x] = colBuf[y];
	}
	delete[] colBuf;

	// 运动模糊核心处理（与大气湍流独立）
	const double epsilon = 1e-5 * (1 + blur_length); // 运动模糊专用正则化
	const int centerX = width / 2, centerY = height / 2;
	const double theta = blur_angle * Pi / 180.0; // 角度参数转换

	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			// 计算归一化频率坐标
			double u = (x - centerX) / (double)width;
			double v = (y - centerY) / (double)height;

			// 运动模糊传递函数
			double freq_proj = u * cos(theta) + v * sin(theta); // 频率投影
			complex<double> H(1.0, 0.0);

			if (fabs(freq_proj) > 1e-6 && blur_length > 0) {
				const double real = sin(Pi * blur_length * freq_proj)
					/ (Pi * blur_length * freq_proj);
				const double phase = -Pi * blur_length * freq_proj;
				H = complex<double>(real * cos(phase), real * sin(phase));
			}

			// 运动模糊专用逆滤波公式
			double reg_term = epsilon * (1.0 + 10.0 * (u * u + v * v));
			pComplex[y * width + x] *= conj(H) / (norm(H) + reg_term);
		}
	}

	// 行IFFT
	for (int y = 0; y < height; ++y) {
		IFFT(pComplex + y * width, width);
		for (int x = 0; x < width; ++x) pComplex[y * width + x] /= width;
	}

	// 列IFFT
	colBuf = new complex<double>[height];
	for (int x = 0; x < width; ++x) {
		for (int y = 0; y < height; ++y) colBuf[y] = pComplex[y * width + x];
		IFFT(colBuf, height);
		for (int y = 0; y < height; ++y)
			pComplex[y * width + x] = colBuf[y] / static_cast<double>(height);
	}
	delete[] colBuf;

	// 反中心化并归一化
	double maxMag = 0;
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			if ((x + y) % 2) pComplex[y * width + x] *= -1;
			maxMag = fmax(maxMag, abs(pComplex[y * width + x]));
		}
	}

	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			double mag = abs(pComplex[y * width + x]);
			m_pDibBits[y * m_nWidthBytes + x] = static_cast<BYTE>(255 * mag / maxMag);
		}
	}

	delete[] pComplex;
}


void CDib::GenerateRGBOverlapImage(int nWidth, int nHeight) {
	if (!IsNull()) Destroy();

	// 创建图像
	Create(nWidth, nHeight, 24, 0);

	// 更新成员变量
	m_nWidth = nWidth;
	m_nHeight = nHeight;
	m_nBitCount = 24;
	m_nWidthBytes = abs(GetPitch());
	m_pDibBits = (unsigned char*)GetBits() + (m_nHeight - 1) * GetPitch();

	// 绘制黑色背景
	memset(m_pDibBits, 0, m_nHeight * m_nWidthBytes);

	// 圆的半径
	int radius = nWidth / 6;

	// 圆心位置
	int centerX = nWidth / 2;
	int centerY = nHeight / 2;

    // RGB原色圆心  
    int redX = centerX;  
       int redY = centerY + radius * 0.8; // 顶角，缩短边长  

       int greenX = centerX - radius * 0.8 * 0.866; // cos(120°) = -0.866  
       int greenY = centerY - radius * 0.8 * 0.5;   // sin(120°) = -0.5  

       int blueX = centerX + radius * 0.8 * 0.866; // cos(60°) = 0.866  
       int blueY = centerY - radius * 0.8 * 0.5;   // sin(60°) = -0.5

	// 绘制红色圆
	DrawCircle(redX, redY, radius, 255, 0, 0);

	// 绘制绿色圆
	DrawCircle(greenX, greenY, radius, 0, 255, 0);

	// 绘制蓝色圆
	DrawCircle(blueX, blueY, radius, 0, 0, 255);
}

void CDib::DrawCircle(int centerX, int centerY, int radius, BYTE r, BYTE g, BYTE b) {
	for (int y = -radius; y <= radius; y++) {
		for (int x = -radius; x <= radius; x++) {
			if (x * x + y * y <= radius * radius) {
				int drawX = centerX + x;
				int drawY = centerY + y;

				if (drawX >= 0 && drawX < m_nWidth && drawY >= 0 && drawY < m_nHeight) {
					BYTE* pixel = m_pDibBits + drawY * m_nWidthBytes + drawX * 3;

					// 叠加颜色值
					pixel[0] = clamp(pixel[0] + b, 0, 255); // Blue
					pixel[1] = clamp(pixel[1] + g, 0, 255); // Green
					pixel[2] = clamp(pixel[2] + r, 0, 255); // Red
				}
			}
		}
	}
}



//将RGB通道图像转为HSL图像
void CDib::ConvertRGBToHSL() {
	if (m_nBitCount != 24) {
		AfxMessageBox(_T("仅支持24位彩色图像转换为HSL！"));
		return;
	}

	for (int y = 0; y < m_nHeight; ++y) {
		for (int x = 0; x < m_nWidth; ++x) {
			BYTE* pixel = m_pDibBits + y * m_nWidthBytes + x * 3;
			BYTE blue = pixel[0];
			BYTE green = pixel[1];
			BYTE red = pixel[2];

			// 跳过黑色背景像素
			if (red == 0 && green == 0 && blue == 0) {
				continue;
			}

			// 将RGB值归一化到[0, 1]
			double r = red / 255.0;
			double g = green / 255.0;
			double b = blue / 255.0;

			// 计算亮度 I
			double l = (r + g + b) / 3.0;

			// 计算饱和度 S
			double minVal = min(r, min(g, b));
			double s = 1 - (3 * minVal / (r + g + b + 1e-6)); // 避免除以0

			// 计算色调 H
			double numerator = 0.5 * ((r - g) + (r - b));
			double denominator = sqrt((r - g) * (r - g) + (r - b) * (g - b));
			double theta = acos(numerator / (denominator + 1e-6)) * 180.0 / Pi; // 转为角度
			double h = (b <= g) ? theta : (360.0 - theta);


			// 将HSI值映射到[0, 255]
			BYTE hByte = static_cast<BYTE>(clamp(h / 360.0 * 255.0, 0.0, 255.0));
			BYTE sByte = static_cast<BYTE>(clamp(s * 255.0, 0.0, 255.0));
			BYTE lByte = static_cast<BYTE>(clamp(l * 255.0, 0.0, 255.0));

			// 将HSI值存储到R、G、B通道
			pixel[2] = hByte; // H通道
			pixel[1] = sByte; // S通道
			pixel[0] = lByte; // I通道
		}
	}
}


//观察HSI单通道图像
void CDib::ShowChannel(char channel) {
	if (m_nBitCount != 24) {
		AfxMessageBox(_T("仅支持24位彩色图像显示通道！"));
		return;
	}

	for (int y = 0; y < m_nHeight; ++y) {
		for (int x = 0; x < m_nWidth; ++x) {
			BYTE* pixel = m_pDibBits + y * m_nWidthBytes + x * 3;
			BYTE value = 0;

			switch (channel) {
			case 'H': // H通道存储在红色通道
				value = pixel[2];
				break;
			case 'S': // S通道存储在绿色通道
				value = pixel[1];
				break;
			case 'I': // I通道存储在蓝色通道
				value = pixel[0];
				break;
			default:
				AfxMessageBox(_T("无效的通道选择！请输入 'H', 'S' 或 'L'。"));
				return;
			}

			// 将通道值映射为灰度值
			pixel[0] = value; // 蓝色通道
			pixel[1] = value; // 绿色通道
			pixel[2] = value; // 红色通道
		}
	}
}

// 将HSI图像转换为RGB图像
void CDib::ConvertHSLToRGB() {
	if (m_nBitCount != 24) {
		AfxMessageBox(_T("仅支持24位彩色图像转换为RGB！"));
		return;
	}

	for (int y = 0; y < m_nHeight; ++y) {
		for (int x = 0; x < m_nWidth; ++x) {
			BYTE* pixel = m_pDibBits + y * m_nWidthBytes + x * 3;
			BYTE hByte = pixel[2]; // H 通道
			BYTE sByte = pixel[1]; // S 通道
			BYTE lByte = pixel[0]; // I 通道

			// 将 HSI 值归一化到 [0, 1]
			double h = hByte / 255.0 * 360.0; // 色调范围 [0, 360]
			double s = sByte / 255.0;         // 饱和度范围 [0, 1]
			double i = lByte / 255.0;         // 亮度范围 [0, 1]

			double r = 0, g = 0, b = 0;

			if (s == 0) {
				// 如果饱和度为 0，则为灰色
				r = g = b = i;
			}
			else {
				double z = 1 - fabs(fmod(h / 60.0, 2) - 1);
				double c = (3 * i * s) / (1 + z);
				double x = c * z;

				if (h >= 0 && h < 60) {
					r = c;
					g = x;
					b = 0;
				}
				else if (h >= 60 && h < 120) {
					r = x;
					g = c;
					b = 0;
				}
				else if (h >= 120 && h < 180) {
					r = 0;
					g = c;
					b = x;
				}
				else if (h >= 180 && h < 240) {
					r = 0;
					g = x;
					b = c;
				}
				else if (h >= 240 && h < 300) {
					r = x;
					g = 0;
					b = c;
				}
				else if (h >= 300 && h <= 360) {
					r = c;
					g = 0;
					b = x;
				}

				double m = i * (1 - s);
				r += m;
				g += m;
				b += m;
			}

			// 将 RGB 值映射到 [0, 255]
			pixel[2] = static_cast<BYTE>(clamp(r * 255.0, 0.0, 255.0)); // 红色通道
			pixel[1] = static_cast<BYTE>(clamp(g * 255.0, 0.0, 255.0)); // 绿色通道
			pixel[0] = static_cast<BYTE>(clamp(b * 255.0, 0.0, 255.0)); // 蓝色通道
		}
	}
}

void CDib::HistogramEqualizationForColorImage() {
	if (m_nBitCount != 24) {
		AfxMessageBox(_T("仅支持24位彩色图像进行直方图均衡化！"));
		return;
	}
	// 备份原始数据
	if (m_pOriginalBits == NULL) {
		m_pOriginalBits = new BYTE[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}
	// Step 1: 将RGB转换为HSI
	for (int y = 0; y < m_nHeight; ++y) {
		for (int x = 0; x < m_nWidth; ++x) {
			BYTE* pixel = m_pDibBits + y * m_nWidthBytes + x * 3;
			BYTE blue = pixel[0];
			BYTE green = pixel[1];
			BYTE red = pixel[2];

			// 将RGB值归一化到[0, 1]
			double r = red / 255.0;
			double g = green / 255.0;
			double b = blue / 255.0;

			// 计算亮度 I
			double l = (r + g + b) / 3.0;

			// 计算饱和度 S
			double minVal = min(r, min(g, b));
			double s = 1 - (3 * minVal / (r + g + b + 1e-6)); // 避免除以0

			// 计算色调 H
			double numerator = 0.5 * ((r - g) + (r - b));
			double denominator = sqrt((r - g) * (r - g) + (r - b) * (g - b));
			double theta = acos(numerator / (denominator + 1e-6)) * 180.0 / Pi; // 转为角度
			double h = (b <= g) ? theta : (360.0 - theta);

			// 将HSI值存储到R、G、B通道
			pixel[2] = static_cast<BYTE>(clamp(h / 360.0 * 255.0, 0.0, 255.0)); // H通道
			pixel[1] = static_cast<BYTE>(clamp(s * 255.0, 0.0, 255.0));         // S通道
			pixel[0] = static_cast<BYTE>(clamp(l * 255.0, 0.0, 255.0));         // I通道
		}
	}

	// Step 2: 对亮度通道（I）进行直方图均衡化
	BYTE* intensityChannel = new BYTE[m_nHeight * m_nWidth];
	for (int y = 0; y < m_nHeight; ++y) {
		for (int x = 0; x < m_nWidth; ++x) {
			BYTE* pixel = m_pDibBits + y * m_nWidthBytes + x * 3;
			intensityChannel[y * m_nWidth + x] = pixel[0]; // 提取I通道
		}
	}

	// 计算直方图
	int histogram[256] = { 0 };
	for (int i = 0; i < m_nHeight * m_nWidth; ++i) {
		histogram[intensityChannel[i]]++;
	}

	// 计算累积分布函数（CDF）
	int cdf[256] = { 0 };
	cdf[0] = histogram[0];
	for (int i = 1; i < 256; ++i) {
		cdf[i] = cdf[i - 1] + histogram[i];
	}

	// 归一化映射
	int totalPixels = m_nHeight * m_nWidth;
	BYTE map[256];
	for (int i = 0; i < 256; ++i) {
		map[i] = static_cast<BYTE>(clamp((cdf[i] - cdf[0]) * 255.0 / (totalPixels - cdf[0]), 0.0, 255.0));
	}

	// 应用映射到I通道
	for (int i = 0; i < m_nHeight * m_nWidth; ++i) {
		intensityChannel[i] = map[intensityChannel[i]];
	}

	// 更新I通道
	for (int y = 0; y < m_nHeight; ++y) {
		for (int x = 0; x < m_nWidth; ++x) {
			BYTE* pixel = m_pDibBits + y * m_nWidthBytes + x * 3;
			pixel[0] = intensityChannel[y * m_nWidth + x]; // 更新I通道
		}
	}

	delete[] intensityChannel;

	// Step 3: 提升饱和度（S）
	for (int y = 0; y < m_nHeight; ++y) {
		for (int x = 0; x < m_nWidth; ++x) {
			BYTE* pixel = m_pDibBits + y * m_nWidthBytes + x * 3;
			pixel[1] = static_cast<BYTE>(clamp(pixel[1] * 1.2, 0.0, 255.0)); // 提升饱和度
		}
	}

	// Step 4: 将HSI转换回RGB
	for (int y = 0; y < m_nHeight; ++y) {
		for (int x = 0; x < m_nWidth; ++x) {
			BYTE* pixel = m_pDibBits + y * m_nWidthBytes + x * 3;
			BYTE hByte = pixel[2]; // H 通道
			BYTE sByte = pixel[1]; // S 通道
			BYTE lByte = pixel[0]; // I 通道

			// 将 HSI 值归一化到 [0, 1]
			double h = hByte / 255.0 * 360.0; // 色调范围 [0, 360]
			double s = sByte / 255.0;         // 饱和度范围 [0, 1]
			double i = lByte / 255.0;         // 亮度范围 [0, 1]

			double r = 0, g = 0, b = 0;

			if (s == 0) {
				// 如果饱和度为 0，则为灰色
				r = g = b = i;
			}
			else {
				double z = 1 - fabs(fmod(h / 60.0, 2) - 1);
				double c = (3 * i * s) / (1 + z);
				double x = c * z;

				if (h >= 0 && h < 60) {
					r = c;
					g = x;
					b = 0;
				}
				else if (h >= 60 && h < 120) {
					r = x;
					g = c;
					b = 0;
				}
				else if (h >= 120 && h < 180) {
					r = 0;
					g = c;
					b = x;
				}
				else if (h >= 180 && h < 240) {
					r = 0;
					g = x;
					b = c;
				}
				else if (h >= 240 && h < 300) {
					r = x;
					g = 0;
					b = c;
				}
				else if (h >= 300 && h <= 360) {
					r = c;
					g = 0;
					b = x;
				}

				double m = i * (1 - s);
				r += m;
				g += m;
				b += m;
			}

			// 将 RGB 值映射到 [0, 255]
			pixel[2] = static_cast<BYTE>(clamp(r * 255.0, 0.0, 255.0)); // 红色通道
			pixel[1] = static_cast<BYTE>(clamp(g * 255.0, 0.0, 255.0)); // 绿色通道
			pixel[0] = static_cast<BYTE>(clamp(b * 255.0, 0.0, 255.0)); // 蓝色通道
		}
	}
}

// 图像退化(大气湍流) - 仅针对24位RGB彩色图像，k=0.0025
void CDib::DegradeImageForRGB()
{
	if (!m_pDibBits || m_nBitCount != 24) return;

	// 备份原始数据
	if (m_pOriginalBits == NULL) {
		m_pOriginalBits = new BYTE[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}

	int width = m_nWidth;
	int height = m_nHeight;

	// 仅处理尺寸为2的幂的图像
	if ((width & (width - 1)) != 0 || (height & (height - 1)) != 0) return;

	// 创建复数数组并中心化
	complex<double>* pComplexR = new complex<double>[width * height];
	complex<double>* pComplexG = new complex<double>[width * height];
	complex<double>* pComplexB = new complex<double>[width * height];

	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			BYTE* pixel = m_pOriginalBits + y * m_nWidthBytes + x * 3;
			pComplexR[y * width + x] = complex<double>(pixel[2], 0); // Red
			pComplexG[y * width + x] = complex<double>(pixel[1], 0); // Green
			pComplexB[y * width + x] = complex<double>(pixel[0], 0); // Blue

			if ((x + y) % 2) {
				pComplexR[y * width + x] *= -1;
				pComplexG[y * width + x] *= -1;
				pComplexB[y * width + x] *= -1;
			}
		}
	}

	// 行FFT
	for (int y = 0; y < height; ++y) {
		FFT(pComplexR + y * width, width);
		FFT(pComplexG + y * width, width);
		FFT(pComplexB + y * width, width);
	}

	// 列FFT
	complex<double>* column = new complex<double>[height];
	for (int x = 0; x < width; ++x) {
		for (int y = 0; y < height; ++y) {
			column[y] = pComplexR[y * width + x];
		}
		FFT(column, height);
		for (int y = 0; y < height; ++y) {
			pComplexR[y * width + x] = column[y];
		}

		for (int y = 0; y < height; ++y) {
			column[y] = pComplexG[y * width + x];
		}
		FFT(column, height);
		for (int y = 0; y < height; ++y) {
			pComplexG[y * width + x] = column[y];
		}

		for (int y = 0; y < height; ++y) {
			column[y] = pComplexB[y * width + x];
		}
		FFT(column, height);
		for (int y = 0; y < height; ++y) {
			pComplexB[y * width + x] = column[y];
		}
	}
	delete[] column;

	// 应用大气湍流模型（k=0.0025，指数5/6）
	const double k = 0.0025;
	int centerX = width / 2;
	int centerY = height / 2;
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			double dx = x - centerX;
			double dy = y - centerY;
			double distSq = dx * dx + dy * dy;
			double H = exp(-k * pow(distSq, 5.0 / 6.0));

			pComplexR[y * width + x] *= H;
			pComplexG[y * width + x] *= H;
			pComplexB[y * width + x] *= H;
		}
	}

	// 行IFFT并归一化
	for (int y = 0; y < height; ++y) {
		IFFT(pComplexR + y * width, width);
		IFFT(pComplexG + y * width, width);
		IFFT(pComplexB + y * width, width);
		for (int x = 0; x < width; ++x) {
			pComplexR[y * width + x] /= width;
			pComplexG[y * width + x] /= width;
			pComplexB[y * width + x] /= width;
		}
	}

	// 列IFFT并归一化
	column = new complex<double>[height];
	for (int x = 0; x < width; ++x) {
		for (int y = 0; y < height; ++y) {
			column[y] = pComplexR[y * width + x];
		}
		IFFT(column, height);
		for (int y = 0; y < height; ++y) {
			pComplexR[y * width + x] = column[y] / static_cast<double>(height);
		}

		for (int y = 0; y < height; ++y) {
			column[y] = pComplexG[y * width + x];
		}
		IFFT(column, height);
		for (int y = 0; y < height; ++y) {
			pComplexG[y * width + x] = column[y] / static_cast<double>(height);
		}

		for (int y = 0; y < height; ++y) {
			column[y] = pComplexB[y * width + x];
		}
		IFFT(column, height);
		for (int y = 0; y < height; ++y) {
			pComplexB[y * width + x] = column[y] / static_cast<double>(height);
		}
	}
	delete[] column;

	// 反中心化并计算幅度
	double maxMagR = 0, maxMagG = 0, maxMagB = 0;
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			if ((x + y) % 2) {
				pComplexR[y * width + x] *= -1;
				pComplexG[y * width + x] *= -1;
				pComplexB[y * width + x] *= -1;
			}
			maxMagR = max(maxMagR, abs(pComplexR[y * width + x]));
			maxMagG = max(maxMagG, abs(pComplexG[y * width + x]));
			maxMagB = max(maxMagB, abs(pComplexB[y * width + x]));
		}
	}

	// 更新图像数据
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			BYTE* pixel = m_pDibBits + y * m_nWidthBytes + x * 3;
			pixel[2] = static_cast<BYTE>(255 * abs(pComplexR[y * width + x]) / maxMagR); // Red
			pixel[1] = static_cast<BYTE>(255 * abs(pComplexG[y * width + x]) / maxMagG); // Green
			pixel[0] = static_cast<BYTE>(255 * abs(pComplexB[y * width + x]) / maxMagB); // Blue
		}
	}

	delete[] pComplexR;
	delete[] pComplexG;
	delete[] pComplexB;
}

void CDib::WienerFilterForRGB(double K) {
	if (!m_pDibBits || m_nBitCount != 24) return;
	if (m_pOriginalBits == NULL) {
		m_pOriginalBits = new BYTE[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}
	int width = GetWidth();
	int height = GetHeight();

	
	// 为RGB通道分配复数数组
	std::complex<double>* pComplexR = new std::complex<double>[width * height];
	std::complex<double>* pComplexG = new std::complex<double>[width * height];
	std::complex<double>* pComplexB = new std::complex<double>[width * height];

	// Step 1: 中心化预处理
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			BYTE* pixel = m_pDibBits + y * m_nWidthBytes + x * 3;
			// 中心化：乘以 (-1)^(x+y)
			double sign = ((x + y) % 2) ? -1.0 : 1.0;
			pComplexR[y * width + x] = std::complex<double>(pixel[2] * sign, 0); // R
			pComplexG[y * width + x] = std::complex<double>(pixel[1] * sign, 0); // G
			pComplexB[y * width + x] = std::complex<double>(pixel[0] * sign, 0); // B
		}
	}

	// Step 2: 行方向FFT
	for (int y = 0; y < height; ++y) {
		FFT(pComplexR + y * width, width);
		FFT(pComplexG + y * width, width);
		FFT(pComplexB + y * width, width);
	}

	// Step 3: 列方向FFT
	std::complex<double>* column = new std::complex<double>[height];
	for (int x = 0; x < width; ++x) {
		// 处理R通道
		for (int y = 0; y < height; ++y) column[y] = pComplexR[y * width + x];
		FFT(column, height);
		for (int y = 0; y < height; ++y) pComplexR[y * width + x] = column[y];

		// 处理G通道
		for (int y = 0; y < height; ++y) column[y] = pComplexG[y * width + x];
		FFT(column, height);
		for (int y = 0; y < height; ++y) pComplexG[y * width + x] = column[y];

		// 处理B通道
		for (int y = 0; y < height; ++y) column[y] = pComplexB[y * width + x];
		FFT(column, height);
		for (int y = 0; y < height; ++y) pComplexB[y * width + x] = column[y];
	}
	delete[] column;

	// Step 4: 计算维纳滤波器参数
	const double degrade_k = 0.0025; // 湍流退化参数
	const double noise_sigma = 15.0; // 噪声标准差
	const double Snn = noise_sigma * noise_sigma; // 噪声功率

	// 手动设定K = Snn/Sxx（此处假设K已正确设置，实际需根据图像计算Sxx）
	int centerX = width / 2, centerY = height / 2;

	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			double dx = x - centerX, dy = y - centerY;
			double distSq = dx * dx + dy * dy;

			// 大气湍流退化模型
			double H_real = exp(-degrade_k * pow(distSq, 5.0 / 6.0));
			std::complex<double> H(H_real, 0.0);

			// 维纳滤波公式修正：H_conj/(|H|² + K)
			double H_mag_sq = std::norm(H);
			std::complex<double> wiener_factor = std::conj(H) / (H_mag_sq + K);

			// 应用滤波器
			pComplexR[y * width + x] *= wiener_factor;
			pComplexG[y * width + x] *= wiener_factor;
			pComplexB[y * width + x] *= wiener_factor;
		}
	}

	// Step 5: 行方向IFFT
	for (int y = 0; y < height; ++y) {
		IFFT(pComplexR + y * width, width);
		IFFT(pComplexG + y * width, width);
		IFFT(pComplexB + y * width, width);
		// 归一化
		for (int x = 0; x < width; ++x) {
			pComplexR[y * width + x] /= width;
			pComplexG[y * width + x] /= width;
			pComplexB[y * width + x] /= width;
		}
	}

	// Step 6: 列方向IFFT
	column = new std::complex<double>[height];
	for (int x = 0; x < width; ++x) {
		// 处理R通道
		for (int y = 0; y < height; ++y) column[y] = pComplexR[y * width + x];
		IFFT(column, height);
		for (int y = 0; y < height; ++y)
			pComplexR[y * width + x] = column[y] / static_cast<double>(height);


		// 处理G通道
		for (int y = 0; y < height; ++y) column[y] = pComplexG[y * width + x];
		IFFT(column, height);
		for (int y = 0; y < height; ++y)
			pComplexG[y * width + x] = column[y] / static_cast<double>(height);


		// 处理B通道
		for (int y = 0; y < height; ++y) column[y] = pComplexB[y * width + x];
		IFFT(column, height);
		for (int y = 0; y < height; ++y)
			pComplexB[y * width + x] = column[y] / static_cast<double>(height);

	}
	delete[] column;

	// Step 7: 反中心化并更新像素数据
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			// 反中心化：再次乘以 (-1)^(x+y)
			double sign = ((x + y) % 2) ? -1.0 : 1.0;
			pComplexR[y * width + x] *= sign;
			pComplexG[y * width + x] *= sign;
			pComplexB[y * width + x] *= sign;

			// 提取实部并钳制到[0,255]
			BYTE* pixel = m_pDibBits + y * m_nWidthBytes + x * 3;

			double realR = clamp(pComplexR[y * width + x].real(), 0.0, 255.0);
			double realG = clamp(pComplexG[y * width + x].real(), 0.0, 255.0);
			double realB = clamp(pComplexB[y * width + x].real(), 0.0, 255.0);

			pixel[2] = static_cast<BYTE>(realR); // R
			pixel[1] = static_cast<BYTE>(realG); // G
			pixel[0] = static_cast<BYTE>(realB); // B
		}
	}

	delete[] pComplexR;
	delete[] pComplexG;
	delete[] pComplexB;
}

//二值化
void CDib::BinarizeByIntensity() {
	if (!m_pDibBits) return;
	// 备份原始数据
	if (m_pOriginalBits == NULL) {
		m_pOriginalBits = new BYTE[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}
	// 仅支持24位彩色图像
	if (m_nBitCount != 24) {
		AfxMessageBox(_T("仅支持24位彩色图像进行二值化处理！"));
		return;
	}

	for (int y = 0; y < m_nHeight; ++y) {
		for (int x = 0; x < m_nWidth; ++x) {
			BYTE* pixel = m_pDibBits + y * m_nWidthBytes + x * 3;

			// 计算 I 通道值
			int intensity = (pixel[0] + pixel[1] + pixel[2]) / 3;

			// 根据阈值进行二值化
			BYTE binaryValue = (intensity >= 218) ? 255 : 0;

			// 将二值化结果应用到 R、G、B 通道
			pixel[0] = binaryValue; // Blue
			pixel[1] = binaryValue; // Green
			pixel[2] = binaryValue; // Red
		}
	}
}

//求补
void CDib::ComplementBinaryImage() {
	if (!m_pDibBits) return;
	// 备份原始数据
	if (m_pOriginalBits == NULL) {
		m_pOriginalBits = new BYTE[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}
	// 仅支持24位彩色图像
	if (m_nBitCount != 24) {
		AfxMessageBox(_T("仅支持24位彩色图像进行求补处理！"));
		return;
	}

	for (int y = 0; y < m_nHeight; ++y) {
		for (int x = 0; x < m_nWidth; ++x) {
			BYTE* pixel = m_pDibBits + y * m_nWidthBytes + x * 3;

			// 求补：将像素值从 255 变为 0，或从 0 变为 255
			pixel[0] = 255 - pixel[0]; // Blue
			pixel[1] = 255 - pixel[1]; // Green
			pixel[2] = 255 - pixel[2]; // Red
		}
	}
}

//腐蚀
void CDib::Erode() {
	if (!m_pDibBits) return;

	// 备份原始数据
	if (m_pOriginalBits == NULL) {
		m_pOriginalBits = new BYTE[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}

	// 仅支持24位彩色图像
	if (m_nBitCount != 24) {
		AfxMessageBox(_T("仅支持24位彩色图像进行腐蚀操作！"));
		return;
	}

	// 创建一个临时缓冲区存储腐蚀结果
	BYTE* tempBuffer = new BYTE[m_nHeight * m_nWidthBytes];
	memcpy(tempBuffer, m_pDibBits, m_nHeight * m_nWidthBytes);

	// 定义结构元素的半径（3x3结构元素）
	const int radius = 1;

	for (int y = 0; y < m_nHeight; ++y) {
		for (int x = 0; x < m_nWidth; ++x) {
			bool erodePixel = false;

			// 遍历结构元素
			for (int dy = -radius; dy <= radius; ++dy) {
				for (int dx = -radius; dx <= radius; ++dx) {
					int ny = clamp(y + dy, 0, m_nHeight - 1); // 边界处理
					int nx = clamp(x + dx, 0, m_nWidth - 1);  // 边界处理

					BYTE* neighborPixel = m_pDibBits + ny * m_nWidthBytes + nx * 3;

					// 如果邻域中有黑色像素，则当前像素也变为黑色
					if (neighborPixel[0] == 0 && neighborPixel[1] == 0 && neighborPixel[2] == 0) {
						erodePixel = true;
						break;
					}
				}
				if (erodePixel) break;
			}

			// 更新临时缓冲区中的像素值
			BYTE* currentPixel = tempBuffer + y * m_nWidthBytes + x * 3;
			if (erodePixel) {
				currentPixel[0] = 0; // Blue
				currentPixel[1] = 0; // Green
				currentPixel[2] = 0; // Red
			}
			else {
				currentPixel[0] = 255; // Blue
				currentPixel[1] = 255; // Green
				currentPixel[2] = 255; // Red
			}
		}
	}

	// 将腐蚀结果写回原图像数据
	memcpy(m_pDibBits, tempBuffer, m_nHeight * m_nWidthBytes);
	delete[] tempBuffer;
}


//膨胀
void CDib::Dilate() {
	if (!m_pDibBits) return;
	// 备份原始数据
	if (m_pOriginalBits == NULL) {
		m_pOriginalBits = new BYTE[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}
	// 仅支持24位彩色图像
	if (m_nBitCount != 24) {
		AfxMessageBox(_T("仅支持24位彩色图像进行膨胀操作！"));
		return;
	}

	// 创建一个临时缓冲区存储膨胀结果
	BYTE* tempBuffer = new BYTE[m_nHeight * m_nWidthBytes];
	memcpy(tempBuffer, m_pDibBits, m_nHeight * m_nWidthBytes);

	// 定义结构元素的半径（3x3结构元素）
	const int radius = 1;

	for (int y = radius; y < m_nHeight - radius; ++y) {
		for (int x = radius; x < m_nWidth - radius; ++x) {
			bool dilatePixel = false;

			// 遍历结构元素
			for (int dy = -radius; dy <= radius; ++dy) {
				for (int dx = -radius; dx <= radius; ++dx) {
					BYTE* neighborPixel = m_pDibBits + (y + dy) * m_nWidthBytes + (x + dx) * 3;

					// 如果邻域中有白色像素，则当前像素也变为白色
					if (neighborPixel[0] == 255 && neighborPixel[1] == 255 && neighborPixel[2] == 255) {
						dilatePixel = true;
						break;
					}
				}
				if (dilatePixel) break;
			}

			// 更新临时缓冲区中的像素值
			BYTE* currentPixel = tempBuffer + y * m_nWidthBytes + x * 3;
			if (dilatePixel) {
				currentPixel[0] = 255; // Blue
				currentPixel[1] = 255; // Green
				currentPixel[2] = 255; // Red
			}
			else {
				currentPixel[0] = 0; // Blue
				currentPixel[1] = 0; // Green
				currentPixel[2] = 0; // Red
			}
		}
	}

	// 将膨胀结果写回原图像数据
	memcpy(m_pDibBits, tempBuffer, m_nHeight * m_nWidthBytes);
	delete[] tempBuffer;
}

//填洞
#include <queue>
void CDib::FillHole() {
	if (!m_pDibBits) return;
	// 备份原始数据
	if (m_pOriginalBits == NULL) {
		m_pOriginalBits = new BYTE[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}
	// 仅支持24位彩色图像
	if (m_nBitCount != 24) {
		AfxMessageBox(_T("仅支持24位彩色图像进行填洞处理！"));
		return;
	}

	// 创建一个临时缓冲区存储标记结果
	BYTE* tempBuffer = new BYTE[m_nHeight * m_nWidthBytes];
	memcpy(tempBuffer, m_pDibBits, m_nHeight * m_nWidthBytes);

	// 定义边界标记
	const BYTE BACKGROUND = 0; // 黑色
	const BYTE FOREGROUND = 255; // 白色
	const BYTE TEMP_MARK = 128; // 临时标记

	// 标记边界上的孔洞
	for (int y = 0; y < m_nHeight; ++y) {
		for (int x = 0; x < m_nWidth; ++x) {
			if (y == 0 || y == m_nHeight - 1 || x == 0 || x == m_nWidth - 1) {
				BYTE* pixel = tempBuffer + y * m_nWidthBytes + x * 3;
				if (pixel[0] == BACKGROUND && pixel[1] == BACKGROUND && pixel[2] == BACKGROUND) {
					FloodFill(tempBuffer, x, y, TEMP_MARK);
				}
			}
		}
	}

	// 填充孔洞
	for (int y = 0; y < m_nHeight; ++y) {
		for (int x = 0; x < m_nWidth; ++x) {
			BYTE* pixel = tempBuffer + y * m_nWidthBytes + x * 3;
			if (pixel[0] == BACKGROUND && pixel[1] == BACKGROUND && pixel[2] == BACKGROUND) {
				// 填充为白色
				pixel[0] = FOREGROUND;
				pixel[1] = FOREGROUND;
				pixel[2] = FOREGROUND;
			}
			else if (pixel[0] == TEMP_MARK && pixel[1] == TEMP_MARK && pixel[2] == TEMP_MARK) {
				// 恢复为黑色
				pixel[0] = BACKGROUND;
				pixel[1] = BACKGROUND;
				pixel[2] = BACKGROUND;
			}
		}
	}

	// 将填洞结果写回原图像数据
	memcpy(m_pDibBits, tempBuffer, m_nHeight * m_nWidthBytes);
	delete[] tempBuffer;
}

void CDib::FloodFill(BYTE* buffer, int x, int y, BYTE fillValue) {  
const int dx[] = { -1, 1, 0, 0 };  
const int dy[] = { 0, 0, -1, 1 };  

std::queue<std::pair<int, int>> q;  
q.push(std::make_pair(x, y));  

while (!q.empty()) {  
	std::pair<int, int> current = q.front();  
	int cx = current.first;  
	int cy = current.second;  
	q.pop();  

	BYTE* pixel = buffer + cy * m_nWidthBytes + cx * 3;  
	if (pixel[0] == 0 && pixel[1] == 0 && pixel[2] == 0) {  
		// 标记为填充值  
		pixel[0] = fillValue;  
		pixel[1] = fillValue;  
		pixel[2] = fillValue;  

		// 检查四邻域  
		for (int i = 0; i < 4; ++i) {  
			int nx = cx + dx[i];  
			int ny = cy + dy[i];  
			if (nx >= 0 && nx < m_nWidth && ny >= 0 && ny < m_nHeight) {  
				q.push(std::make_pair(nx, ny));  
			}  
		}  
	}  
}  
}

//轮廓
void CDib::ExtractContours() {
	if (!m_pDibBits) return;
	// 备份原始数据
	if (m_pOriginalBits == NULL) {
		m_pOriginalBits = new BYTE[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}
	// 仅支持24位彩色图像
	if (m_nBitCount != 24) {
		AfxMessageBox(_T("仅支持24位彩色图像进行轮廓提取！"));
		return;
	}

	// 创建一个临时缓冲区存储轮廓提取结果
	BYTE* tempBuffer = new BYTE[m_nHeight * m_nWidthBytes];
	memset(tempBuffer, 0, m_nHeight * m_nWidthBytes);

	// Sobel 算子
	const int sobelX[3][3] = {
		{-1, 0, 1},
		{-2, 0, 2},
		{-1, 0, 1}
	};
	const int sobelY[3][3] = {
		{-1, -2, -1},
		{ 0,  0,  0},
		{ 1,  2,  1}
	};

	for (int y = 1; y < m_nHeight - 1; ++y) {
		for (int x = 1; x < m_nWidth - 1; ++x) {
			int gx = 0, gy = 0;

			// 遍历 3x3 邻域
			for (int dy = -1; dy <= 1; ++dy) {
				for (int dx = -1; dx <= 1; ++dx) {
					BYTE* pixel = m_pDibBits + (y + dy) * m_nWidthBytes + (x + dx) * 3;

					// 使用灰度值计算梯度
					int gray = (pixel[0] + pixel[1] + pixel[2]) / 3;
					gx += gray * sobelX[dy + 1][dx + 1];
					gy += gray * sobelY[dy + 1][dx + 1];
				}
			}

			// 计算梯度幅值
			int magnitude = static_cast<int>(sqrt(gx * gx + gy * gy));
			magnitude = clamp(magnitude, 0, 255);

			// 将结果存储到临时缓冲区
			BYTE* resultPixel = tempBuffer + y * m_nWidthBytes + x * 3;
			resultPixel[0] = resultPixel[1] = resultPixel[2] = static_cast<BYTE>(magnitude);
		}
	}

	// 将轮廓提取结果写回原图像数据
	memcpy(m_pDibBits, tempBuffer, m_nHeight * m_nWidthBytes);
	delete[] tempBuffer;
}

//描边
void CDib::Outline() {
	// 备份原始数据
	if (m_pOriginalBits == NULL) {
		m_pOriginalBits = new BYTE[m_nHeight * m_nWidthBytes];
		memcpy(m_pOriginalBits, m_pDibBits, m_nHeight * m_nWidthBytes);
	}
	if (!m_pDibBits || !m_pOriginalBits) {
		AfxMessageBox(_T("轮廓数据或原图数据不存在！"));
		return;
	}

	if (m_nBitCount != 24) {
		AfxMessageBox(_T("仅支持24位彩色图像进行描边！"));
		return;
	}

	// 创建临时缓冲区存储原图备份
	BYTE* tempOriginal = new BYTE[m_nHeight * m_nWidthBytes];
	memcpy(tempOriginal, m_pOriginalBits, m_nHeight * m_nWidthBytes);

	// 将轮廓叠加到原图备份
	for (int y = 0; y < m_nHeight; ++y) {
		for (int x = 0; x < m_nWidth; ++x) {
			BYTE* contourPixel = m_pDibBits + y * m_nWidthBytes + x * 3;
			BYTE* originalPixel = tempOriginal + y * m_nWidthBytes + x * 3;

			// 轮廓像素为白色（255, 255, 255）
			if (contourPixel[0] == 255 && contourPixel[1] == 255 && contourPixel[2] == 255) {
				// 在原图上绘制红色轮廓（BGR格式）
				originalPixel[0] = 0;   // Blue
				originalPixel[1] = 0;   // Green
				originalPixel[2] = 255; // Red
			}
		}
	}

	// 将结果写回当前图像
	memcpy(m_pDibBits, tempOriginal, m_nHeight * m_nWidthBytes);
	delete[] tempOriginal;
}

