#include "pch.h"
#include "COpenCVProcess.h"
#include "Dib.h"
#include<opencv2/opencv.hpp>

COpenCVProcess::COpenCVProcess(CDib* pDib)
{
	Dib2Mat(*pDib);
	cvimgbuffer = cvimg.clone();
}

COpenCVProcess::~COpenCVProcess(void)
{
	cvimg.release();
	cvimgbuffer.release();
}

void COpenCVProcess::OpenCVGaussianBlur()
{
	//Mat tmp;
	GaussianBlur(cvimg, cvimg, Size(7, 7), 0, 0, BORDER_DEFAULT);
	//cvimg = tmp;
}

void COpenCVProcess::Dib2Mat(CDib& dib)
{
	if (true == dib.IsNull())
	{
		return;
	}
	int nChannels = dib.GetBPP() / 8;
	if ((1 != nChannels) && (3 != nChannels))
	{
		return;
	}
	int nWidth = dib.GetWidth();
	int nHeight = dib.GetHeight();


	//重建mat
	if (1 == nChannels)
	{
		cvimg.create(nHeight, nWidth, CV_8UC1);
	}
	else if (3 == nChannels)
	{
		cvimg.create(nHeight, nWidth, CV_8UC3);
	}

	//拷贝数据
	uchar* pucRow;									//指向数据区的行指针
	uchar* pucImage = (uchar*)dib.GetBits();		//指向数据区的指针
	int nStep = dib.GetPitch();					//每行的字节数,注意这个返回值有正有负

	for (int nRow = 0; nRow < nHeight; nRow++)
	{
		pucRow = (cvimg.ptr<uchar>(nRow));
		for (int nCol = 0; nCol < nWidth; nCol++)
		{
			if (1 == nChannels)
			{
				pucRow[nCol] = *(pucImage + nRow * nStep + nCol);
			}
			else if (3 == nChannels)
			{
				for (int nCha = 0; nCha < 3; nCha++)
				{
					pucRow[nCol * 3 + nCha] = *(pucImage + nRow * nStep + nCol * 3 + nCha);
				}
			}
		}
	}
}

void COpenCVProcess::Mat2Dib(CDib& dib)
{
	if (0 == cvimg.total())
	{
		return;
	}
	int nChannels = cvimg.channels();
	if ((1 != nChannels) && (3 != nChannels))
	{
		return;
	}
	int nWidth = cvimg.cols;
	int nHeight = cvimg.rows;

	//重建CDib
	dib.Destroy();
	dib.Create(nWidth, nHeight, 8 * nChannels);

	//拷贝数据
	uchar* pucRow;									//指向数据区的行指针
	uchar* pucImage = (uchar*)dib.GetBits();		//指向数据区的指针
	int nStep = dib.GetPitch();					//每行的字节数,注意这个返回值有正有负
	dib.m_nWidth = nWidth;
	dib.m_nHeight = nHeight;
	dib.m_nWidthBytes = abs(nStep);
	dib.m_nBitCount = 8 * nChannels;
	dib.m_pDibBits = (unsigned char*)dib.GetBits() + (nHeight - 1) * dib.GetPitch();

	if (1 == nChannels)								//对于单通道的图像需要初始化调色板
	{
		RGBQUAD* rgbquadColorTable;
		int nMaxColors = 256;
		rgbquadColorTable = new RGBQUAD[nMaxColors];
		dib.GetColorTable(0, nMaxColors, rgbquadColorTable);
		for (int nColor = 0; nColor < nMaxColors; nColor++)
		{
			rgbquadColorTable[nColor].rgbBlue = (uchar)nColor;
			rgbquadColorTable[nColor].rgbGreen = (uchar)nColor;
			rgbquadColorTable[nColor].rgbRed = (uchar)nColor;
		}
		dib.SetColorTable(0, nMaxColors, rgbquadColorTable);
		delete[]rgbquadColorTable;
	}

	for (int nRow = 0; nRow < nHeight; nRow++)
	{
		pucRow = (cvimg.ptr<uchar>(nRow));
		for (int nCol = 0; nCol < nWidth; nCol++)
		{
			if (1 == nChannels)
			{
				*(pucImage + nRow * nStep + nCol) = pucRow[nCol];
			}
			else if (3 == nChannels)
			{
				for (int nCha = 0; nCha < 3; nCha++)
				{
					*(pucImage + nRow * nStep + nCol * 3 + nCha) = pucRow[nCol * 3 + nCha];
				}
			}
		}
	}
}

