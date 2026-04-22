#pragma once
//--------------------------------------------------------------
//COpenCVProcess类,用于OpenCV图像处理
//--------------------------------------------------------------
using namespace cv;
class CDib;
#include <opencv2/imgproc.hpp>

class WatershedSegmenter {
public:
	void setMarkers(const cv::Mat& markerImage) {
		markerImage.convertTo(markers, CV_32S); // 强制类型
	}

	void process(const cv::Mat& image) {
		cv::watershed(image, markers);
	}

	// 直接返回markers，调用者判断-1为边界
	cv::Mat getWatersheds() const {
		return markers;
	}

	// 返回分割标签（不建议直接转CV_8U，需调用者自定义可视化）
	cv::Mat getSegmentation() const {
		return markers;
	}

private:
	cv::Mat markers;
};


class COpenCVProcess
{
public:
	COpenCVProcess(CDib* pDib);
	~COpenCVProcess(void);

public:
	Mat cvimg, cvimgbuffer;
	cv::Mat canny_angle;
	cv::Mat markers;
	cv::Mat sure_bg;
	cv::Mat sure_fg;
	cv::Mat cvimg_original;
public:
	void OpenCVGaussianBlur();

public:
	//transfering between CDib and cv::Mat
	void Dib2Mat(CDib& dib);
	void Mat2Dib(CDib& dib);
	void BinarizeByIntensity();
	void ComplementBinaryImage();
	void Erode();
	void Dilate();
	void FillHole();
	void ExtractContours();
	void Outline();
	void CannyStep1();
	void CannyStep2();
	void CannyStep3();
	void CannyStep4();
	void WatershedStep1_ShowMarkers();
	void WatershedStep2_ShowFloodEdges();
	void WatershedStep3_ShowFinalResult();
	WatershedSegmenter segmenter;
};

