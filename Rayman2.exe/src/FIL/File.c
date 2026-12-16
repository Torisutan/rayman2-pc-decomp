#include "FIL/File.h"
#include "ERM/CpaError.h"
#include "GLI/Memory.h"

#ifdef WIN32
#include <direct.h>
#include <io.h>
#endif
#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

typedef struct {
    unsigned int   attrib;
    unsigned int   time_create;
    unsigned int   time_access;
    unsigned int   time_write;
    unsigned int   size;
    char           name[260];
} FIL_tdstFindData32;

#define s_fseek       fseek
#define s_fread       fread
#define s_ftell       ftell
#define s_fclose      fclose
#define s_fopen       fopen
#define s_findfirst(p, d)  _findfirst((p), (struct _finddata_t *)(d))
#define s_findnext(h, d)   _findnext((h), (struct _finddata_t *)(d))
#define s_findclose   _findclose

/* 0x004fb640 */
typedef struct {
    char     aucFourCc[4];     /* 0x004fb640 */
    uint32_t ulPayloadSize;    /* 0x004fb644 */
    char     aucType[4];       /* 0x004fb648 */
} FIL_tdstRiffHeaderScratch;
typedef struct {
    char     aucFourCc[4];     /* 0x004fb650 */
    uint32_t ulChunkSize;      /* 0x004fb654 */
} FIL_tdstRiffChunkScratch;
typedef char FIL_RiffScratch_size_check[
    (sizeof(FIL_tdstRiffHeaderScratch) == 0x0C &&
     sizeof(FIL_tdstRiffChunkScratch)  == 0x08) ? 1 : -1];

unsigned char FIL_PC_g_ucInitMarker;
static FIL_tdstRiffHeaderScratch FIL_g_stRiffHeaderScratch;
static FIL_tdstRiffChunkScratch  FIL_g_stRiffChunkScratch;
#define FIL_g_aucRiffHeaderScratch ((char *)&FIL_g_stRiffHeaderScratch)
#define FIL_g_ulRiffPayloadSize    (FIL_g_stRiffHeaderScratch.ulPayloadSize)
#define FIL_g_aucRiffTypeScratch   ((char *)FIL_g_stRiffHeaderScratch.aucType)
#define FIL_g_aucRiffChunkScratch  ((char *)&FIL_g_stRiffChunkScratch)
#define FIL_g_ulRiffChunkSize      (FIL_g_stRiffChunkScratch.ulChunkSize)

static const char FIL_PC_C_szAviFourCc[]  = "AVI ";   /* 0x004A6914 */
static const char FIL_PC_C_szRiffFourCc[] = "RIFF";   /* 0x004A691C */

static const char FIL_PC_C_szCntExt[] = ".CNT";   /* 0x004A6924 */
static const char FIL_PC_C_szModeRb[] = "rb";     /* 0x0049F75C */

#include "FIL/FIL_Pub.h"

FIL_tdstFileInConcatFile *FIL_g_hGlobalFileInConcatFile;   /* 0x004b9c48 */

/* 0x004a68ec */
unsigned char FIL_g_ucFILModuleId = 0xFF;

static void __cdecl FIL_vSearchOneDirectory(FIL_tdxHandleToFileNameList hFileNameList, char *szPattern, unsigned long ulAttrib);

void __cdecl FIL_vFillCacheFromFile(FIL_tdstFileInConcatFile *hHandleToFile);

#define FIL_g_szSearchPathPrefix ("")

void __cdecl FIL_vAddMatchToFileNameList(FIL_tdxHandleToFileNameList hFileNameList, char *szBase, FIL_tdstFindData32 *p_stFindData, unsigned long ulAttribMask);

#pragma pack(push, 1)
typedef struct
{
    unsigned short usType;
    unsigned long  ulSize;
    unsigned long  ulReserved;
    unsigned long  ulOffBits;
} FIL_tdstPcBmpFileHeader;

/* 0x00492C8C */
typedef struct
{
    unsigned long  ulSize;
    long           lWidth;
    long           lHeight;
    unsigned short usPlanes;
    unsigned short usBitCount;
    unsigned long  ulCompression;
    unsigned long  ulSizeImage;
    unsigned long  ulXPelsPerMeter;
    unsigned long  ulYPelsPerMeter;
    unsigned long  ulClrUsed;
    unsigned long  ulClrImportant;
} FIL_tdstPcBmpInfoHeader;

typedef struct
{
    FIL_tdstPcBmpFileHeader stFileHeader;
    FIL_tdstPcBmpInfoHeader stInfoHeader;
} FIL_tdstPcBmpHeader;
#pragma pack(pop)

long __cdecl fn_lCheckForFileinAVI(FILE *pFile, const char *szSectionName, const char *szExtension);

char FIL_g_aaszPathRegistry[FIL_PATH_BUFFER_COUNT][FIL_PATH_BUFFER_SIZE];
#include "FIL/FIL_pc.h"

static unsigned char __cdecl FIL_fn_bDestroyFileOrDirectory_impl(char *szPath);

/* 0x00492650 */
void __cdecl FIL_PC_fn_vSetSoundDir(char *szDirectory)
{
    strcpy(FIL_PATH_BUFFER(1), szDirectory);
}

/* 0x00492680 */
char *__cdecl FIL_PC_fn_szGetSoundDir(void)
{
    return FIL_PATH_BUFFER(1);
}

/* 0x00492690 */
void __cdecl FIL_PC_fn_vSetDataDir(char *szDirectory)
{
    strcpy(FIL_PATH_BUFFER(0), szDirectory);
}

/* 0x004926c0 */
char *__cdecl FIL_PC_fn_szGetDataDir(void)
{
    return FIL_PATH_BUFFER(0);
}

/* 0x004926d0 */
void  __cdecl FIL_PC_fn_vSetDirectoryOfSaveGame(char *szDirectory) { strcpy(FIL_PATH_BUFFER(2), szDirectory); }
char *__cdecl FIL_PC_fn_szGetDirectoryOfSaveGame(void)          { return FIL_PATH_BUFFER(2); }