#include <opencv2/opencv.hpp>

void COpenCVProcess::BinarizeByIntensity()
{
	if (cvimg.empty()) return;

	cv::Mat gray, binary;
	cv::cvtColor(cvimg, gray, cv::COLOR_BGR2GRAY);
	cv::threshold(gray, binary, 218, 255, cv::THRESH_BINARY);

	cv::cvtColor(binary, cvimg, cv::COLOR_GRAY2BGR);
}

void COpenCVProcess::ComplementBinaryImage()
{
	if (cvimg.empty()) return;

	cvimg = cv::Scalar::all(255) - cvimg;
}

void COpenCVProcess::Erode()
{
	if (cvimg.empty()) return;

	cv::Mat eroded;
	cv::Mat kernel = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(3, 3));
	cv::erode(cvimg, eroded, kernel);

	cvimg = eroded.clone();
}

void COpenCVProcess::Dilate()
{
	if (cvimg.empty()) return;

	cv::Mat dilated;
	cv::Mat kernel = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(3, 3));
	cv::dilate(cvimg, dilated, kernel);

	cvimg = dilated.clone();
}

void COpenCVProcess::FillHole()
{
	if (cvimg.empty()) return;

	// 转换为灰度图
	cv::Mat gray;
	cv::cvtColor(cvimg, gray, cv::COLOR_BGR2GRAY);

	// 创建一个边界填充的图像
	cv::Mat padded;
	cv::copyMakeBorder(gray, padded, 1, 1, 1, 1, cv::BORDER_CONSTANT, cv::Scalar(0));

	// 创建掩码
	cv::Mat mask = cv::Mat::zeros(padded.rows + 2, padded.cols + 2, CV_8UC1);

	// 使用洪水填充算法填充背景
	cv::floodFill(padded, mask, cv::Point(0, 0), cv::Scalar(255), 0, cv::Scalar(), cv::Scalar(), 4 | cv::FLOODFILL_MASK_ONLY | (255 << 8));

	// 反转掩码并裁剪回原始大小
	cv::Mat holeMask = mask(cv::Rect(1, 1, gray.cols, gray.rows));
	cv::bitwise_not(holeMask, holeMask);

	// 将掩码应用到原始图像，填充洞
	cv::Mat filled;
	cv::bitwise_or(gray, holeMask, filled);

	// 转换回三通道图像
	cv::cvtColor(filled, cvimg, cv::COLOR_GRAY2BGR);
}

void COpenCVProcess::ExtractContours()
{
	if (cvimg.empty()) return;

	cv::Mat gray, edges;
	cv::cvtColor(cvimg, gray, cv::COLOR_BGR2GRAY);
	cv::Canny(gray, edges, 100, 200);

	cv::cvtColor(edges, cvimg, cv::COLOR_GRAY2BGR);
}

void COpenCVProcess::Outline()
{
	if (cvimg.empty() || cvimgbuffer.empty()) {
		AfxMessageBox(_T("轮廓数据或原图数据不存在！"));
		return;
	}

	for (int y = 0; y < cvimg.rows; ++y) {
		for (int x = 0; x < cvimg.cols; ++x) {
			if (cvimg.at<cv::Vec3b>(y, x) == cv::Vec3b(255, 255, 255)) {
				cvimgbuffer.at<cv::Vec3b>(y, x) = cv::Vec3b(0, 0, 255);
			}
		}
	}

	cvimg = cvimgbuffer.clone();
}

