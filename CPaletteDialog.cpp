// CPaletteDialog.cpp: 实现文件
//

#include "pch.h"
#include "11123270xxx.h"
#include "afxdialogex.h"
#include "CPaletteDialog.h"



// CPaletteDialog 对话框

IMPLEMENT_DYNAMIC(CPaletteDialog, CDialogEx)

CPaletteDialog::CPaletteDialog(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_PALETTE_EDITOR, pParent)
{

}

CPaletteDialog::~CPaletteDialog()
{
}

void CPaletteDialog::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CPaletteDialog, CDialogEx)
    ON_WM_PAINT()
    ON_WM_LBUTTONDOWN()
END_MESSAGE_MAP()

BOOL CPaletteDialog::OnInitDialog() {
    CDialogEx::OnInitDialog();

    // 创建标题控件
    CRect rcClient;
    GetClientRect(&rcClient);

    // 设置标题字体（可选）
    CFont font;
    font.CreatePointFont(100, _T("Arial")); // 10号字体

    // "起始颜色：" 标题
    m_staticStart.Create(
        _T("起始颜色："),
        WS_CHILD | WS_VISIBLE,
        CRect(10, 10, 150, 40), // 位置：左、上、右、下
        this
    );
    m_staticStart.SetFont(&font);

    // "终止颜色（按Ctrl键选择）：" 标题
    m_staticEnd.Create(
        _T("终止颜色："),
        WS_CHILD | WS_VISIBLE,
        CRect(160, 10, 350, 40),
        this
    );
    m_staticEnd.SetFont(&font);

    // 操作提示（可选）
    m_staticHint.Create(
        _T("点击选择起始颜色，按住Ctrl点击选择终止颜色"),
        WS_CHILD | WS_VISIBLE,
        CRect(400, 10, 800, 30), // 底部提示
        this
    );

    // 保留字体对象（防止析构）
    font.Detach();

    // 其他初始化代码...
    GeneratePaletteColors();
    return TRUE;
}

// 生成64种颜色（4级红×4级绿×4级蓝）
void CPaletteDialog::GeneratePaletteColors() {
    m_arrColors.RemoveAll();
    const int levels[] = { 51, 102, 153, 204 }; // RGB分量级别

    for (int r = 0; r < 4; ++r) {
        for (int g = 0; g < 4; ++g) {
            for (int b = 0; b < 4; ++b) {
                COLORREF clr = RGB(levels[r], levels[g], levels[b]);
                m_arrColors.Add(clr);
            }
        }
    }
}

void CPaletteDialog::OnPaint() {
    CPaintDC dc(this);
    CRect rcClient;
    GetClientRect(&rcClient);

    // 绘制调色板区域
    int yOffset = 100; // 上方预览区高度
    for (int i = 0; i < m_arrColors.GetSize(); ++i) {
        int row = i / COLS;
        int col = i % COLS;

        CRect rcBlock(
            col * (BLOCK_SIZE + GAP) + 10,
            row * (BLOCK_SIZE + GAP) + yOffset,
            col * (BLOCK_SIZE + GAP) + BLOCK_SIZE + 10,
            row * (BLOCK_SIZE + GAP) + BLOCK_SIZE + yOffset
        );

        // 绘制颜色块
        CBrush brush(m_arrColors[i]);
        dc.FillRect(rcBlock, &brush);

    }

    // 绘制当前选择的颜色预览
    CRect rcStart(10, 50, 50, 90);
    CBrush startBrush(m_clrStart);
    dc.FillRect(rcStart, &startBrush);
    dc.Draw3dRect(rcStart, RGB(0, 0, 0), RGB(0, 0, 0));

    CRect rcEnd(160, 50, 200, 90);
    CBrush endBrush(m_clrEnd);
    dc.FillRect(rcEnd, &endBrush);
    dc.Draw3dRect(rcEnd, RGB(0, 0, 0), RGB(0, 0, 0));
}

void CPaletteDialog::OnLButtonDown(UINT nFlags, CPoint point) {
    // 检查点击位置是否在调色板区域
    CRect rcPalette(
        10,                                       // 左边界
        100,                                  // 上边界 = 100
        COLS * (BLOCK_SIZE + GAP) + 10,           // 右边界 = 16*(40+10)+10 = 810
        100 + ROWS * (BLOCK_SIZE + GAP) + BLOCK_SIZE // 下边界 = 100 + 4*(40+10) + 40 = 340
    ); 
    if (!rcPalette.PtInRect(point)) {
        CDialogEx::OnLButtonDown(nFlags, point);
        return;
    }

    // 确定点击的颜色块
    for (int i = 0; i < m_arrColors.GetSize(); ++i) {
        int row = i / COLS;
        int col = i % COLS;
        CRect rcBlock(
            col * (BLOCK_SIZE + GAP) + 10,
            row * (BLOCK_SIZE + GAP) + 100,
            col * (BLOCK_SIZE + GAP) + BLOCK_SIZE + 10,
            row * (BLOCK_SIZE + GAP) + BLOCK_SIZE + 100
        );

        if (rcBlock.PtInRect(point)) {
            if (nFlags & MK_CONTROL) { // 按住Ctrl选结束色
                m_clrEnd = m_arrColors[i];
                m_ptEnd = rcBlock.TopLeft();
            }
            else { // 默认选起始色
                m_clrStart = m_arrColors[i];
                m_ptStart = rcBlock.TopLeft();
            }
            Invalidate(); // 重绘
            break;
        }
    }

    CDialogEx::OnLButtonDown(nFlags, point);
}

// 示例：获取映射范围（需根据实际需求实现）
void CPaletteDialog::GetValues(int& nMinVal, int& nMaxVal) {
    nMinVal = 0;
    nMaxVal = 255;
}