/* 0x00492710 */
void  __cdecl FIL_PC_fn_vSetDirectoryOfWorld(char *szDirectory) { strcpy(FIL_PATH_BUFFER(3), szDirectory); }

/* 0x00492740 */
void  __cdecl FIL_PC_fn_vSetDirectoryOfLevels(char *szDirectory) { strcpy(FIL_PATH_BUFFER(4), szDirectory); }
char *__cdecl fn_szGetLevelsDataPath(void)          { return FIL_PATH_BUFFER(4); }

/* 0x00492780 */
void  __cdecl FIL_PC_fn_vSetSecondDirectoryOfSound(char *szDirectory) { strcpy(FIL_PATH_BUFFER(5), szDirectory); }

/* 0x004927b0 */
void  __cdecl FIL_PC_fn_vSetDirectoryOfSound(char *szDirectory) { strcpy(FIL_PATH_BUFFER(6), szDirectory); }

/* 0x004927e0 */
void  __cdecl FIL_PC_fn_vSetDirectoryOfVignettes(char *szDirectory) { strcpy(FIL_PATH_BUFFER(8), szDirectory); }
char *__cdecl FIL_PC_fn_szGetDirectoryOfVignettes(void)          { return FIL_PATH_BUFFER(8); }

/* 0x00492820 */
void  __cdecl FIL_PC_fn_vSetDirectoryOfOptions(char *szDirectory) { strcpy(FIL_PATH_BUFFER(9), szDirectory); }
char *__cdecl FIL_PC_fn_szGetDirectoryOfOptions(void)          { return FIL_PATH_BUFFER(9); }

/* 0x00492860 */
void FIL_PC_fn_vInitTempPath(void)
{
    char  *szTemp = FIL_PATH_BUFFER(10);   /* 0x004fb508 */
    size_t ulLen;

    FIL_PC_M_ulGetTempPath(FIL_PATH_BUFFER_SIZE, szTemp);

    if (szTemp[strlen(szTemp) - 1] == '\\' || szTemp[strlen(szTemp) - 1] == '/')
        szTemp[strlen(szTemp) - 1] = '\0';
}

/* 0x004928c0 */
char *__cdecl FIL_PC_fn_szGetTempPath(void)          { return FIL_PATH_BUFFER(10); }

/* 0x004928d0 */
void FIL_fn_vFirstInit(void)
{
    if (FIL_g_ucFILModuleId == C_ucModuleNotInitialized)
        FIL_g_ucFILModuleId = Erm_fn_ucInitErrMsg();
    FIL_PC_g_ucInitMarker = 0xff;
}

/* 0x004928f0 */
unsigned char __cdecl FIL_fn_bDestroyFileOrDirectory(char *_szFileName)
{
    return FIL_fn_bDestroyFileOrDirectory_impl(_szFileName);
}

/* 0x00492900 */
FIL_tdxHandleToFileNameList __cdecl FIL_fn_hSearchFile(char *_szFileName, unsigned long ulAttrib)
{
    FIL_tdxHandleToFileNameList hFileNameList;

    hFileNameList = (FIL_tdxHandleToFileNameList)TMP_fnp_vMalloc(sizeof(struct FIL_tdstFileNameList_));
    LST2_M_DynamicInitAnchor(&hFileNameList->hFileNameListAnchor);

    FIL_vSearchOneDirectory(hFileNameList, _szFileName, ulAttrib);
    return hFileNameList;
}

/* 0x00492930 */
void __cdecl FIL_fn_vDestroyOnElementInFileNameList(FIL_tdxHandleToFileNameListElement hFileNameListElement)
{
    LST2_M_DynamicIsolate(hFileNameListElement);

    TMP_fn_vFree((void **)&hFileNameListElement->szFileName);
    TMP_fn_vFree((void **)&hFileNameListElement);
}

/* 0x004929c0 */
unsigned char __cdecl FIL_fn_bIsFileExist(char *_szFileName)
{
    FILE *p_stFile;
    unsigned char bExists;

    bExists = 0;
    p_stFile = fopen(_szFileName, FIL_PC_C_szModeRb);
    if (p_stFile != NULL) {
        fclose(p_stFile);
        bExists = 1;
    }
    return bExists;
}

/* 0x004929f0 */
unsigned char __cdecl FIL_fn_bIsValidPath(char *_szFileName)
{
    struct _stat local_stat;
    return (unsigned char)(_stat(_szFileName, &local_stat) == 0);
}