//坎尼算法步骤1：高斯低通
void COpenCVProcess::CannyStep1()
{
	if (cvimg.empty()) return;
	cv::Mat input, blurred;
	if (cvimg.channels() == 3) {
		cv::cvtColor(cvimg, input, cv::COLOR_BGR2GRAY);
	} else if (cvimg.channels() == 1) {
		input = cvimg;
	} else {
		return;
	}
	cv::GaussianBlur(input, blurred, cv::Size(15, 15), 2);
	cvimg = blurred.clone();
	if (cvimg.channels() == 1) {
		// 保持灰度图
		cvimg = blurred.clone();
	} else if (cvimg.channels() == 3) {
		// 转回三通道
		cv::cvtColor(blurred, cvimg, cv::COLOR_GRAY2BGR);
	}
}
//坎尼算法步骤2：计算梯度
void COpenCVProcess::CannyStep2()
{
	if (cvimg.empty()) return;
	cv::Mat gray, grad_x, grad_y, grad, result, angle;
	if (cvimg.channels() == 3) {
		cv::cvtColor(cvimg, gray, cv::COLOR_BGR2GRAY);
	}
	else if (cvimg.channels() == 1) {
		gray = cvimg;
	}
	else {
		return;
	}
	cv::Sobel(gray, grad_x, CV_32F, 1, 0, 3);
	cv::Sobel(gray, grad_y, CV_32F, 0, 1, 3);
	cv::cartToPolar(grad_x, grad_y, grad, angle, true);

	// 归一化幅值到0-255
	cv::Mat grad_norm;
	cv::normalize(grad, grad_norm, 0, 255, cv::NORM_MINMAX);
	grad_norm.convertTo(result, CV_8U);

	// 保存梯度方向（如需后续使用，可作为成员变量）
	this->canny_angle = angle.clone();

	if (cvimg.channels() == 1) {
		cvimg = result.clone();
	}
	else if (cvimg.channels() == 3) {
		cv::cvtColor(result, cvimg, cv::COLOR_GRAY2BGR);
	}
}
//坎尼算法步骤3：非极大值抑制
void COpenCVProcess::CannyStep3()
{
	if (cvimg.empty()) return;
	cv::Mat gray;
	if (cvimg.channels() == 3) {
		cv::cvtColor(cvimg, gray, cv::COLOR_BGR2GRAY);
	}
	else if (cvimg.channels() == 1) {
		gray = cvimg;
	}
	else {
		return;
	}

	// 使用上一步保存的梯度方向
	cv::Mat angle = this->canny_angle; // 假设已保存

	cv::Mat nms = cv::Mat::zeros(gray.size(), CV_8U);

	int rows = gray.rows;
	int cols = gray.cols;

	for (int y = 1; y < rows - 1; ++y) {
		for (int x = 1; x < cols - 1; ++x) {
			float ang = angle.at<float>(y, x);
			float mag = gray.at<uchar>(y, x);

			// 角度归一化到[0,180)
			if (ang < 0) ang += 180.0f;
			if (ang >= 180.0f) ang -= 180.0f;

			// 方向分区
			int sector = ((int)((ang + 22.5) / 45.0)) % 4;
			int dx1 = 0, dy1 = 0, dx2 = 0, dy2 = 0;
			switch (sector) {
			case 0: dx1 = 1; dy1 = 0; dx2 = -1; dy2 = 0; break;      // 水平
			case 1: dx1 = -1; dy1 = -1; dx2 = 1; dy2 = 1; break;     // 右上-左下
			case 2: dx1 = 0; dy1 = -1; dx2 = 0; dy2 = 1; break;      // 垂直
			case 3: dx1 = 1; dy1 = -1; dx2 = -1; dy2 = 1; break;     // 左上-右下
			}

			float mag1 = gray.at<uchar>(y + dy1, x + dx1);
			float mag2 = gray.at<uchar>(y + dy2, x + dx2);

			if (mag >= mag1 && mag >= mag2) {
				nms.at<uchar>(y, x) = mag;
			}
		}
	}

	// 归一化处理
	cv::Mat nms_normalized;
	cv::normalize(nms, nms_normalized, 0, 255, cv::NORM_MINMAX);

	if (cvimg.channels() == 1) {
		cvimg = nms_normalized.clone();
	}
	else if (cvimg.channels() == 3) {
		cv::cvtColor(nms_normalized, cvimg, cv::COLOR_GRAY2BGR);
	}
}
//坎尼算法步骤4：双阈值+连接边缘
void COpenCVProcess::CannyStep4()
{
	if (cvimg.empty()) return;
	cv::Mat gray;
	if (cvimg.channels() == 3) {
		cv::cvtColor(cvimg, gray, cv::COLOR_BGR2GRAY);
	}
	else if (cvimg.channels() == 1) {
		gray = cvimg;
	}
	else {
		return;
	}

	double temp_max;
	cv::minMaxLoc(gray, nullptr, &temp_max);
	double Thresh_High = 0.20 * temp_max;
	double Thresh_Low = 0.10 * temp_max;

	cv::Mat output = cv::Mat::zeros(gray.size(), CV_8U);
	cv::Mat visited = cv::Mat::zeros(gray.size(), CV_8U);

	// Lambda递归DFS
	std::function<void(int, int)> dfs = [&](int y, int x) {
		if (y < 0 || y >= gray.rows || x < 0 || x >= gray.cols) return;
		if (visited.at<uchar>(y, x)) return;
		if (gray.at<uchar>(y, x) < Thresh_Low) return;

		visited.at<uchar>(y, x) = 1;
		output.at<uchar>(y, x) = 255;

		for (int dy = -1; dy <= 1; ++dy) {
			for (int dx = -1; dx <= 1; ++dx) {
				if (dy != 0 || dx != 0)
					dfs(y + dy, x + dx);
			}
		}
		};

	// 先处理强边缘
	for (int y = 0; y < gray.rows; ++y) {
		for (int x = 0; x < gray.cols; ++x) {
			if (gray.at<uchar>(y, x) >= Thresh_High && !visited.at<uchar>(y, x)) {
				dfs(y, x);
			}
		}
	}

	// 其余未访问的像素设为0
	// 已在output初始化为0，无需额外处理

	if (cvimg.channels() == 1) {
		cvimg = output.clone();
	}
	else if (cvimg.channels() == 3) {
		cv::cvtColor(output, cvimg, cv::COLOR_GRAY2BGR);
	}
}

