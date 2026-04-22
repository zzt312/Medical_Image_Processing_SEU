
//Dib.h
#pragma once
#include "atlimage.h"
#include <windows.h>
#include <complex>
#include <mutex>
#include <vector>
using namespace std;

#define  MAX_SIZE 1000
const int Smoth_Kernel[9] = {1,1,1,1,1,1,1,1,1};
const int Laplace_Kernel[9] = { 0,-1,0,-1,4,-1,0,-1,0 };
const int Sobel_X_Kernel[9] = { -1,0,1,-2,0,2,-1,0,1 };
const int Sobel_Y_Kernel[9] = { -1,-2,-1,0,0,0,1,2,1 };
const int Sharpen_Kernel[9] = { 0,-1,0,-1,5,-1,0,-1,0 };

#define Pi 3.1415926535897932354626
#define Ei 2.71828

class CDib :
	public CImage
{
public:
	CDib(void);
	CDib(CDib &Dib);
	~CDib(void);
	CString GetImageInfo() const;
public:
	enum chan_color {chan_red=1,chan_green,chan_blue,chan_black};
	enum HSIChannel{HUE=0,SATURATION,INTENSITY};
	complex<double>* m_pFrequencyData = nullptr;  // 频域数据存储
	long m_nWidth;
	long m_nHeight;
	int m_nWidthBytes;
	int m_nBitCount;
	unsigned char* m_pDibBits;
public:
	void LoadFile(LPCTSTR lpszPathName);
    void ConvertToColor(const std::string& color);
	void RestoreColor();
	void LinearTransform();
	void RestoreLinearTransform(); 
	void Invert();
	void BitPlaneSlicing(int plane);       // 位平面分解
	void RestoreBitPlanes();               // 恢复位平面
	void HistogramEqualization();
	void RestoreAll();
	void Smoothing();
	void LaplaceTransform();
	void LaplaceEnhance();
	// 高斯模糊接口
	void GaussianSmooth(float sigma); // 原单线程版本
	void GaussianBlur_MultiThread(float sigma);  // 多线程优化版本
	//sobel
	void SobelGradientMagnitude();
	void SobelGradientDirection();
	// CLAHE
	void CLAHE(int tileSize, float clipLimit);
	// FFT
	void FFT(complex<double>* pComplex, int nLength);
	void IFFT(complex<double>* pComplex, int nLength);
	void FFT2D();
	void IFFT2D();
	//频域图像处理
	void GenerateCenterWhiteBlock(int nWidth, int nHeight, int bpp);
	//理想滤波
	void IdealHighPassFilter(double d0);
	void ApplyIdealFilter(double d0, bool isLowPass);
	void IdealLowPassFilter(double d0);
	// 几何变换
	void GeometricTransform(const std::string& operation, float param);
	//高斯滤波
	void GaussianLowPassFilter(double sigma);
	void GaussianHighPassFilter(double sigma);
	void ApplyGaussianFilter(double sigma, bool isLowPass);
	//巴特沃斯滤波
	void ButterworthLowPassFilter(double d0, int order);
	void ButterworthHighPassFilter(double d0, int order);
	void ApplyButterworthFilter(double d0, int order, bool isLowPass);
	//频域变换
	void SobelFrequencyDomain();
	void LaplaceFrequencyDomain();
	//噪声
	void AddGaussianNoise(double mean, double stddev);
	void AddSaltAndPepperNoise(double prob);
	void GenerateNoiseModelTestImage(int width, int height, int bpp);
	//中值滤波
	void MedianFilter(int maxWindowSize);
	//图像退化（大气湍流模型，中等湍流，k=0.001）
	void DegradeImage();
	//维纳滤波器
	void WienerFilter(double k);
	//自适应滤波器去除高斯噪声
	void AdaptiveGaussianFilter(float sigma, int searchWindow, int patchSize);
	double CalculateGlobalNoiseSigma();
	//图像退化（运动模糊模型）
	void MotionBlur(int length, double angle);
	//周期噪声
	void AddPeriodicNoise(double amplitude, double frequency, double angle, double phase=0.0);
	//频域陷波滤波器
	void GenerateNotchFilter(std::vector<CPoint> noisePoints, int radius = 5);
	void ShowFrequencySpectrum();
	void ApplyNotchFilter();

	std::vector<CPoint> m_noisePoints; // 存储噪声点坐标
	bool m_bSpectrumCentered;          // 频谱是否中心化

	// 约束最小二乘滤波器
	void ConstrainedLeastSquaresFilter(double gamma, int motionLength, double motionAngle);
	//逆滤波
	void InverseFilterAtmo(double d0, int order);
	void InverseFilterMotion(double blur_length, int blur_angle);
	void DrawCircle(int centerX, int centerY, int radius, BYTE r, BYTE g, BYTE b);
	void ConvertRGBToHSL();
	void ShowChannel(char channel);
	void ConvertHSLToRGB();
	void HistogramEqualizationForColorImage();
	void DegradeImageForRGB();
	void WienerFilterForRGB(double K);
	
	void GenerateRGBOverlapImage(int nWidth, int nHeight);
	//二值化
	void BinarizeByIntensity();
	void ComplementBinaryImage();
	void Erode();
	void Dilate();
	void FillHole();
	void FloodFill(BYTE* buffer, int x, int y, BYTE fillValue);
	void ExtractContours();
	void Outline();

	
public:
	long* GrayValueCount();
	long** GetColorHistograms(); // 返回三维数组：[B][G][R]
	
private:
	RGBQUAD* m_pOriginalPalette;
	unsigned char* m_pOriginalBits;
	unsigned char* m_pOriginalLinearBits;
	unsigned char* m_pOriginalBitPlane = nullptr;  // 初始化为nullptr
	void GenerateGaussianKernel(float sigma, float** kernel, int* kernelSize); // 动态数组
	void SeparableConvolution(const float* kernel, int kernelSize);            // 数组指针+大小
	void HorizontalConvolution(const float* kernel, int kernelSize, BYTE* src, BYTE* dst);
	void VerticalConvolution(const float* kernel, int kernelSize, BYTE* src, int x);

	// 多线程资源
	BYTE* m_pOriginalMulti;
	BYTE* m_tempBufferMulti;
	// 多线程参数结构
	typedef struct {
		CDib* pThis;
		float* kernel;
		int kernelSize;
		int start;
		int end;
		BYTE* src;
		BYTE* dst;
		int width;
		int height;
		complex<double>* data;
		bool isColumn;
	} ThreadParam;
	// 多线程函数
	static DWORD WINAPI HorizontalThreadProc(LPVOID lpParam);
	static DWORD WINAPI VerticalThreadProc(LPVOID lpParam);
	void RunHorizontalConv(float* kernel, int size, BYTE* src, BYTE* dst);
	void RunVerticalConv(float* kernel, int size, BYTE* src, BYTE* dst);
	static DWORD WINAPI FFTRowThreadProc(LPVOID lpParam);
	static DWORD WINAPI FFTColThreadProc(LPVOID lpParam);
	

private:
	long *m_pGrayValueCount;
	std::mutex m_mutex;
};

