// SgCtrl.h : interface of the CSgCtrl class (pattern-generator front end: open/close, timing, apply)
//
// Matching source, TU #44 (tu_map.md: 0x43eb40-0x43f66f, file name a guess: "SgCtrl.cpp").
// Layout: no data members (layouts/sg.h L_CSgCtrl, 4 bytes = vptr). vtable 0x451ffc: slot 0 =
// scalar deleting dtor (0x43f640, COMDAT). Every method works on globals; callers build a CSgCtrl
// on the stack (SgReset 0x43f198 does it itself).
// UNSURE: method names SgSetInvert .. SgSetDebug (names.tsv / NAMES.md); only decorated names
// depend on them. All of them are __thiscall (ecx saved at [ebp-4] or later), so they are members.

#if !defined(AFX_SGCTRL_H__WINDAS__INCLUDED_)
#define AFX_SGCTRL_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// SG data (layouts/sg.h)

typedef struct tagSG_TIMING {			// 0x80 bytes (L_SgTiming)
	char	szSignal[16];				/*0x00*/
	char	szResolution[16];			/*0x10*/
	int		nModeNo;					/*0x20*/
	float	fDotClock;					/*0x24*/	// MHz
	float	fHFreq;						/*0x28*/	// Hz
	float	fHTotal;					/*0x2c*/	// us
	float	fHBlank;					/*0x30*/
	float	fHFrontPorch;				/*0x34*/
	float	fHSync;						/*0x38*/
	float	fHBackPorch;				/*0x3c*/
	float	fHActive;					/*0x40*/
	float	fVFreq;						/*0x44*/	// Hz
	int		nVTotal;					/*0x48*/
	int		nVBlank;					/*0x4c*/
	int		nVFrontPorch;				/*0x50*/
	int		nVSync;						/*0x54*/
	int		nVBackPorch;				/*0x58*/
	int		nVActive;					/*0x5c*/
	int		nSyncOnGreen;				/*0x60*/
	int		nSeparateSync;				/*0x64*/
	int		nCompositeSync;				/*0x68*/
	int		nHSyncNeg;					/*0x6c*/
	int		nVSyncNeg;					/*0x70*/
	int		nUnused74;					/*0x74*/
	int		nUnused78;					/*0x78*/
	int		nInterlace;					/*0x7c*/
} SG_TIMING;

typedef struct tagSG_PATTERN {			// 0x0c bytes (L_SgPatternState)
	int		nPattern;					/*0x0*/
	int		nColor;						/*0x4*/
	int		nInvert;					/*0x8*/
} SG_PATTERN;

// Globals defined in SgCtrl.cpp
extern int			g_vtgCard;			// 0x45e4f0
extern SG_TIMING	g_sgTiming;			// 0x45e4f8
extern short		g_sgLimits[11][5];	// 0x45e578
extern SG_PATTERN	g_sgPatternState;	// 0x45e5e8
extern char*		g_sgPatternNames[21];	// 0x45e5f4
extern int			g_sgPort;			// 0x4606b4
extern int			g_sgType;			// 0x4606b8
extern int			g_sgIsaNo;			// 0x4606bc
extern short		g_sgLimitMsg;		// 0x4606c0
extern double		g_dQdVersion;		// 0x4606c8
extern int			g_jobState;			// 0x4606d0
extern int			g_jobColorState;	// 0x4606d4
extern short		g_nSgIreBox;		// 0x4606b2  IRE window area, percent
extern short		g_nSgIreLevel;		// 0x4606b0  IRE window level, percent
extern double		g_qdArea;			// 0x4606a8  QdSg.cpp only
extern float		g_qdLevel;			// 0x4606a0  QdSg.cpp only

/////////////////////////////////////////////////////////////////////////////
// Pattern-generator driver DLLs (imports; stubs/ gives the signatures).
// TRANSDLL and QDMGEN32 are called through `call rel32` import thunks (no __declspec(dllimport)
// in the 2002 headers); VTG32 through `call [__imp_]` (declared dllimport).
// UNSURE: VG_* return types. Every caller (SgOpen 0x43ec1a, AstroSg.cpp) stores eax to an int,
// masks it with 0xff and keeps the low byte in a char. Written as an int return plus an explicit
// `n = VG_x(); c = n & 0xff;` (same as AstroSg.cpp); the alternative is a BYTE return whose VC6 /Od
// conversion spills eax to a temp (not verifiable without VC6).

extern "C" {
int WINAPI VG_Open(void);
int WINAPI VG_Close(void);
int WINAPI VG_SelectDevice(int nDevice, int nPanelRom);
int WINAPI VG_SelectSeriConfig(int nBaud, int nDataBits, int nParity, int nStopBits, int nPort);
int WINAPI VG_SelectTransWay(int nWay);

int WINAPI port_open(char* pszName);
int WINAPI port_close(void);
int WINAPI port_command(char* pszCmd, char* pszReply);

__declspec(dllimport) char WINAPI VTG_OpenCard(int nCard);
__declspec(dllimport) int WINAPI VTG_CloseCard(int nCard);
}

/////////////////////////////////////////////////////////////////////////////
// Generator back ends in other TUs (prototypes.csv)

int AstroSg_SetTimingAndPattern(SG_TIMING* pTiming);	// 0x401000 AstroSg.cpp  UNSURE: param type (int in prototypes.csv)
int QdSg_SetTimingAndPattern(SG_TIMING* pTiming);		// 0x438972 QdSg.cpp
short VtgSg_SetPattern();								// 0x440480 VgVtg.cpp
void VtgSg_WriteTimingFile();							// 0x44174a VgVtg.cpp

/////////////////////////////////////////////////////////////////////////////
// CSgCtrl

class CSgCtrl
{
// Construction
public:
	CSgCtrl();

// Attributes
public:
	short GetSgType();
	void SetSgName(int nType);
	void SetSgPort(int nPort);
	void SetSgIsaNo(int nIsaNo);
	void SgSetInvert(int nInvert);
	void SgSetColor(int nColor);
	void SgSetPattern(int nPattern);
	SG_TIMING* SgGetTiming();
	SG_PATTERN* SgGetPatternState();

// Operations
public:
	int SgOpen();
	int SgClose();
	void SgApply();
	void SgReset();
	void SgSetDefaultTiming();
	int SgCheckTimingLimits();
	void SgSetDebug(short nOn);

// Implementation
public:
	virtual ~CSgCtrl();
};

#endif // !defined(AFX_SGCTRL_H__WINDAS__INCLUDED_)