//分水岭
// 分水岭步骤1：精准标记生成（变暗原图 + 白色十字标记）
void COpenCVProcess::WatershedStep1_ShowMarkers() {
	if (cvimg_original.empty())
		cvimg_original = cvimg.clone();

	// 1. 灰度化+自适应直方图均衡
	cv::Mat gray;
	cv::cvtColor(cvimg, gray, cv::COLOR_BGR2GRAY);
	cv::Ptr<cv::CLAHE> clahe = cv::createCLAHE(2.0, cv::Size(4, 4));
	clahe->apply(gray, gray);

	// 2. Otsu二值化（细胞为白，背景为黑）
	cv::Mat binary;
	cv::threshold(gray, binary, 0, 255, cv::THRESH_BINARY_INV + cv::THRESH_OTSU);

	// 3. 形态学开操作去除小噪声
	cv::Mat kernel = cv::getStructuringElement(cv::MORPH_ELLIPSE, cv::Size(9, 9));
	cv::morphologyEx(binary, binary, cv::MORPH_OPEN, kernel, cv::Point(-1, -1), 1);

	// 4. 膨胀获得背景
	cv::Mat sure_bg;
	cv::dilate(binary, sure_bg, kernel, cv::Point(-1, -1), 5);

	// 5. 距离变换获得前景
	cv::Mat dist;
	cv::distanceTransform(binary, dist, cv::DIST_L2, 5);
	cv::normalize(dist, dist, 0, 1.0, cv::NORM_MINMAX);
	cv::threshold(dist, dist, 0.3, 1.0, cv::THRESH_BINARY);
	dist.convertTo(dist, CV_8U, 255);

	// 6. 未知区
	cv::Mat unknown;
	cv::subtract(sure_bg, dist, unknown);

	// 7. 连通域标记
	cv::Mat markers;
	cv::connectedComponents(dist, markers);
	markers = markers + 1;
	markers.setTo(0, unknown == 255);
	segmenter.setMarkers(markers);

	// 8. 提取轮廓
	std::vector<std::vector<cv::Point>> contours; // Define contours
	cv::findContours(binary, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

	// 9. 可视化（精确十字标记）
	cv::Mat display_img;
	cvimg.convertTo(display_img, CV_32F, 0.5);
	display_img.convertTo(display_img, CV_8U);

	for (const auto& contour : contours) { // Use contours here
		cv::Moments mu = cv::moments(contour);
		if (mu.m00 > 30) {
			int cx = static_cast<int>(mu.m10 / mu.m00);
			int cy = static_cast<int>(mu.m01 / mu.m00);
			if (cx >= 0 && cx < display_img.cols && cy >= 0 && cy < display_img.rows) {
				cv::drawMarker(display_img, cv::Point(cx, cy),
					cv::Scalar(255, 255, 255), cv::MARKER_CROSS, 15, 2);
			}
		}
	}
	cvimg = display_img.clone();
}

// 分水岭步骤2：显示淹水边界
void COpenCVProcess::WatershedStep2_ShowFloodEdges() {
	if (cvimg_original.empty()) return;

	segmenter.process(cvimg_original);
	cv::Mat markers = segmenter.getWatersheds();
	if (markers.type() != CV_32S) {
		markers.convertTo(markers, CV_32S);
	}

	// 直接提取分水岭分割线
	cv::Mat edgeMask = (markers == -1);

	// 可选：膨胀加粗线条
	int thickness = 3;
	cv::Mat kernel = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(thickness, thickness));
	cv::dilate(edgeMask, edgeMask, kernel);

	// 在原图上绘制分割线
	cv::Mat result = cvimg_original.clone();
	for (int y = 0; y < result.rows; ++y) {
		for (int x = 0; x < result.cols; ++x) {
			if (edgeMask.at<uchar>(y, x)) {
				result.at<cv::Vec3b>(y, x) = cv::Vec3b(0, 0, 255); // 红色分割线
			}
		}
	}
	cvimg = result.clone();
}


