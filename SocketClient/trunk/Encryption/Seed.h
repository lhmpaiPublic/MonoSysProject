/*******************************************************************************
*
* FILE:         seedx.h
*
* DESCRIPTION:  header file for seedx.c
*
*******************************************************************************/

#ifndef SEED_H
#define SEED_H

/********************** Include files ************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


/********************* Type Definitions **********************/

#ifndef TYPE_DEFINITION
#define TYPE_DEFINITION
#if defined(__alpha)
typedef unsigned int        DWORD;
typedef unsigned short      WORD;
#else
typedef unsigned long int   DWORD;
typedef unsigned short int  WORD;
#endif
typedef unsigned char           BYTE;
#endif

/**************** Function Prototype Declarations **************/

class CSeed
{
	void SeedEncrypt (BYTE *pbData, DWORD *pdwRoundKey);
	void SeedDecrypt(BYTE *pbData, DWORD *pdwRoundKey);
	void SeedEncRoundKey(DWORD *pdwRoundKey, BYTE *pbUserKey);
	void SeedDecRoundKey(DWORD *pdwRoundKey, BYTE *pbUserKey);
};
/******************************************************************/
#endif