/* 0x00492a10 */
unsigned char __cdecl FIL_fn_bValidatePath(char *_p_szStartPath, char *_p_szFileName)
{
    char *pcVar;
    int   iVar;
    char *pcComp;
    size_t uLen;
    unsigned char ucResult;
    unsigned char ucSavedDrv2;
    unsigned char ucSavedDrv3;
    char szFullPath[260];
    char szSavedCwd[260];

    ucResult = 1;

    while (strchr(_p_szStartPath, '/') != NULL) {
        *strchr(_p_szStartPath, '/') = '\\';
    }
    while (strchr(_p_szFileName, '/') != NULL) {
        *strchr(_p_szFileName, '/') = '\\';
    }

    uLen = strlen(_p_szStartPath);

#if defined(RAYMAN2_USER_FOLDER)

    if ((_p_szFileName[0] == '\\') || ((_p_szFileName[0] != '\0') && (_p_szFileName[1] == ':'))) {
        strcpy(szFullPath, _p_szFileName);
    } else
#endif
    if ((_p_szStartPath[uLen - 1] == '\\') || (_p_szStartPath[0] == '\0')) {
        sprintf(szFullPath, "%s%s", _p_szStartPath, _p_szFileName);
    } else {
        sprintf(szFullPath, "%s\\%s", _p_szStartPath, _p_szFileName);
    }

    pcVar = strrchr(szFullPath, '\\');
    *pcVar = '\0';

    if (_access(szFullPath, 0) == -1) {

    *pcVar = '\\';
    pcComp = szFullPath;
    _getcwd(szSavedCwd, (int)sizeof(szSavedCwd));

    if ((szFullPath[0] != '\0') && (szFullPath[1] == ':')) {
        ucSavedDrv2 = (unsigned char)szFullPath[2];
        ucSavedDrv3 = (unsigned char)szFullPath[3];
        szFullPath[2] = '\\';
        szFullPath[3] = '\0';
        iVar = _chdir(szFullPath);
        if (iVar == -1)
            ucResult = 0;
        szFullPath[2] = (char)ucSavedDrv2;
        szFullPath[3] = (char)ucSavedDrv3;
    }

    while (ucResult && (pcVar = strchr(pcComp, '\\')) != NULL) {
        *pcVar = '\0';
        if (*pcComp != '\0') {
            iVar = _chdir(pcComp);
            if (iVar == -1) {
                _mkdir(pcComp);
                iVar = _chdir(pcComp);
                if (iVar == -1) {
                    ucResult = 0;
                }
            }

            pcComp += strlen(pcComp) + 1;
            *pcVar = '\\';
        } else {

            _chdir("\\");
#if defined(RAYMAN2_USER_FOLDER)

            *pcVar = '\\';
            pcComp = pcVar + 1;
#endif
        }
    }

    iVar = _chdir(szSavedCwd);
    if (iVar == -1) {
        ucResult = 0;
    }
    }

    return ucResult;
}

unsigned long __cdecl FIL_fn_ulGetFileSize(char *szFileName)
{
    int iHandle;
    long lLength = 0;

    iHandle = _open(szFileName, _O_BINARY, _S_IREAD);
    if (iHandle != -1) {
        lLength = _filelength(iHandle);
        _close(iHandle);
    }

    return (unsigned long)lLength;
}

void FIL_fn_vSaveBMPInFile(char *p_szFileName,unsigned char *p_ucSource,unsigned long ulWidth,unsigned long ulHeight,unsigned char ucNumberOfBytesInFile,unsigned char ucNumberOfBytesInSource)
{
    FILE                    *pFile;
    long                     lX;
    long                     lY;
    unsigned long            ulImageSize;
    FIL_tdstPcBmpHeader      stHeader;

    ulImageSize = ulHeight * ulWidth * ucNumberOfBytesInFile;

    stHeader.stFileHeader.usType     = 0x4d42;
    stHeader.stFileHeader.ulSize     = ulImageSize + sizeof(stHeader);
    stHeader.stFileHeader.ulReserved = 0;
    stHeader.stFileHeader.ulOffBits  = sizeof(stHeader);

    stHeader.stInfoHeader.ulSize          = sizeof(stHeader.stInfoHeader);
    stHeader.stInfoHeader.lWidth          = ulWidth;
    stHeader.stInfoHeader.lHeight         = ulHeight;
    stHeader.stInfoHeader.usPlanes        = 1;
    stHeader.stInfoHeader.usBitCount      = (unsigned short)(ucNumberOfBytesInFile << 3);
    stHeader.stInfoHeader.ulCompression   = 0;
    stHeader.stInfoHeader.ulSizeImage     = ulImageSize;
    stHeader.stInfoHeader.ulXPelsPerMeter = 0;
    stHeader.stInfoHeader.ulYPelsPerMeter = 0;
    stHeader.stInfoHeader.ulClrUsed       = 0;
    stHeader.stInfoHeader.ulClrImportant  = 0;

    FIL_fn_bValidatePath(FIL_g_szSearchPathPrefix, p_szFileName);

    pFile = fopen(p_szFileName, "wb");
    if (pFile != NULL) {
        fwrite(&stHeader.stFileHeader, sizeof(stHeader.stFileHeader), 1, pFile);
        fwrite(&stHeader.stInfoHeader, sizeof(stHeader.stInfoHeader), 1, pFile);
        for (lY = (long)ulHeight - 1; lY >= 0; lY--)
        {
            for (lX = 0; lX < (long)ulWidth; lX++)
            {
                fwrite(&p_ucSource[(lY * ulWidth + lX) * ucNumberOfBytesInSource], 1, ucNumberOfBytesInFile, pFile);
            }
        }
        fclose(pFile);
    }
}

void __cdecl GLI_PC_fn_vFreeIfNotNull(void **ppUser)
{
    if (*ppUser != NULL) {
        TMP_fn_vFree(ppUser);
    }
    *ppUser = NULL;
}

FIL_tdxHandleToConcatFile __cdecl FIL_fn_hCreateConcatFileHandle(unsigned long ulNumberOfPath,
                                             unsigned long ulNumberOfFiles)
{
    FIL_tdstConcatFile *hConcatFile;

    hConcatFile = (FIL_tdstConcatFile *)TMP_fnp_vMalloc(sizeof(FIL_tdstConcatFile));
    hConcatFile->ulNumberOfPath = ulNumberOfPath;
    hConcatFile->ulNumberOfFile = ulNumberOfFiles;

    if (ulNumberOfPath != 0) {
        hConcatFile->d_szPathList =
            (char **)TMP_fnp_vMalloc(ulNumberOfPath * sizeof(char *));
    } else {
        hConcatFile->d_szPathList = NULL;
    }

    hConcatFile->d_stConcatFileElement =
        (FIL_tdstConcatFileElement *)TMP_fnp_vMalloc(
            ulNumberOfFiles * sizeof(FIL_tdstConcatFileElement));

    return hConcatFile;
}