// 步骤3：显示最终分割结果
void COpenCVProcess::WatershedStep3_ShowFinalResult() {
	cv::Mat segmentation = segmenter.getSegmentation();

	// 如果不是CV_32S，先转为CV_32S
	if (segmentation.type() != CV_32S) {
		segmentation.convertTo(segmentation, CV_32S);
	}

	// 生成随机颜色
	std::vector<cv::Vec3b> colors(1000);
	cv::RNG rng(12345);
	colors[0] = cv::Vec3b(0, 0, 0); // 未用
	colors[1] = cv::Vec3b(0, 0, 0); // 背景黑色
	for (int i = 2; i < 1000; i++)
		colors[i] = cv::Vec3b(rng.uniform(0, 255), rng.uniform(0, 255), rng.uniform(0, 255));

	// 填充颜色
	cv::Mat result = cv::Mat::zeros(segmentation.size(), CV_8UC3);
	for (int y = 0; y < segmentation.rows; y++) {
		for (int x = 0; x < segmentation.cols; x++) {
			int label = segmentation.at<int>(y, x);
			if (label == -1) // 分水岭边界
				result.at<cv::Vec3b>(y, x) = cv::Vec3b(255, 255, 255);
			else if (label == 1) // 背景
				result.at<cv::Vec3b>(y, x) = cv::Vec3b(0, 0, 0);
			else if (label > 1) // 前景
				result.at<cv::Vec3b>(y, x) = colors[label % colors.size()];
		}
	}

	// 叠加到原图上（透明度混合）
	double alpha = 0.2; // 分割结果透明度
	double beta = 1.0 - alpha; // 原图透明度
	cv::Mat blended;
	cv::Mat original;
	// 确保原图尺寸和类型一致
	if (cvimg_original.size() != result.size() || cvimg_original.type() != result.type()) {
		cv::resize(cvimg_original, original, result.size());
		if (original.type() != CV_8UC3)
			original.convertTo(original, CV_8UC3);
	}
	else {
		original = cvimg_original;
	}
	cv::addWeighted(result, alpha, original, beta, 0.0, blended);

	cvimg = blended.clone();
}





