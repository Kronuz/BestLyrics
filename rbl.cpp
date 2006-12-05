
#include "rbl.h"

/*****************************************************************************
 *
 * Ratcliff-Obershelp common-subpattern similarity.
 *
 * This code first appeared in a letter to the editor in Doctor
 * Dobbs's Journal, 11/1988.  The original article on the algorithm,
 * "Pattern Matching by Gestalt" by John Ratcliff, had appeared in the
 * July 1988 issue (#181) but the algorithm was presented in assembly.
 * The main drawback of the Ratcliff-Obershelp algorithm is the cost
 * of the pairwise comparisons.  It is significantly more expensive
 * than stemming, Hamming distance, soundex, and the like.
 *
 * Running time quadratic in the data size, memory usage constant.
 *
 *****************************************************************************/
static int RatcliffObershelp(char *st1, char *end1, char *st2, char *end2)
{
	register char *a1, *a2;
	char *b1, *b2; 
	char *s1 = st1, *s2 = st2;	/* initializations are just to pacify GCC */
	short max, i;

	if (end1 <= st1 || end2 <= st2)
		return(0);
	if (end1 == st1 + 1 && end2 == st2 + 1)
		return(0);

	max = 0;
	b1 = end1; b2 = end2;

	for (a1 = st1; a1 < b1; a1++) {
		for (a2 = st2; a2 < b2; a2++) {
			if (*a1 == *a2) {
				// determine length of common substring
				for(i = 1; a1[i] && (a1[i] == a2[i]); i++) 
					continue;
				if(i > max) {
					max = i; 
					s1 = a1; 
					s2 = a2;
					b1 = end1 - max; 
					b2 = end2 - max;
				}
			}
		}
	}

	if(max<2) return(0);

	max += RatcliffObershelp(s1 + max, end1, s2 + max, end2);	// right-hand side
	max += RatcliffObershelp(st1, s1, st2, s2);					// left-hand side

	return max;
}

double ratcliff(char *s1, char *s2)
/* compute Ratcliff-Obershelp similarity of two strings */
{
    short l1 = strlen(s1);
    short l2 = strlen(s2);

    /* exact match end-case */
    if (l1 == 1 && l2 == 1 && *s1 == *s2) {
		return(1.0);
	}

    double ret=2.0 * RatcliffObershelp(s1, s1+l1, s2, s2+l2) / (l1+l2);

	return ret;
}
double lev(char *a, char *b)
{ 
	int i,j,l,m,n,add; 
	double ret;

	int asz=strlen(a);
	int bsz=strlen(b);

	if(asz>100 || bsz>100) return 0;

	int arr[100][100];

	for(i=0;i<=asz;i++) arr[0][i]=i; 
	for(j=0;j<=bsz;j++) arr[j][0]=j; 

	for(j=1;j<=bsz;j++) { 
		for(i=1;i<=asz;i++) { 
			add=(a[i-1] == b[j-1])?0:2; // mejor 2
			m = arr[j-1][i] + 1;
			l = arr[j][i-1] + 1;
			n = arr[j-1][i-1] + add; 
			arr[j][i] = (m < l ? (m < n ? m : n): (l < n ? l : n)); 
		} 
	} 

	ret = arr[bsz][asz];

	if(ret>=0) return 1-ret/(asz+bsz);

	return 0;
} 

double fuzzycmp(LPSTR s1, LPSTR s2)
{
	if(!s1 || !s2) return 1;

	LPSTR aux;
	aux=s1; while(*aux) { *aux = toupper(*aux); aux++; }
	aux=s2; while(*aux) { *aux = toupper(*aux); aux++; }

	double R = ratcliff(s1, s2); // Ratcliff-Obershelp patern matching algorithm
	double L = lev(s1, s2); // Levenshtein Distance algorithm
	if(R-L > .30 || L-R > .30) {
		if(R>L) L = R;
		else R = L;
	}
	return (R+L)/2;
}

