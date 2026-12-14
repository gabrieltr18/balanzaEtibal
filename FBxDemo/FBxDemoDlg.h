// FBxDemoDlg.h : header file
//

#pragma once


// CFBxDemoDlg dialog
class CFBxDemoDlg : public CDialog
{
// Construction
public:
	CFBxDemoDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	enum { IDD = IDD_FBXDEMO_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support


// Implementation
protected:
	HICON m_hIcon;
	CBrush m_brushDark;
	CBrush m_brushEdit;

	// Generated message map functions
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct);
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButtonDownPlu();
	afx_msg void OnEnChangeEditPluFile();
	afx_msg void OnBnClickedButtonSelectPluFile();
	afx_msg void OnBnClickedButtonSelectHotkeyFile();
	afx_msg void OnBnClickedButtonDownHotkey();
	afx_msg void OnBnClickedCheckShowMsg();
	afx_msg void OnBnClickedButtonDownProfit();   // NUEVO
};