void __cdecl fn_vDestroyConcatFileHandle(FIL_tdxHandleToConcatFile hConcatFile)
{
    unsigned long i;

    if (hConcatFile->d_szPathList != NULL) {
        for (i = 0; i < hConcatFile->ulNumberOfPath; ++i) {
            TMP_fn_vFree((void **)&hConcatFile->d_szPathList[i]);
        }
        TMP_fn_vFree((void **)&hConcatFile->d_szPathList);
    }

    if (hConcatFile->d_stConcatFileElement != NULL) {
        for (i = 0; i < hConcatFile->ulNumberOfFile; ++i) {
            TMP_fn_vFree((void **)&hConcatFile->d_stConcatFileElement[i].p_szFileName);
        }
        TMP_fn_vFree((void **)&hConcatFile->d_stConcatFileElement);
    }

    TMP_fn_vFree((void **)&hConcatFile);
}

/* 0x00492e80 */
unsigned char __cdecl FIL_fn_bSetConcatPathElement(FIL_tdxHandleToConcatFile hConcatFile,
                                                    unsigned long ulPathNumber,
                                                    char *p_szPathName)
{
    unsigned char bResult;

    bResult = 0;
    if (ulPathNumber < hConcatFile->ulNumberOfPath) {
        hConcatFile->d_szPathList[ulPathNumber] = (char *)TMP_fnp_vMalloc(strlen(p_szPathName) + 1);
        strcpy(hConcatFile->d_szPathList[ulPathNumber], p_szPathName);
        bResult = 1;
    }
    return bResult;
}

/* 0x00492ef0 */
unsigned char __cdecl FIL_fn_bSetConcatFileElement(FIL_tdxHandleToConcatFile hConcatFile,
                                                    unsigned long ulFileNumber,
                                                    char *p_szFileName)
{
    unsigned char bResult;

    bResult = 0;
    if (ulFileNumber < hConcatFile->ulNumberOfFile) {
        hConcatFile->d_stConcatFileElement[ulFileNumber].p_szFileName = (char *)TMP_fnp_vMalloc(strlen(p_szFileName) + 1);
        strcpy(hConcatFile->d_stConcatFileElement[ulFileNumber].p_szFileName, p_szFileName);
        bResult = 1;
    }
    return bResult;
}

/* 0x00492f60 */
void __cdecl FIL_fn_vBuildConcatCompleteFileName(char *szCompleteFilename,
                                                  FIL_tdxHandleToConcatFile hConcatFile,
                                                  unsigned long ulIndex)
{
    FIL_tdstConcatFile *pConcatFile = (FIL_tdstConcatFile *)hConcatFile;
    FIL_tdstConcatFileElement *pEntry = &pConcatFile->d_stConcatFileElement[ulIndex];

    if (pEntry->lPathNumber == -1L) {
        strcpy(szCompleteFilename, pEntry->p_szFileName);
    } else {
        sprintf(szCompleteFilename, "%s\\%s",
                pConcatFile->d_szPathList[pEntry->lPathNumber],
                pEntry->p_szFileName);
    }
}

long __cdecl fn_lCheckForFileinAVI(FILE *pFile,
                              const char *szSectionName,
                              const char *szExtension)
{
    long lResult;
    long lScanEnd;
    long lPos;
    unsigned char ucNameLength;
    char szRecordName[260];

    lResult = -1;
    if ((s_fseek(pFile, 0, SEEK_SET) == 0) &&
        (s_fread(FIL_g_aucRiffHeaderScratch, 1, sizeof(FIL_g_stRiffHeaderScratch), pFile) == sizeof(FIL_g_stRiffHeaderScratch)) &&
        (strncmp(FIL_g_aucRiffHeaderScratch, FIL_PC_C_szRiffFourCc, 4) == 0) &&
        (strncmp(FIL_g_aucRiffTypeScratch, FIL_PC_C_szAviFourCc, 4) == 0))
    {
        lScanEnd = (long)(FIL_g_ulRiffPayloadSize + 8);
        ucNameLength = 0;
        lPos = s_ftell(pFile);
        while ((lPos != -1) && (lPos < lScanEnd))
        {
            if (s_fread(FIL_g_aucRiffChunkScratch, 1, 8, pFile) != 8)
                break;
            if ((strncmp(FIL_g_aucRiffChunkScratch, szExtension, 4) == 0) &&
                (s_fread(&ucNameLength, 1, 1, pFile) == 1) &&
                (s_fread(szRecordName, 1, ucNameLength, pFile) == ucNameLength) &&
                ((strlen(szSectionName) == 0) || (_stricmp(szRecordName, szSectionName) == 0)))
            {
                lResult = s_ftell(pFile);
                break;
            }
            if (s_fseek(pFile, (long)((FIL_g_ulRiffChunkSize & 1) + FIL_g_ulRiffChunkSize), SEEK_CUR) != 0)
                break;
            lPos = s_ftell(pFile);
        }
    }
    return lResult;
}

/* 0x00493170 */
FILE * __cdecl fn_p_stExtendedFopenForCNTinAVI(char *szSectionAtPath, long *p_lOffset)
{
    char *pcAt;
    char *pcDot;
    FILE *pFile;
    long  lOffset;

    char szSection[260];
    char szFilePath[260];
    char szExtension[8];

    *p_lOffset = 0;

    pcAt = strrchr(szSectionAtPath, '@');
    if (pcAt != NULL) {

        strcpy(szFilePath, pcAt + 1);
        strcpy(szSection, szSectionAtPath);
        szSection[pcAt - szSectionAtPath] = '\0';

        pcDot = strrchr(szSection, '.');
        if (pcDot != NULL) {

            memset(szExtension, 0, 5);
            strncpy(szExtension, pcDot, 4);
            *pcDot = '\0';
        } else {

            memcpy(szExtension, FIL_PC_C_szCntExt, 5);
        }
    } else {

        strcpy(szFilePath, szSectionAtPath);
        szSection[0] = '\0';
        memcpy(szExtension, FIL_PC_C_szCntExt, 5);
    }

    _strupr(szSection);
    _strupr(szExtension);

    pFile = s_fopen(szFilePath, FIL_PC_C_szModeRb);
    if (pFile != NULL) {
        lOffset = fn_lCheckForFileinAVI(pFile, szSection, szExtension);
        *p_lOffset = lOffset;
        if (lOffset == -1) {

            *p_lOffset = 0;
            rewind(pFile);
        }
    }
    return pFile;
}

