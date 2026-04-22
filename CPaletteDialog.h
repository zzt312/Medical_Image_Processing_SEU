#pragma once
#include "afxdialogex.h"


// CPaletteDialog 对话框

class CPaletteDialog : public CDialogEx
{
	DECLARE_DYNAMIC(CPaletteDialog)

public:
	CPaletteDialog(CWnd* pParent = nullptr);   // 标准构造函数
    virtual ~CPaletteDialog();               // 析构函数声明

	COLORREF m_clrStart;  // 起始颜色
	COLORREF m_clrEnd;    // 终止颜色
    
	void GetValues(int& nMinVal, int& nMaxVal); // 获取映射范围（示例）
// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_PALETTE_EDITOR };
#endif

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    CStatic m_staticStart;   // "起始颜色：" 标题
    CStatic m_staticEnd;     // "终止颜色（按Ctrl键选择）：" 标题
    CStatic m_staticHint;    // 操作提示（可选）
    // 调色板相关
    static const int COLS = 16;   // 每行颜色块数
    static const int ROWS = 4;    // 行数
    static const int BLOCK_SIZE = 40; // 颜色块大小
    static const int GAP = 10;     // 间隙

    CPoint m_ptStart;  // 起始颜色块位置
    CPoint m_ptEnd;    // 终止颜色块位置

    void GeneratePaletteColors(); // 生成调色板颜色
    CArray<COLORREF> m_arrColors; // 调色板颜色数组

    // 消息处理
    DECLARE_MESSAGE_MAP()
    afx_msg void OnPaint();
    afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
    virtual BOOL OnInitDialog();

};
