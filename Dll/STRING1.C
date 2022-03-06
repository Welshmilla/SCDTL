/*
	my version of string1.c
*/

#include <string.h>
/*
; char *substring_end(char *pszSource, char *pszDest, int iCount)
;	pszSource	- source string
;	pszDest		- destination string
;	iCount		- count of characters to retrieve
;
; Copies the "iCount" rightmost characters of "pszSource" in
' "pszDest".  Returns a pointer to pszDest for convience.
*/
char *substring_end(char *pszSource, char *pszDest, unsigned int iCount)
{
	size_t iTemp;

	*pszDest = '\0';
	iTemp = strlen(pszSource);
	if ( iTemp >= iCount )
	{
		iTemp = iTemp - iCount;
		if ( iTemp >= 0 )
		{
			strcpy(pszDest, (const char *)(pszSource + iTemp));
		}
	}

	return pszDest;
}