/* 0x00493300 */
FIL_tdxHandleToConcatFile __cdecl FIL_fn_vOpenConcatFile(char *p_szFilename)
{
    FILE               *pFile;
    long                lSectionBase;
    unsigned long       ulNumberOfPath;
    unsigned long       ulNumberOfFile;
    FIL_tdxHandleToConcatFile hConcatFile;
    unsigned char       ucComputedCheckSum;
    unsigned long       i, j;
    unsigned long       ulNameLen;
    char                szNameBuf[260];

    hConcatFile = NULL;
    lSectionBase = 0;
    pFile = fn_p_stExtendedFopenForCNTinAVI(p_szFilename, &lSectionBase);
    if (pFile != NULL)
    {
        s_fread(&ulNumberOfPath, 4, 1, pFile);
        s_fread(&ulNumberOfFile, 4, 1, pFile);
        hConcatFile = FIL_fn_hCreateConcatFileHandle(ulNumberOfPath, ulNumberOfFile);
        s_fread(&hConcatFile->bUseXorCode,   1, 1, pFile);
        s_fread(&hConcatFile->bUseCheckSum,  1, 1, pFile);
        hConcatFile->p_stFile = pFile;
        s_fread(&hConcatFile->ucPathXorCode, 1, 1, pFile);

        ucComputedCheckSum = 0;
        for (i = 0; i < hConcatFile->ulNumberOfPath; i++)
        {
            s_fread(&ulNameLen, 4, 1, pFile);
            s_fread(szNameBuf, 1, ulNameLen, pFile);
            szNameBuf[ulNameLen] = '\0';
            if (hConcatFile->bUseXorCode || hConcatFile->bUseCheckSum)
            {
                for (j = 0; j < ulNameLen; j++)
                {
                    if (hConcatFile->bUseXorCode)
                        szNameBuf[j] ^= hConcatFile->ucPathXorCode;
                    if (hConcatFile->bUseCheckSum)
                        ucComputedCheckSum += szNameBuf[j];
                }
            }
            FIL_fn_bSetConcatPathElement(hConcatFile, i, szNameBuf);
        }

        s_fread(&hConcatFile->ucPathCheckSum, 1, 1, pFile);

        if (hConcatFile->ucPathCheckSum != ucComputedCheckSum)
        {
            Erm_fn_ClearLastError(0);
            Erm_fn_v_UpdateLastError(6, FIL_g_ucFILModuleId, 0, 4,
                                    (long)-1, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, p_szFilename);
        }

        for (i = 0; i < hConcatFile->ulNumberOfFile; i++)
        {
            s_fread(&hConcatFile->d_stConcatFileElement[i].lPathNumber, 4, 1, pFile);
            s_fread(&ulNameLen, 4, 1, pFile);
            s_fread(szNameBuf, 1, ulNameLen, pFile);
            szNameBuf[ulNameLen] = '\0';
            if (hConcatFile->bUseXorCode)
            {
                for (j = 0; j < ulNameLen; j++)
                    szNameBuf[j] ^= hConcatFile->ucPathXorCode;
            }
            FIL_fn_bSetConcatFileElement(hConcatFile, i, szNameBuf);
            s_fread(&hConcatFile->d_stConcatFileElement[i].ulXorCode,    4, 1, pFile);
            s_fread(&hConcatFile->d_stConcatFileElement[i].ulCheckSum,   4, 1, pFile);
            s_fread(&hConcatFile->d_stConcatFileElement[i].lOffset,      4, 1, pFile);
            s_fread(&hConcatFile->d_stConcatFileElement[i].ulFileLength, 4, 1, pFile);
            hConcatFile->d_stConcatFileElement[i].lOffset += lSectionBase;
        }
    }
    return hConcatFile;
}

/* 0x00493590 */
void __cdecl FIL_fn_vCloseConcatFile(FIL_tdxHandleToConcatFile *hConcatFile)
{
    if (*hConcatFile != NULL) {
        fclose(((FIL_tdstConcatFile *)*hConcatFile)->p_stFile);
        fn_vDestroyConcatFileHandle(*hConcatFile);
        *hConcatFile = NULL;
    }
}

