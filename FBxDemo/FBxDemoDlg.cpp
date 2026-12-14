// FBxDemoDlg.cpp : implementation file
//

#include "stdafx.h"
#include "FBxDemo.h"
#include "FBxDemoDlg.h"
#include "ProfitEnvio.h"      // NUEVO: envio de articulos desde Profit

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CFBxDemoDlg dialog




CFBxDemoDlg::CFBxDemoDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CFBxDemoDlg::IDD, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CFBxDemoDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CFBxDemoDlg, CDialog)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
	ON_WM_DRAWITEM()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BUTTON_DOWN_PROFIT, &CFBxDemoDlg::OnBnClickedButtonDownProfit)
END_MESSAGE_MAP()


// CFBxDemoDlg message handlers

BOOL CFBxDemoDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	m_brushDark.CreateSolidBrush(RGB(32, 34, 37));
	m_brushEdit.CreateSolidBrush(RGB(48, 51, 56));

	GetDlgItem(IDC_EDIT_MACHINE_NO)->SetWindowText(TEXT("1"));
	GetDlgItem(IDC_EDIT_IP_ADDRESS)->SetWindowText(TEXT("192.168.1.87"));

	return TRUE;  // return TRUE  unless you set the focus to a control
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CFBxDemoDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

BOOL CFBxDemoDlg::OnEraseBkgnd(CDC* pDC)
{
	CRect rect;
	GetClientRect(&rect);
	pDC->FillRect(&rect, &m_brushDark);
	return TRUE;
}

HBRUSH CFBxDemoDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	if (nCtlColor == CTLCOLOR_EDIT)
	{
		pDC->SetTextColor(RGB(238, 238, 238));
		pDC->SetBkColor(RGB(48, 51, 56));
		return (HBRUSH)m_brushEdit.GetSafeHandle();
	}

	if (nCtlColor == CTLCOLOR_STATIC || nCtlColor == CTLCOLOR_BTN)
	{
		pDC->SetTextColor(RGB(238, 238, 238));
		pDC->SetBkColor(RGB(32, 34, 37));
		return (HBRUSH)m_brushDark.GetSafeHandle();
	}

	return CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
}

void CFBxDemoDlg::OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	if (nIDCtl != IDC_BUTTON_DOWN_PROFIT)
	{
		return;
	}

	CDC* pDC = CDC::FromHandle(lpDrawItemStruct->hDC);
	CRect rect(lpDrawItemStruct->rcItem);
	COLORREF background = (lpDrawItemStruct->itemState & ODS_SELECTED)
		? RGB(115, 115, 115) : RGB(85, 85, 85);
	pDC->FillSolidRect(&rect, background);
	pDC->Draw3dRect(&rect, RGB(145, 145, 145), RGB(45, 45, 45));
	pDC->SetTextColor(RGB(255, 255, 255));
	pDC->SetBkMode(TRANSPARENT);

	CString text;
	::GetWindowText(lpDrawItemStruct->hwndItem, text.GetBuffer(128), 128);
	text.ReleaseBuffer();
	pDC->DrawText(text, &rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CFBxDemoDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}




void CFBxDemoDlg::OnEnChangeEditPluFile()
{
	// TODO:  ����ÿؼ��� RICHEDIT �ؼ�������������
	// ���͸�֪ͨ��������д CDialog::OnInitDialog()
	// ���������� CRichEditCtrl().SetEventMask()��
	// ͬʱ�� ENM_CHANGE ��־�������㵽�����С�

	// TODO:  �ڴ����ӿؼ�֪ͨ�����������
}

void CFBxDemoDlg::OnBnClickedButtonSelectPluFile()
{
	// TODO: �ڴ����ӿؼ�֪ͨ�����������
	LPCTSTR szFilter = "TXT File(*.txt)|*.txt|All Files(*.*)|*.*||";

	CFileDialog fileDlg(TRUE,NULL,NULL, OFN_ENABLESIZING, szFilter, NULL);

	if (fileDlg.DoModal() == IDOK)
	{
		CString strFile = fileDlg.GetPathName();
		
		CEdit * pEdit = NULL;

		pEdit = (CEdit *)GetDlgItem(IDC_EDIT_PLU_FILE);
		pEdit->SetWindowText(strFile);

	}
}

