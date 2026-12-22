// Codec.h : interface of the CNibbleCodec class (nibble-swap text scrambler for mdlsel.* files)
//
// Matching source for TU #4 (tu_map.md: 0x4050c0-0x4052df, file name a guess).
// Layout: vptr only (size 4). vtable 0x44f6c0 (1 slot): slot 0 = scalar deleting dtor
// (0x4052b0, COMDAT). No data members; Encode/Decode are thiscall members that never touch
// 'this' (the frame spills ecx to [ebp-0x118] and never reads it back).
// Users: Chassis.cpp, ComType.cpp, Customer.cpp, MiconVer.cpp, ModelSelDb.cpp, ModelSelDisp.cpp,
// ModelSelDlg.cpp, PassKey.cpp (all through Chassis.h, which includes this header).
// UNSURE: class, member and file names are ours (no RTTI, no strings in this TU).

#if !defined(AFX_CODEC_H__WINDAS__INCLUDED_)
#define AFX_CODEC_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CNibbleCodec
{
// Construction
public:
	CNibbleCodec();

// Operations
public:
	// Swap the two nibbles of each of the first nLen bytes of pBuf, then NUL-terminate the
	// result at pBuf[nLen] (via a 256-byte local copy + strcpy). The swap is its own inverse,
	// so Encode and Decode have identical bodies.
	void Encode(char* pBuf, short nLen);	// 0x4050eb (Ghidra: NibbleSwapEncode)
	void Decode(char* pBuf, short nLen);	// 0x4051cc (Ghidra: NibbleSwapDecode)

// Implementation
public:
	virtual ~CNibbleCodec();				// vtable slot 0 (0x4052b0 = ??_G, emitted as a COMDAT)
};

#endif // !defined(AFX_CODEC_H__WINDAS__INCLUDED_)