/* 0x004935c0 */
FIL_tdxHandleToFileInConcatFile __cdecl FIL_fn_hOpenFileInConcatFile(
    FIL_tdxHandleToConcatFile hConcatFile,
    char *p_szPath,
    char *p_szFilename)
{
    unsigned char bFound;
    char *pcBasename;
    char *pcSlash;
    FIL_tdstFileInConcatFile *pHandle;
    unsigned long uLen;
    FILE *pFile;
    unsigned long ulIdx;
    char szCompleteName[260];

    pHandle = NULL;
    bFound  = 0;

    while ((pcSlash = strchr(p_szFilename, '/')) != NULL)
        *pcSlash = '\\';

    pcBasename = strrchr(p_szFilename, '\\');
    if (pcBasename == NULL)
        pcBasename = p_szFilename;
    else
        pcBasename++;

    if (hConcatFile != NULL)
    {
        for (ulIdx = 0; (ulIdx < hConcatFile->ulNumberOfFile) && !bFound; ulIdx++)
        {
            if (_stricmp(pcBasename, hConcatFile->d_stConcatFileElement[ulIdx].p_szFileName) == 0)
            {

                FIL_fn_vBuildConcatCompleteFileName(szCompleteName, hConcatFile, ulIdx);
                if (_stricmp(p_szFilename, szCompleteName) == 0)
                {
                    bFound  = 1;
                    pHandle = (FIL_tdstFileInConcatFile *)TMP_fnp_vMalloc(sizeof(FIL_tdstFileInConcatFile));
                    pHandle->bUseConcatFile   = 1;
                    pHandle->p_stFile         = hConcatFile->p_stFile;
                    pHandle->ulFileActualSeek = hConcatFile->d_stConcatFileElement[ulIdx].lOffset;
                    pHandle->ulFileEndSeek    = hConcatFile->d_stConcatFileElement[ulIdx].lOffset + hConcatFile->d_stConcatFileElement[ulIdx].ulFileLength;
                    if (hConcatFile->bUseXorCode == 0 && hConcatFile->bUseCheckSum == 0)
                    {
                        pHandle->ulFileXorCode  = 0;
                        pHandle->ulFileCheckSum = 0;
                    }
                    else
                    {
                        pHandle->ulFileXorCode  = hConcatFile->d_stConcatFileElement[ulIdx].ulXorCode;
                        pHandle->ulFileCheckSum = hConcatFile->d_stConcatFileElement[ulIdx].ulCheckSum;
                    }
                    pHandle->ulCacheCheckSum = 0;
                    if (hConcatFile->d_stConcatFileElement[ulIdx].ulFileLength > 0x40000)
                    {
                        pHandle->p_ucCache   = (unsigned char *)TMP_fnp_vMalloc(0x40000);
                        pHandle->ulCacheSize = 0x40000;
                    }
                    else
                    {
                        pHandle->p_ucCache   = (unsigned char *)TMP_fnp_vMalloc(hConcatFile->d_stConcatFileElement[ulIdx].ulFileLength);
                        pHandle->ulCacheSize = hConcatFile->d_stConcatFileElement[ulIdx].ulFileLength;
                    }
                    pHandle->ulCacheSeek = pHandle->ulCacheSize;
                }
            }
        }
    }

    if (!bFound) {
        sprintf(szCompleteName, "%s\\%s", p_szPath, p_szFilename);
        uLen  = FIL_fn_ulGetFileSize(szCompleteName);
        pFile = s_fopen(szCompleteName, "rb");
        if (pFile != NULL) {
            pHandle = (FIL_tdstFileInConcatFile *)TMP_fnp_vMalloc(sizeof(FIL_tdstFileInConcatFile));
            pHandle->bUseConcatFile   = 0;
            pHandle->p_stFile         = pFile;
            pHandle->ulFileActualSeek = 0;
            pHandle->ulFileEndSeek    = uLen;
            pHandle->ulFileXorCode    = 0;
            pHandle->ulFileCheckSum   = 0;
            pHandle->ulCacheCheckSum  = 0;
            if (uLen > 0x40000)
            {
                pHandle->p_ucCache   = (unsigned char *)TMP_fnp_vMalloc(0x40000);
                pHandle->ulCacheSize = 0x40000;
            }
            else
            {
                pHandle->p_ucCache   = (unsigned char *)TMP_fnp_vMalloc(uLen);
                pHandle->ulCacheSize = uLen;
            }
            pHandle->ulCacheSeek = pHandle->ulCacheSize;
        }
    }

    return pHandle;
}

/* 0x00493820 */
void __cdecl FIL_vFillCacheFromFile(FIL_tdstFileInConcatFile *hHandleToFile)
{
    unsigned long ulBytesRead;
    unsigned long ulIdx;

    fseek(hHandleToFile->p_stFile, hHandleToFile->ulFileActualSeek, SEEK_SET);

    if (hHandleToFile->ulCacheSize + hHandleToFile->ulFileActualSeek > hHandleToFile->ulFileEndSeek)
        ulBytesRead = fread(hHandleToFile->p_ucCache, 1, hHandleToFile->ulFileEndSeek - hHandleToFile->ulFileActualSeek, hHandleToFile->p_stFile);
    else
        ulBytesRead = fread(hHandleToFile->p_ucCache, 1, hHandleToFile->ulCacheSize, hHandleToFile->p_stFile);
    hHandleToFile->ulFileActualSeek += ulBytesRead;
    hHandleToFile->ulCacheSeek = 0;
    hHandleToFile->ulCacheSize = ulBytesRead;

    if (hHandleToFile->ulFileXorCode || hHandleToFile->ulFileCheckSum)
    {
        for (ulIdx = 0; ulIdx < (ulBytesRead >> 2); ulIdx++)
        {
            if (hHandleToFile->ulFileXorCode)
                ((unsigned long *)hHandleToFile->p_ucCache)[ulIdx] ^= hHandleToFile->ulFileXorCode;
            if (hHandleToFile->ulFileCheckSum)
                hHandleToFile->ulCacheCheckSum += ((unsigned long *)hHandleToFile->p_ucCache)[ulIdx];
        }
    }
}