typedef int (__stdcall *DownAllPLU)(HANDLE handle, int machineNo, char * ipAddr, char * file, int com, char span, int bShowMessage, int scaleType);
//typedef int (*DownAllPLU)(HANDLE handle, int machineNo, char * ipAddr, char * file, int com, char span, int bShowMessage, int scaleType);
//function DownAllPLU(apphandle:thandle;chenhao:integer;addr:pchar;FileName:pchar;ComStyle:integer;Flag:Char;sm:integer;iFB:integer):integer;   
void CFBxDemoDlg::OnBnClickedButtonDownPlu()
{
	// TODO: �ڴ����ӿؼ�֪ͨ�����������
	DownAllPLU _DownAllPLU;
	char ipAddress[30+10];
	char file[200+10];
	int machineNo = 1;
	int bShowMessage = 0;
	int result;

	HMODULE hModule = ::LoadLibrary(TEXT("FBx2.dll"));
	HANDLE hEventLog = RegisterEventSource(NULL, "test");
	char * lpszStrings[1];
	//
 	lpszStrings[0] = "����01";	ReportEvent(hEventLog, EVENTLOG_ERROR_TYPE, 0, 0, NULL, 1, 0, (const char **)lpszStrings, NULL);

	if (NULL == hModule)
	{
		::FreeLibrary(hModule);
		AfxMessageBox(TEXT("Load Error"));
		return;
	}
	lpszStrings[0] = "����02";	ReportEvent(hEventLog, EVENTLOG_ERROR_TYPE, 0, 0, NULL, 1, 0, (const char **)lpszStrings, NULL);
	_DownAllPLU = (DownAllPLU)::GetProcAddress(hModule, "DownAllPLU");

	if (NULL == _DownAllPLU)
	{
		AfxMessageBox("GetProcAddress DownAllPLU ERROR");
		::FreeLibrary(hModule);
		return;
	}
	lpszStrings[0] = "����03";	ReportEvent(hEventLog, EVENTLOG_ERROR_TYPE, 0, 0, NULL, 1, 0, (const char **)lpszStrings, NULL);
	CEdit * pEdit = NULL;
	CString cs;
	/* Get Machine Number */

	pEdit = (CEdit *)GetDlgItem(IDC_EDIT_MACHINE_NO);
	pEdit->GetWindowText(cs);
	machineNo = strtol(cs, NULL, 10);
	TRACE("machineNo = %d\n", machineNo);
	lpszStrings[0] = "����04";	ReportEvent(hEventLog, EVENTLOG_ERROR_TYPE, 0, 0, NULL, 1, 0, (const char **)lpszStrings, NULL);
	/* Get IP Address */
	pEdit = (CEdit *)GetDlgItem(IDC_EDIT_IP_ADDRESS);
	pEdit->GetWindowText(cs);
	sprintf_s(ipAddress, 30, cs.GetBuffer());
	TRACE("ipAddress = %s\n", ipAddress);
	lpszStrings[0] = "����05";	ReportEvent(hEventLog, EVENTLOG_ERROR_TYPE, 0, 0, NULL, 1, 0, (const char **)lpszStrings, NULL);
	/* Get File Name */
	pEdit = (CEdit *)GetDlgItem(IDC_EDIT_PLU_FILE);
	pEdit->GetWindowText(cs);
	sprintf_s(file, 200, cs.GetBuffer());
	TRACE("file=%s\n", file);
	lpszStrings[0] = "����06";	ReportEvent(hEventLog, EVENTLOG_ERROR_TYPE, 0, 0, NULL, 1, 0, (const char **)lpszStrings, NULL);
	/* Check Show Processing Message or not */
	CButton * pCheckBox = NULL;

	pCheckBox = (CButton *)GetDlgItem(IDC_CHECK_SHOW_MSG);
	if (pCheckBox->GetCheck())
	{
		bShowMessage = 1;
	}
	else
	{
		bShowMessage = 0;
	}
	TRACE("bShowMessage:%d\n", bShowMessage);
	lpszStrings[0] = "����07";	ReportEvent(hEventLog, EVENTLOG_ERROR_TYPE, 0, 0, NULL, 1, 0, (const char **)lpszStrings, NULL);
	result = _DownAllPLU(this->GetSafeHwnd(), 1, ipAddress, file, 0, ',', bShowMessage, 1);
	lpszStrings[0] = "����08";	ReportEvent(hEventLog, EVENTLOG_ERROR_TYPE, 0, 0, NULL, 1, 0, (const char **)lpszStrings, NULL);
	/* Show the Result */
	if (-1 == result)
	{
		AfxMessageBox(TEXT("Network failed"));
	}
	else if (-2 == result)
	{
		AfxMessageBox(TEXT("Data Send to the scale is wrong"));
	}
	else if (-3 == result)
	{
		AfxMessageBox(TEXT("Communication failed"));
	}
	else if (-4 == result)
	{
		AfxMessageBox(TEXT("Stop communication by user"));
	}
	else if (-5 == result)
	{
		AfxMessageBox(TEXT("Can't find the file"));
	}
	else
	{
		cs.Format(TEXT("Download Record:%d  "), result);
		AfxMessageBox(cs, MB_OK);
	}
	::FreeLibrary(hModule);
}

