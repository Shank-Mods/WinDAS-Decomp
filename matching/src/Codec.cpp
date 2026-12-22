// Codec.cpp : implementation of the CNibbleCodec class
//
// Matching source, TU #4 (0x4050c0-0x4052df). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// No strings, no EH, no globals in this TU.
// UNSURE (all functions): VC6 /Od stack-slot order vs declaration order is unknown
// (matching/pilot.md "Local order"); declarations follow first use.

#include "stdafx.h"
#include "Codec.h"

/////////////////////////////////////////////////////////////////////////////
// CNibbleCodec

// Original: 0x4050c0 23
CNibbleCodec::CNibbleCodec()
{
}

// Original: 0x4050d7 20
CNibbleCodec::~CNibbleCodec()
{
}

// Original: 0x4050eb 225
void CNibbleCodec::Encode(char* pBuf, short nLen)
{
	char* p;							// [ebp-0x4]
	short ii;							// [ebp-0x108]
	char szWork[256];					// [ebp-0x104]
	char chA;							// [ebp-0x110]  source byte, then its high nibble moved low
	char chB;							// [ebp-0x114]  copy, then its low nibble moved high
	char chOut2;							// [ebp-0x10c]
	// 'this' is spilled to [ebp-0x118] and never read.

	// UNSURE: szWork size from the frame (0x100 bytes between [ebp-0x104] and [ebp-0x4]);
	// nLen >= 256 would overflow it in the original too.
	p = pBuf;
	for (ii = 0; ii < nLen; ii++) {
		// UNSURE: the load / copy / increment could also be one expression
		// (chB = chA = *p++); /Od gives the same order either way under VC6 as far as known.
		chA = *p;
		chB = chA;
		p++;
		// The movsx loads mean plain char: 'chA >> 4' is an arithmetic shift, masked after.
		chB = (chB << 4) & 0xf0;
		chA = (chA >> 4) & 0x0f;
		chOut2 = chB | chA;
		szWork[ii] = chOut2;
	}
	szWork[ii] = 0;
	strcpy(pBuf, szWork);
}

// Original: 0x4051cc 225
void CNibbleCodec::Decode(char* pBuf, short nLen)
{
	char* p;							// [ebp-0x4]
	short ii;							// [ebp-0x108]
	char szWork[256];					// [ebp-0x104]
	char chA;							// [ebp-0x110]  source byte, then its high nibble moved low
	char chB;							// [ebp-0x114]  copy, then its low nibble moved high
	char chOut2;							// [ebp-0x10c]
	// 'this' is spilled to [ebp-0x118] and never read.

	// Byte-for-byte the same body as Encode (a nibble swap is its own inverse).
	p = pBuf;
	for (ii = 0; ii < nLen; ii++) {
		chA = *p;
		chB = chA;
		p++;
		chB = (chB << 4) & 0xf0;
		chA = (chA >> 4) & 0x0f;
		chOut2 = chB | chA;
		szWork[ii] = chOut2;
	}
	szWork[ii] = 0;
	strcpy(pBuf, szWork);
}

// Original: 0x4052b0 46  CNibbleCodec::`scalar deleting destructor' (compiler-generated COMDAT, no source)