/* 0x004938d0 */
void __cdecl FIL_fn_vCloseFileInConcatFile(FIL_tdxHandleToFileInConcatFile *hHandleToFile)
{

    if (((*hHandleToFile)->ulFileEndSeek == (*hHandleToFile)->ulFileActualSeek) &&
        ((*hHandleToFile)->ulFileCheckSum != 0) &&
        ((*hHandleToFile)->ulCacheCheckSum != (*hHandleToFile)->ulFileCheckSum)) {
        Erm_fn_ClearLastError(0);
        Erm_fn_v_UpdateLastError(6, FIL_g_ucFILModuleId, 0, 5,
                                (long)-1, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
    }

    if ((*hHandleToFile)->bUseConcatFile == 0) {
        fclose((*hHandleToFile)->p_stFile);
    }

    if (hHandleToFile != NULL) {
        if ((*hHandleToFile)->p_ucCache != NULL) {
            TMP_fn_vFree((void **)&(*hHandleToFile)->p_ucCache);
        }
        TMP_fn_vFree((void **)hHandleToFile);
        *hHandleToFile = NULL;
    }
}

/* 0x00493960 */
long __cdecl FIL_fn_lReadFileInConcatFile(void *p_vBuffer, long lSize, long lNumber,
                                          FIL_tdxHandleToFileInConcatFile hHandleToFile)
{
    unsigned long ulBytesNeeded;
    unsigned long ulAvailable;
    long          lItemsRead;
    unsigned char *pOut;

    lItemsRead = 0;
    if (hHandleToFile != NULL)
    {
        ulBytesNeeded = lSize * lNumber;
        if ((long)ulBytesNeeded > 0)
        {

            ulAvailable = hHandleToFile->ulFileEndSeek - hHandleToFile->ulFileActualSeek + hHandleToFile->ulCacheSize - hHandleToFile->ulCacheSeek;
            if (ulBytesNeeded > ulAvailable)
                ulBytesNeeded = ulAvailable;
            lItemsRead = (long)ulBytesNeeded / lSize;
            pOut = (unsigned char *)p_vBuffer;
            while (ulBytesNeeded)
            {
                if (ulBytesNeeded + hHandleToFile->ulCacheSeek <= hHandleToFile->ulCacheSize)
                {

                    memcpy(pOut, hHandleToFile->p_ucCache + hHandleToFile->ulCacheSeek, ulBytesNeeded);
                    hHandleToFile->ulCacheSeek += ulBytesNeeded;
                    pOut += ulBytesNeeded;
                    ulBytesNeeded = 0;
                }
                else if (hHandleToFile->ulCacheSeek < hHandleToFile->ulCacheSize)
                {

                    memcpy(pOut, hHandleToFile->p_ucCache + hHandleToFile->ulCacheSeek, hHandleToFile->ulCacheSize - hHandleToFile->ulCacheSeek);
                    ulBytesNeeded -= hHandleToFile->ulCacheSize - hHandleToFile->ulCacheSeek;
                    pOut += hHandleToFile->ulCacheSize - hHandleToFile->ulCacheSeek;
                    hHandleToFile->ulCacheSeek = hHandleToFile->ulCacheSize;
                }
                else
                    FIL_vFillCacheFromFile(hHandleToFile);
            }
        }
    }
    return lItemsRead;
}

/* 0x00493a40 */
void __cdecl FIL_fn_vLoadGFFromConcatFileWithoutInvertPicture(void       *hConcatFile,
                                         char       *p_szPath,
                                         char       *p_szFilename,
                                         FIL_tdstGF *pGF)
{
    struct FIL_tdstFileInConcatFile_ *hStream;
    FIL_tdstRealGFFileHeader hdr;
    unsigned long  uPlane, uPixel, k;
    unsigned char  ucByte, ucRepeatVal, ucRepeatCount;

    /* 0x493a5a */
    pGF->p_ucBitMap                      = (unsigned char *)0;
    pGF->p_ucPalette                     = (unsigned char *)0;
    pGF->stFileHeader.uwNbColorInPalette = 0;
    pGF->stFileHeader.ulWidth            = 0;
    pGF->stFileHeader.ulHeight           = 0;
    pGF->stFileHeader.ucBpp              = 0;
    pGF->stFileHeader.ucBpcInPalette     = 0;
    pGF->stFileHeader.ulImageSize        = 0;
    pGF->stFileHeader.ucFormat           = 0xff;

    hStream = (struct FIL_tdstFileInConcatFile_ *)
        FIL_fn_hOpenFileInConcatFile(hConcatFile, p_szPath, p_szFilename);
    if (hStream == NULL)
        return;

    FIL_fn_lReadFileInConcatFile(&hdr, sizeof(hdr), 1, hStream);

    pGF->stFileHeader.ulWidth     = hdr.ulWidth;
    pGF->stFileHeader.ulHeight    = hdr.ulHeight;
    pGF->stFileHeader.ulImageSize = hdr.ulWidth * hdr.ulHeight;
    pGF->stFileHeader.ucBpp       = hdr.ucBpp;
    pGF->stFileHeader.ucRLECode   = hdr.ucRLECode;
    pGF->stFileHeader.ucVersion   = 1;

    if (pGF->stFileHeader.ucBpp == 1) {
        pGF->stFileHeader.uwNbColorInPalette = 0x100;
        pGF->stFileHeader.ucBpcInPalette     = 4;
    }

    if (pGF->stFileHeader.lChromakeyIndex == -1) {
        pGF->stFileHeader.ucRed   = 0;
        pGF->stFileHeader.ucGreen = 0;
        pGF->stFileHeader.ucBlue  = 0;
    }

    pGF->p_ucBitMap = (unsigned char *)TMP_fnp_vMalloc(
        pGF->stFileHeader.ucBpp * pGF->stFileHeader.ulImageSize);

    if (pGF->stFileHeader.uwNbColorInPalette != 0 &&
        pGF->stFileHeader.ucBpcInPalette     != 0) {
        pGF->p_ucPalette = (unsigned char *)TMP_fnp_vMalloc(pGF->stFileHeader.uwNbColorInPalette * pGF->stFileHeader.ucBpcInPalette);
        FIL_fn_lReadFileInConcatFile(
            pGF->p_ucPalette,
            (long)pGF->stFileHeader.ucBpcInPalette,
            (long)pGF->stFileHeader.uwNbColorInPalette,
            hStream);
    }

    for (uPlane = 0; uPlane < pGF->stFileHeader.ucBpp; uPlane++)
    {
        uPixel = 0;
        while (uPixel < pGF->stFileHeader.ulImageSize)
        {
            FIL_fn_lReadFileInConcatFile(&ucByte, 1, 1, hStream);
            if (ucByte == pGF->stFileHeader.ucRLECode)
            {
                FIL_fn_lReadFileInConcatFile(&ucRepeatVal,   1, 1, hStream);
                FIL_fn_lReadFileInConcatFile(&ucRepeatCount, 1, 1, hStream);
                for (k = 0; k < ucRepeatCount; k++)
                    pGF->p_ucBitMap[(uPixel + k) * pGF->stFileHeader.ucBpp + uPlane] = ucRepeatVal;
                uPixel += ucRepeatCount;
            }
            else
            {
                pGF->p_ucBitMap[uPixel * pGF->stFileHeader.ucBpp + uPlane] = ucByte;
                uPixel++;
            }
        }
    }

    FIL_fn_vCloseFileInConcatFile(&hStream);
}

/* 0x00493c20 */
void __cdecl FIL_fn_vInitGlobalHandleToFileInConcatFile(void)
{
    if (FIL_g_hGlobalFileInConcatFile == NULL) {
        FIL_g_hGlobalFileInConcatFile =
            (FIL_tdstFileInConcatFile *)TMP_fnp_vMalloc(sizeof(FIL_tdstFileInConcatFile));
        FIL_g_hGlobalFileInConcatFile->bUseConcatFile = 1;
        FIL_g_hGlobalFileInConcatFile->ulCacheCheckSum = 0;
        FIL_g_hGlobalFileInConcatFile->p_ucCache =
            (unsigned char *)TMP_fnp_vMalloc(0x40000);
        FIL_g_hGlobalFileInConcatFile->ulCacheSize = 0x40000;
        FIL_g_hGlobalFileInConcatFile->ulCacheSeek =
            FIL_g_hGlobalFileInConcatFile->ulCacheSize;
    }
}

/* 0x00493c80 */
void __cdecl FIL_fn_vFreeGlobalHandleToFileInConcatFile(void)
{
    if (FIL_g_hGlobalFileInConcatFile != NULL) {

        FIL_g_hGlobalFileInConcatFile->ulCacheCheckSum =
            FIL_g_hGlobalFileInConcatFile->ulFileCheckSum;

        FIL_g_hGlobalFileInConcatFile->ulCacheSize  = 0x40000;
        FIL_g_hGlobalFileInConcatFile->ulCacheSeek  =
            FIL_g_hGlobalFileInConcatFile->ulCacheSize;
        FIL_fn_vCloseFileInConcatFile(&FIL_g_hGlobalFileInConcatFile);
    }
}

/* 0x00493cc0 */
static unsigned char __cdecl FIL_fn_bDestroyFileOrDirectory_impl(char *szPath)
{
    intptr_t           _FindHandle;
    FIL_tdstFindData32 finddata;
    char               szSubPath[260];

    _FindHandle = s_findfirst(szPath, &finddata);
    if (_FindHandle != -1)
    {

        if (finddata.attrib & _A_SUBDIR)
        {
            if (strcmp(finddata.name, ".") && strcmp(finddata.name, ".."))
            {

                strcpy(szSubPath, szPath);
                if (strrchr(szSubPath, '*'))
                    *strrchr(szSubPath, '/') = '\0';
                strcat(szSubPath, "/*");
                FIL_fn_bDestroyFileOrDirectory_impl(szSubPath);
                _rmdir(szPath);
            }
        }
        else
            _unlink(szPath);

        while (s_findnext(_FindHandle, &finddata) != -1)
        {
            if (finddata.attrib & _A_SUBDIR)
            {
                if (strcmp(finddata.name, ".") && strcmp(finddata.name, ".."))
                {
                    strcpy(szSubPath, szPath);
                    if (strrchr(szSubPath, '*'))
                        *strrchr(szSubPath, '/') = '\0';
                    strcat(szSubPath, "/");
                    strcat(szSubPath, finddata.name);
                    FIL_fn_bDestroyFileOrDirectory_impl(szSubPath);
                }
            }
            else
            {
                strcpy(szSubPath, szPath);
                if (strrchr(szSubPath, '*'))
                    *strrchr(szSubPath, '/') = '\0';
                strcat(szSubPath, "/");
                strcat(szSubPath, finddata.name);
                _unlink(szSubPath);
            }
        }
        s_findclose(_FindHandle);
    }
    return 1;
}

/* 0x00494040 */
void __cdecl FIL_vAddMatchToFileNameList(FIL_tdxHandleToFileNameList hFileNameList,
                                                char *szBase,
                                                FIL_tdstFindData32 *p_stFindData,
                                                unsigned long ulAttribMask)
{
    FIL_tdxHandleToFileNameListElement p_stElem;

    if ((p_stFindData->attrib & ulAttribMask) == 0)
        return;

    if (strcmp(p_stFindData->name, ".") == 0 ||
        strcmp(p_stFindData->name, "..") == 0)
        return;

    p_stElem = (FIL_tdxHandleToFileNameListElement)TMP_fnp_vMalloc(sizeof(struct FIL_tdstFileNameListElement_));

    if (*szBase == '\0') {
        p_stElem->szFileName =
            (char *)TMP_fnp_vMalloc(strlen(p_stFindData->name) + 1);
        sprintf(p_stElem->szFileName, "%s", p_stFindData->name);
    } else {
        p_stElem->szFileName =
            (char *)TMP_fnp_vMalloc((strlen(szBase) + 1) +
                                     (strlen(p_stFindData->name) + 1));
        sprintf(p_stElem->szFileName, "%s\\%s", szBase, p_stFindData->name);
    }

    LST2_M_DynamicAddTail(&hFileNameList->hFileNameListAnchor, p_stElem);
}

/* 0x004941d0 */
static void __cdecl FIL_vSearchOneDirectory(FIL_tdxHandleToFileNameList hFileNameList,
                                            char *szPattern,
                                            unsigned long ulAttrib)
{
    intptr_t           _FindHandle;
    FIL_tdstFindData32 finddata;

    _FindHandle = s_findfirst(szPattern, &finddata);
    if (_FindHandle != -1) {
        FIL_vAddMatchToFileNameList(hFileNameList, FIL_g_szSearchPathPrefix,
                                    &finddata, ulAttrib);
        while (s_findnext(_FindHandle, &finddata) != -1) {
            FIL_vAddMatchToFileNameList(hFileNameList, FIL_g_szSearchPathPrefix,
                                        &finddata, ulAttrib);
        }
        s_findclose(_FindHandle);
    }
}
