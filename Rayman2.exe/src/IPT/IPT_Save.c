#include <stdio.h>
#include <string.h>

#include "IPT/IPT.h"
#include "IPT/IPT_Main.h"
#include "IPT/IPT_Save.h"

#define IPT_C_swKeyWordKeyPressed   ((short)0xf006)
#define IPT_C_swKeyWordPadKey       ((short)0xf01a)

/* 0x0042E8F0 */
unsigned char __cdecl IPT_fn_bSaveOptionsInFile(FILE *p_stFile)
{
    unsigned long          ulI;
    unsigned char          ucLength;
    IPT_tdstEntryElement  *hEntryElement;

    for (ulI = 0; ulI < IPT_g_hInputStructure.ulNumberOfEntryElement; ulI++)
    {
        hEntryElement = &IPT_g_hInputStructure.d_stEntryElementArray[ulI];
        if (hEntryElement->pc_bSaveInOptions != 0
            && hEntryElement->p_szEntryName != NULL
            && hEntryElement->d_stKeyWordElementArray != NULL)
        {
            ucLength = (unsigned char)(strlen(hEntryElement->p_szEntryName) + 1);
            fwrite(&ucLength, 1, 1, p_stFile);
            fwrite(hEntryElement->p_szEntryName, 1, ucLength, p_stFile);
            /* 0x42E980 */
            if (hEntryElement->d_stKeyWordElementArray[0].u_ElementUnion.swKeyWord == IPT_C_swKeyWordKeyPressed)
            {
                fwrite(&hEntryElement->d_stKeyWordElementArray[1].u_ElementUnion.swKey, 2, 1, p_stFile);
            }
            else if (hEntryElement->d_stKeyWordElementArray[0].u_ElementUnion.swKeyWord == IPT_C_swKeyWordPadKey)
            {
                fwrite(&hEntryElement->d_stKeyWordElementArray[1].u_ElementUnion.swPadNumber, 2, 1, p_stFile);
                fwrite(&hEntryElement->d_stKeyWordElementArray[2].u_ElementUnion.swKey, 2, 1, p_stFile);
            }
        }
    }
    ucLength = 0xff;
    fwrite(&ucLength, 1, 1, p_stFile);
    return IPT_C_TRUE;
}

unsigned char __cdecl IPT_fn_bLoadOptionsFromFile(FILE *p_stFile)
{
    unsigned char          ucLength;
    char                   szName[256];
    IPT_tdstEntryElement  *hEntryElement;

    fread(&ucLength, 1, 1, p_stFile);
    while (ucLength != 0xff)
    {
        fread(szName, 1, ucLength, p_stFile);
        hEntryElement = IPT_PC_fn_p_stFindEntryByName(szName);
        if (hEntryElement->d_stKeyWordElementArray[0].u_ElementUnion.swKeyWord
            == IPT_C_swKeyWordKeyPressed)
        {
            fread(&hEntryElement->d_stKeyWordElementArray[1].u_ElementUnion.swKey,
                  2, 1, p_stFile);
        }
        else if (hEntryElement->d_stKeyWordElementArray[0].u_ElementUnion.swKeyWord
                 == IPT_C_swKeyWordPadKey)
        {
            fread(&hEntryElement->d_stKeyWordElementArray[1].u_ElementUnion.swPadNumber,
                  2, 1, p_stFile);
            fread(&hEntryElement->d_stKeyWordElementArray[2].u_ElementUnion.swKey,
                  2, 1, p_stFile);
        }
        fread(&ucLength, 1, 1, p_stFile);
    }
    return IPT_C_TRUE;
}