void CFBxDemoDlg::OnBnClickedButtonSelectHotkeyFile()
{
	// TODO: �ڴ����ӿؼ�֪ͨ�����������
	LPCTSTR szFilter = "TXT File(*.txt)|*.txt|All Files(*.*)|*.*||";

	CFileDialog fileDlg(TRUE,NULL,NULL, OFN_ENABLESIZING, szFilter, NULL);

	if (fileDlg.DoModal() == IDOK)
	{
		CString strFile = fileDlg.GetPathName();
		
		CEdit * pEdit = NULL;

		pEdit = (CEdit *)GetDlgItem(IDC_EDIT_HOTKEY_FILE);
		pEdit->SetWindowText(strFile);
	}
}

typedef int (__stdcall *DownShort)(HANDLE handle, int machineNo, char * ipAddr, char * file, int com, char span, int bShowMessage, int scaleType);
void CFBxDemoDlg::OnBnClickedButtonDownHotkey()
{
	// TODO: �ڴ����ӿؼ�֪ͨ�����������
	DownShort _DownShort;
	char ipAddress[30+10];
	char file[200+10];
	int machineNo = 1;
	int bShowMessage;
	int result;

	HMODULE hModule = ::LoadLibrary(TEXT("FBx2.dll"));

	if (NULL == hModule)
	{
		::FreeLibrary(hModule);
		AfxMessageBox(TEXT("Load Error"));
		return;
	}

	_DownShort = (DownAllPLU)::GetProcAddress(hModule, "DownShort");

	if (NULL == _DownShort)
	{
		AfxMessageBox("GetProcAddress DownAllPLU ERROR");
		::FreeLibrary(hModule);
		return;
	}

	CEdit * pEdit = NULL;
	CString cs;
	/* Get Machine Number */

	pEdit = (CEdit *)GetDlgItem(IDC_EDIT_MACHINE_NO);
	pEdit->GetWindowText(cs);
	machineNo = strtol(cs, NULL, 10);
	TRACE("machineNo = %d\n", machineNo);

	/* Get IP Address */
	pEdit = (CEdit *)GetDlgItem(IDC_EDIT_IP_ADDRESS);
	pEdit->GetWindowText(cs);
	sprintf_s(ipAddress, 30, cs.GetBuffer());
	TRACE("ipAddress = %s\n", ipAddress);

	/* Get File Name */
	pEdit = (CEdit *)GetDlgItem(IDC_EDIT_HOTKEY_FILE);
	pEdit->GetWindowText(cs);
	sprintf_s(file, 200, cs.GetBuffer());
	TRACE("file=%s\n", file);

	/* Check Show Processing Message or not */
	CButton * pCheckBox = NULL;

	pCheckBox = (CButton *)GetDlgItem(IDC_CHECK_SHOW_MSG);
	if (pCheckBox->GetCheck())
	{
		bShowMessage = 1;
	}
	else
	{
		bShowMessage = 0;
	}
	TRACE("bShowMessage:%d\n", bShowMessage);

	result = _DownShort(this->GetSafeHwnd(), 1, ipAddress, file, 0, ',', bShowMessage, 1);
	
	/* Show the Result */
	if (-1 == result)
	{
		AfxMessageBox(TEXT("Network failed"));
	}
	else if (-2 == result)
	{
		AfxMessageBox(TEXT("Data Send to the scale is wrong"));
	}
	else if (-3 == result)
	{
		AfxMessageBox(TEXT("Communication failed"));
	}
	else if (-4 == result)
	{
		AfxMessageBox(TEXT("Stop communication by user"));
	}
	else if (-5 == result)
	{
		AfxMessageBox(TEXT("Can't find the file"));
	}
	else
	{
		cs.Format(TEXT("Download Record:%d  "), result);
		AfxMessageBox(cs, MB_OK);
	}
	::FreeLibrary(hModule);
}
void CFBxDemoDlg::OnBnClickedCheckShowMsg()
{
	// TODO: �ڴ����ӿؼ�֪ͨ�����������
}

// NUEVO: lee los articulos de Profit, genera PluProfit.txt y lo envia a la balanza
void CFBxDemoDlg::OnBnClickedButtonDownProfit()
{
	CString cs;
	GetDlgItem(IDC_EDIT_IP_ADDRESS)->GetWindowText(cs);
	CT2A ip(cs);

	GetDlgItem(IDC_EDIT_MACHINE_NO)->GetWindowText(cs);
	int machineNo = _ttoi(cs);
	if (machineNo <= 0) machineNo = 1;

	int mostrar = 1;

	EnviarArticulosDesdeProfit(this, ip, machineNo, mostrar);
}
