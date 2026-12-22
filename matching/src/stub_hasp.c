/* stub_hasp.c : NOT ORIGINAL CODE. Link stub for the Aladdin HASP API.
 *
 * The original windas.exe links the HASP envelope/library (the _TEXT_HA section and hasp() at
 * 0x44674b). That code is out of scope for the rebuild (HANDOFF.md), so this file only gives the
 * structural link check (tools/build_all.ps1 -Link) a definition of the one symbol the matching
 * TUs reference, _hasp (extern "C", __cdecl, 9 arguments; see Service.h).
 *
 * It is NOT a matching TU: it has no // Original: tags, is excluded from shape_snapshot.py /
 * pilot_compare.py and from every pilot_build*.ps1 script, and must not be compared against the
 * original. It returns zeros in all four result words, i.e. "no key".
 * UNSURE: whether a 0 result takes the same branch as the patched exe; it does not matter here
 * (the linked exe is a structural check and is never run).
 */

void hasp(int nService, int nSeed, int nLptNum, int nPass1, int nPass2,
          int *pPar1, int *pPar2, int *pPar3, int *pPar4)
{
    (void)nService; (void)nSeed; (void)nLptNum; (void)nPass1; (void)nPass2;
    if (pPar1) *pPar1 = 0;
    if (pPar2) *pPar2 = 0;
    if (pPar3) *pPar3 = 0;
    if (pPar4) *pPar4 = 0;
}
